#ifndef AUT_HTTPLIB_H
#define AUT_HTTPLIB_H

/**
 * Lightweight, zero-STL-container single-header HTTP/1.1 local server
 * compatible with C++17 on Windows (Winsock2) and POSIX (Linux/macOS).
 * Strictly avoids std::vector, std::map, std::unordered_map, and <algorithm>.
 */

#include <cctype>
#include <cstring>
#include <fstream>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>

#ifdef _WIN32
  #ifndef WIN32_LEAN_AND_MEAN
    #define WIN32_LEAN_AND_MEAN
  #endif
  #include <winsock2.h>
  #include <ws2tcpip.h>
  #ifdef _MSC_VER
    #pragma comment(lib, "ws2_32.lib")
  #endif
  using SocketHandle = SOCKET;
  constexpr SocketHandle INVALID_SOCK = INVALID_SOCKET;
#else
  #include <arpa/inet.h>
  #include <netinet/in.h>
  #include <sys/socket.h>
  #include <unistd.h>
  using SocketHandle = int;
  constexpr SocketHandle INVALID_SOCK = -1;
#endif

namespace httplib {

struct Request {
    std::string method;
    std::string path;
    std::string query;
    std::string body;

    std::string get_param_value(const std::string& key) const {
        if (query.empty()) return "";
        std::size_t pos = 0;
        while (pos < query.size()) {
            std::size_t amp = query.find('&', pos);
            std::string pair = (amp == std::string::npos)
                ? query.substr(pos)
                : query.substr(pos, amp - pos);
            std::size_t eq = pair.find('=');
            if (eq != std::string::npos && pair.substr(0, eq) == key) {
                return urlDecode(pair.substr(eq + 1));
            }
            if (amp == std::string::npos) break;
            pos = amp + 1;
        }
        return "";
    }

    static std::string urlDecode(const std::string& src) {
        std::string out;
        for (std::size_t i = 0; i < src.size(); ++i) {
            if (src[i] == '%' && i + 2 < src.size()) {
                int val = 0;
                std::istringstream iss(src.substr(i + 1, 2));
                if (iss >> std::hex >> val) {
                    out += static_cast<char>(val);
                    i += 2;
                    continue;
                }
            } else if (src[i] == '+') {
                out += ' ';
                continue;
            }
            out += src[i];
        }
        return out;
    }
};

struct Response {
    int status = 200;
    std::string body;
    std::string content_type = "text/plain; charset=utf-8";
    std::string extra_headers;

    void set_content(const std::string& b, const std::string& ct) {
        body = b;
        content_type = ct;
    }

    void set_header(const std::string& key, const std::string& val) {
        extra_headers += key + ": " + val + "\r\n";
    }
};

using Handler = std::function<void(const Request&, Response&)>;

class Server {
private:
    struct RouteEntry {
        std::string method;
        std::string pattern;
        Handler handler;
    };

    RouteEntry* routes_;
    int routeCount_;
    int routeCapacity_;
    std::string mountPoint_;
    std::string mountDir_;
    bool running_;

    void addRoute(const std::string& method, const std::string& pattern, Handler h) {
        if (routeCount_ == routeCapacity_) {
            int nextCap = routeCapacity_ * 2;
            RouteEntry* nextArr = new RouteEntry[nextCap];
            for (int i = 0; i < routeCount_; ++i) {
                nextArr[i] = routes_[i];
            }
            delete[] routes_;
            routes_ = nextArr;
            routeCapacity_ = nextCap;
        }
        routes_[routeCount_].method = method;
        routes_[routeCount_].pattern = pattern;
        routes_[routeCount_].handler = h;
        ++routeCount_;
    }

    static void closeSocket(SocketHandle s) {
#ifdef _WIN32
        closesocket(s);
#else
        close(s);
#endif
    }

    static std::string statusText(int code) {
        switch (code) {
            case 200: return "OK";
            case 201: return "Created";
            case 400: return "Bad Request";
            case 404: return "Not Found";
            case 405: return "Method Not Allowed";
            case 500: return "Internal Server Error";
            default:  return "OK";
        }
    }

    static std::string mimeType(const std::string& path) {
        std::size_t dot = path.rfind('.');
        if (dot == std::string::npos) return "application/octet-stream";
        std::string ext = path.substr(dot);
        if (ext == ".html") return "text/html; charset=utf-8";
        if (ext == ".css")  return "text/css; charset=utf-8";
        if (ext == ".js")   return "application/javascript; charset=utf-8";
        if (ext == ".json") return "application/json; charset=utf-8";
        if (ext == ".csv")  return "text/csv; charset=utf-8";
        if (ext == ".svg")  return "image/svg+xml";
        return "text/plain; charset=utf-8";
    }

    bool tryServeStatic(const std::string& reqPath, Response& res) const {
        if (mountDir_.empty()) return false;
        std::string cleanPath = reqPath;
        if (cleanPath == "/" || cleanPath.empty()) {
            cleanPath = "/index.html";
        }
        if (cleanPath.find("..") != std::string::npos) {
            return false;
        }
        if (!mountPoint_.empty() && mountPoint_ != "/") {
            if (cleanPath.rfind(mountPoint_, 0) != 0) return false;
            cleanPath = cleanPath.substr(mountPoint_.size());
            if (cleanPath.empty() || cleanPath == "/") cleanPath = "/index.html";
        }
        std::string fullPath = mountDir_ + cleanPath;
        std::ifstream ifs(fullPath.c_str(), std::ios::binary);
        if (!ifs.is_open()) return false;
        std::ostringstream oss;
        oss << ifs.rdbuf();
        res.status = 200;
        res.set_content(oss.str(), mimeType(fullPath));
        return true;
    }

    static bool readHttpRequest(SocketHandle client, std::string& rawOut) {
        char buf[4096];
        rawOut.clear();
        std::size_t headerEnd = std::string::npos;
        int contentLength = 0;

        while (true) {
            int n = recv(client, buf, sizeof(buf), 0);
            if (n <= 0) break;
            rawOut.append(buf, static_cast<std::size_t>(n));
            if (headerEnd == std::string::npos) {
                headerEnd = rawOut.find("\r\n\r\n");
                if (headerEnd != std::string::npos) {
                    std::string headersLower;
                    for (std::size_t i = 0; i < headerEnd; ++i) {
                        headersLower += static_cast<char>(std::tolower(static_cast<unsigned char>(rawOut[i])));
                    }
                    std::size_t clPos = headersLower.find("content-length:");
                    if (clPos != std::string::npos) {
                        std::size_t lineEnd = headersLower.find("\r\n", clPos);
                        std::string valStr = headersLower.substr(clPos + 15, lineEnd - (clPos + 15));
                        contentLength = std::atoi(valStr.c_str());
                    }
                }
            }
            if (headerEnd != std::string::npos) {
                std::size_t totalNeeded = headerEnd + 4 + static_cast<std::size_t>(contentLength > 0 ? contentLength : 0);
                if (rawOut.size() >= totalNeeded) break;
            }
        }
        return !rawOut.empty();
    }

    void handleClient(SocketHandle client) {
        std::string raw;
        if (!readHttpRequest(client, raw)) {
            closeSocket(client);
            return;
        }

        std::size_t headerEnd = raw.find("\r\n\r\n");
        std::string head = (headerEnd == std::string::npos) ? raw : raw.substr(0, headerEnd);
        std::string body = (headerEnd == std::string::npos) ? "" : raw.substr(headerEnd + 4);

        std::istringstream reqLineStream(head);
        Request req;
        std::string target;
        reqLineStream >> req.method >> target;
        req.body = body;

        std::size_t qPos = target.find('?');
        if (qPos != std::string::npos) {
            req.path = target.substr(0, qPos);
            req.query = target.substr(qPos + 1);
        } else {
            req.path = target;
        }

        Response res;
        bool handled = false;

        if (req.method == "OPTIONS") {
            res.status = 200;
            res.set_content("", "text/plain");
            handled = true;
        } else {
            for (int i = 0; i < routeCount_; ++i) {
                if (routes_[i].method == req.method && routes_[i].pattern == req.path) {
                    routes_[i].handler(req, res);
                    handled = true;
                    break;
                }
            }
        }

        if (!handled && req.method == "GET") {
            handled = tryServeStatic(req.path, res);
        }

        if (!handled) {
            res.status = 404;
            res.set_content("{\"error\":\"Endpoint or resource not found\"}", "application/json; charset=utf-8");
        }

        std::ostringstream respStream;
        respStream << "HTTP/1.1 " << res.status << " " << statusText(res.status) << "\r\n"
                   << "Content-Type: " << res.content_type << "\r\n"
                   << "Content-Length: " << res.body.size() << "\r\n"
                   << "Access-Control-Allow-Origin: *\r\n"
                   << "Access-Control-Allow-Methods: GET, POST, OPTIONS\r\n"
                   << "Access-Control-Allow-Headers: Content-Type\r\n"
                   << "Connection: close\r\n"
                   << res.extra_headers
                   << "\r\n"
                   << res.body;

        std::string out = respStream.str();
        std::size_t sentTotal = 0;
        while (sentTotal < out.size()) {
            int sent = send(client, out.data() + sentTotal, static_cast<int>(out.size() - sentTotal), 0);
            if (sent <= 0) break;
            sentTotal += static_cast<std::size_t>(sent);
        }
        closeSocket(client);
    }

public:
    Server() : routes_(new RouteEntry[16]), routeCount_(0), routeCapacity_(16), running_(false) {}

    ~Server() {
        delete[] routes_;
        routes_ = nullptr;
    }

    void Get(const std::string& pattern, Handler h) {
        addRoute("GET", pattern, h);
    }

    void Post(const std::string& pattern, Handler h) {
        addRoute("POST", pattern, h);
    }

    bool set_mount_point(const std::string& mount, const std::string& dir) {
        mountPoint_ = mount;
        mountDir_ = dir;
        return true;
    }

    bool listen(const std::string& host, int port) {
#ifdef _WIN32
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
            return false;
        }
#endif
        SocketHandle serverSock = socket(AF_INET, SOCK_STREAM, 0);
        if (serverSock == INVALID_SOCK) {
            return false;
        }

        int opt = 1;
        setsockopt(serverSock, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&opt), sizeof(opt));

        sockaddr_in addr;
        std::memset(&addr, 0, sizeof(addr));
        addr.sin_family = AF_INET;
        addr.sin_port = htons(static_cast<unsigned short>(port));
        if (host == "0.0.0.0" || host.empty()) {
            addr.sin_addr.s_addr = INADDR_ANY;
        } else {
            inet_pton(AF_INET, host.c_str(), &addr.sin_addr);
        }

        if (bind(serverSock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
            closeSocket(serverSock);
            return false;
        }

        if (::listen(serverSock, 16) < 0) {
            closeSocket(serverSock);
            return false;
        }

        running_ = true;
        while (running_) {
            sockaddr_in clientAddr;
            socklen_t clientLen = sizeof(clientAddr);
            SocketHandle clientSock = accept(serverSock, reinterpret_cast<sockaddr*>(&clientAddr), &clientLen);
            if (clientSock != INVALID_SOCK) {
                handleClient(clientSock);
            }
        }

        closeSocket(serverSock);
#ifdef _WIN32
        WSACleanup();
#endif
        return true;
    }
};

} // namespace httplib

#endif // AUT_HTTPLIB_H
