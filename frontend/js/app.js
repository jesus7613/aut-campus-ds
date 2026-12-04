/**
 * AUT Campus Information System — Interactive Lab Controller
 * Pure ES6+ Vanilla JS communicating with local C++17 REST endpoints.
 */
(function () {
  const statusBanner = document.getElementById("status-banner");

  const i18n = {
    en: {
      skip: "Skip to main content",
      title: "AUT Campus Information System",
      subtitle: "Faculty of Information Technology · Data Structures Lab",
      exportCsv: "Export CSV",
      navStudents: "Dynamic Array",
      navCourses: "Linked List",
      navQueue: "Service Queue",
      navSpecs: "ADT & Unit Tests",
      studentsTitle: "Student Records — DynamicArray",
      studentsDesc: "Contiguous heap buffer with automatic 2x capacity doubling on overflow.",
      stuId: "Student ID",
      stuName: "Full Name (English for DB)",
      stuMajor: "Major",
      stuGpa: "GPA",
      addStudent: "Append",
      searchIdLabel: "Find by ID",
      searchBtn: "Search",
      colIndex: "Index",
      colAction: "Action",
      daMemoryTitle: "Contiguous Heap Buffer",
      coursesTitle: "Sequential Course Plan — SinglyLinkedList",
      coursesDesc: "Dynamic nodes linked via head/tail pointers with O(n) in-place reversal.",
      courseCode: "Code",
      courseTitle: "Course Title (English for DB)",
      courseCredits: "Credits",
      insertHead: "Insert HEAD",
      insertTail: "Insert TAIL",
      searchCode: "Search",
      deleteCode: "Delete",
      reverseList: "Reverse",
      llPointerTitle: "Pointer Chain (HEAD -> Node -> NULL)",
      colNextPtr: "Next Pointer",
      queueTitle: "Campus Service Desk — ServiceQueue (FIFO)",
      queueDesc: "Circular array buffer with FRONT and REAR indices.",
      ticketStuName: "Student Name (English for DB)",
      serviceDesk: "Service Desk",
      enqueueBtn: "Enqueue",
      dequeueBtn: "Serve Next",
      sqVizTitle: "FIFO Circular Track",
      specsTitle: "ADT Specifications & Automated C++ Tests",
      specsDesc: "Boundary verification (overflow, underflow, 2x resize, reversal) from C++17.",
      testsTitle: "Unit Test Results",
      runTestsBtn: "Run C++ Tests",
      adtTitle: "Week 1 ADT Specifications",
      zeroStlBadge: "Zero STL",
      adtColName: "Structure",
      adtColOps: "Operations",
      adtColPre: "Preconditions",
      adtColTime: "Time Complexity",
      undoTitle: "Undo Stack (LIFO)",
      undoBtn: "Rollback (Pop)",
      telemetryTitle: "Live Telemetry",
      metaBackend: "Backend",
      metaStorage: "Storage"
    },
    ar: {
      skip: "تخطي إلى المحتوى الرئيسي",
      title: "نظام معلومات الحرم الجامعي — جامعة العقبة للتكنولوجيا",
      subtitle: "كلية تكنولوجيا المعلومات · مختبر هياكل البيانات",
      exportCsv: "تصدير CSV",
      navStudents: "المصفوفة الديناميكية",
      navCourses: "القائمة المترابطة",
      navQueue: "طابور الخدمات",
      navSpecs: "المواصفات والاختبارات",
      studentsTitle: "سجلات الطلبة — المصفوفة الديناميكية (DynamicArray)",
      studentsDesc: "تخزين متصل في الذاكرة مع مضاعفة السعة تلقائياً (2x) عند الامتلاء.",
      stuId: "الرقم الجامعي",
      stuName: "الاسم الكامل (إنجليزي لقاعدة البيانات)",
      stuMajor: "التخصص",
      stuGpa: "المعدل",
      addStudent: "إضافة طالب",
      searchIdLabel: "بحث بالرقم",
      searchBtn: "بحث",
      colIndex: "الفهرس",
      colAction: "الإجراء",
      daMemoryTitle: "مخزن الذاكرة المتصل (Heap Buffer)",
      coursesTitle: "الخطة الدراسية المتسلسلة — القائمة المترابطة (SinglyLinkedList)",
      coursesDesc: "عقد ديناميكية مرتبطة بمؤشرات أحادية الاتجاه مع دعم العكس الموضعي O(n).",
      courseCode: "رمز المساق",
      courseTitle: "اسم المساق (إنجليزي لقاعدة البيانات)",
      courseCredits: "الساعات",
      insertHead: "إضافة HEAD",
      insertTail: "إضافة TAIL",
      searchCode: "بحث",
      deleteCode: "حذف",
      reverseList: "عكس القائمة",
      llPointerTitle: "سلسلة المؤشرات (HEAD -> Node -> NULL)",
      colNextPtr: "المؤشر التالي",
      queueTitle: "مكتب خدمات الطلبة — طابور الخدمات (ServiceQueue FIFO)",
      queueDesc: "مخزن دائري بمؤشري البداية (FRONT) والنهاية (REAR) لخدمة المراجعين بالترتيب.",
      ticketStuName: "اسم الطالب (إنجليزي لقاعدة البيانات)",
      serviceDesk: "مكتب الخدمة",
      enqueueBtn: "إضافة تذكرة",
      dequeueBtn: "خدمة التالي (Dequeue)",
      sqVizTitle: "خط انتظار الخدمات (FIFO Circular Track)",
      specsTitle: "مواصفات الأنواع المجردة (ADT) واختبارات الوحدة الآلية",
      specsDesc: "التحقق من شروط الحدود (الامتلاء، الفراغ، مضاعفة السعة، وعكس المؤشرات) مباشرة من خادم C++17.",
      testsTitle: "نتائج اختبارات الوحدة",
      runTestsBtn: "تشغيل اختبارات C++",
      adtTitle: "مواصفات الأسبوع الأول (ADT)",
      zeroStlBadge: "Zero STL",
      adtColName: "الهيكل",
      adtColOps: "العمليات",
      adtColPre: "الشروط المسبقة",
      adtColTime: "التعقيد الزمني",
      undoTitle: "مكدس التراجع (LIFO)",
      undoBtn: "تراجع (Pop)",
      telemetryTitle: "سجل الحالة الفوري",
      metaBackend: "الخادم",
      metaStorage: "التخزين"
    }
  };

  let currentLang = "ar";
  let currentFontSize = 15;

  function setStatus(message, isError = false) {
    statusBanner.textContent = message;
    statusBanner.classList.toggle("is-error", isError);
  }

  function escapeHtml(str) {
    return String(str)
      .replace(/&/g, "&amp;")
      .replace(/</g, "&lt;")
      .replace(/>/g, "&gt;")
      .replace(/"/g, "&quot;");
  }

  async function apiRequest(url, options = {}) {
    const res = await fetch(url, options);
    const data = await res.json();
    if (!res.ok) {
      throw new Error(data.error || "Request failed");
    }
    return data;
  }

  // Interactive Linked-List Tab Switcher
  const tabs = document.querySelectorAll(".ll-tab");
  const panels = document.querySelectorAll(".lab-panel");

  tabs.forEach((tab) => {
    tab.addEventListener("click", () => {
      const target = tab.getAttribute("data-tab");
      tabs.forEach((t) => {
        const isActive = t === tab;
        t.classList.toggle("active", isActive);
        t.setAttribute("aria-selected", isActive ? "true" : "false");
      });
      panels.forEach((p) => {
        p.hidden = p.id !== `panel-${target}`;
      });
    });
  });

  function renderStudents(data, highlightId = null) {
    document.getElementById("badge-students").textContent = data.size;
    document.getElementById("da-metrics").textContent =
      `size: ${data.size} | capacity: ${data.capacity}`;

    const pct = Math.round((data.size / data.capacity) * 100);
    const fill = document.getElementById("da-progress-fill");
    const wrap = document.getElementById("da-progress-wrap");
    fill.style.width = `${pct}%`;
    fill.classList.toggle("is-full", data.size === data.capacity);
    wrap.setAttribute("aria-valuenow", String(pct));

    const note = document.getElementById("da-resize-note");
    if (data.size === data.capacity) {
      note.textContent = currentLang === "ar"
        ? `${data.size} / ${data.capacity} — ممتلئة 100% -> الإضافة التالية تضاعف السعة 2x`
        : `${data.size} / ${data.capacity} — 100% Full -> Next Insert Triggers 2x Resize`;
    } else {
      note.textContent = `${data.size} / ${data.capacity} (${pct}%)`;
    }

    const slots = document.getElementById("da-slots");
    const tbody = document.getElementById("students-tbody");
    slots.innerHTML = "";
    tbody.innerHTML = "";

    for (let i = 0; i < data.capacity; i++) {
      const slot = document.createElement("div");
      if (i < data.students.length) {
        const stu = data.students[i];
        slot.className = "mem-slot" + (highlightId === stu.id ? " highlight" : "");
        slot.textContent = `[${i}] #${stu.id}`;
      } else {
        slot.className = "mem-slot empty";
        slot.textContent = `[${i}] FREE`;
      }
      slots.appendChild(slot);
    }

    const delLabel = currentLang === "ar" ? "حذف" : "Delete";
    data.students.forEach((stu) => {
      const tr = document.createElement("tr");
      tr.innerHTML = `
        <td><code>${stu.index}</code></td>
        <td dir="ltr"><code>${stu.id}</code></td>
        <td dir="ltr">${escapeHtml(stu.name)}</td>
        <td dir="ltr">${escapeHtml(stu.major)}</td>
        <td dir="ltr"><code>${Number(stu.gpa).toFixed(2)}</code></td>
        <td><button type="button" class="btn-danger-ghost btn-sm btn-del-stu" data-id="${stu.id}">${delLabel}</button></td>
      `;
      tbody.appendChild(tr);
    });

    tbody.querySelectorAll(".btn-del-stu").forEach((btn) => {
      btn.addEventListener("click", async () => {
        try {
          const id = Number(btn.getAttribute("data-id"));
          const updated = await apiRequest("/api/students", {
            method: "POST",
            headers: { "Content-Type": "application/json" },
            body: JSON.stringify({ action: "delete", id })
          });
          renderStudents(updated);
          await refreshUndo();
          setStatus(currentLang === "ar"
            ? `تم حذف الطالب #${id} وحفظ العملية في مكدس التراجع.`
            : `Deleted student #${id} and pushed snapshot to UndoStack.`);
        } catch (err) {
          setStatus(err.message, true);
        }
      });
    });
  }

  function renderCourses(data) {
    document.getElementById("badge-courses").textContent = data.size;
    document.getElementById("ll-metrics").textContent = `nodes: ${data.size}`;
    document.getElementById("ll-ends-note").textContent = `HEAD: ${data.headCode} | TAIL: ${data.tailCode}`;

    const chain = document.getElementById("ll-chain");
    const tbody = document.getElementById("courses-tbody");
    chain.innerHTML = "";
    tbody.innerHTML = "";

    const headTag = document.createElement("span");
    headTag.className = "ptr-tag ptr-head";
    headTag.textContent = "[HEAD]";
    chain.appendChild(headTag);

    data.courses.forEach((course) => {
      const arrow = document.createElement("span");
      arrow.className = "ptr-connector";
      arrow.innerHTML = '<svg viewBox="0 0 24 12" width="22" height="12"><path d="M0 6h20m0 0l-4-4m4 4l-4 4" stroke="currentColor" stroke-width="1.5" fill="none" stroke-linecap="round" stroke-linejoin="round"/></svg>';
      chain.appendChild(arrow);

      const box = document.createElement("div");
      const isHit = data.highlightCode && data.highlightCode === course.code;
      box.className = "ll-node-card" + (isHit ? " highlight" : "");
      box.innerHTML = `
        <span class="ll-node-body"><strong>${escapeHtml(course.code)}</strong> · ${escapeHtml(course.title)} (${course.credits}h)</span>
        <span class="ll-node-next">next: ${escapeHtml(course.nextCode)}</span>
      `;
      chain.appendChild(box);

      const tr = document.createElement("tr");
      tr.innerHTML = `
        <td><code>${course.index}</code></td>
        <td dir="ltr"><code>${escapeHtml(course.code)}</code></td>
        <td dir="ltr">${escapeHtml(course.title)}</td>
        <td><code>${course.credits}</code></td>
        <td dir="ltr"><code>-&gt; ${escapeHtml(course.nextCode)}</code></td>
      `;
      tbody.appendChild(tr);
    });

    const tailArrow = document.createElement("span");
    tailArrow.className = "ptr-connector";
    tailArrow.innerHTML = '<svg viewBox="0 0 24 12" width="22" height="12"><path d="M0 6h20m0 0l-4-4m4 4l-4 4" stroke="currentColor" stroke-width="1.5" fill="none" stroke-linecap="round" stroke-linejoin="round"/></svg>';
    chain.appendChild(tailArrow);

    const nullTag = document.createElement("span");
    nullTag.className = "ptr-tag ptr-null";
    nullTag.textContent = "[NULL]";
    chain.appendChild(nullTag);
  }

  function renderQueue(data) {
    document.getElementById("badge-queue").textContent = data.size;
    document.getElementById("sq-metrics").textContent =
      `size: ${data.size}/${data.capacity} | front: ${data.frontIndex} | rear: ${data.rearIndex}`;
    const visual = document.getElementById("sq-visual");
    visual.innerHTML = "";

    if (data.tickets.length === 0) {
      visual.textContent = currentLang === "ar" ? "الطابور فارغ." : "Queue is empty.";
      return;
    }

    data.tickets.forEach((t, idx) => {
      const div = document.createElement("div");
      const isFront = idx === 0;
      const isRear = idx === data.tickets.length - 1;
      div.className = "queue-card" + (isFront ? " is-front" : "");
      const ptrTag = isFront ? '<span class="ptr-inline">[FRONT]</span>' : (isRear ? '<span class="ptr-inline">[REAR]</span>' : "");
      div.innerHTML = `
        <div><strong>#${t.ticketId}</strong> ${escapeHtml(t.studentName)} ${ptrTag}</div>
        <div class="brand-subtitle">${escapeHtml(t.desk)}</div>
      `;
      visual.appendChild(div);
    });
  }

  function renderUndo(data) {
    document.getElementById("us-metrics").textContent =
      `size: ${data.size}/${data.capacity} | top: ${data.topIndex}`;
    const visual = document.getElementById("us-visual");
    visual.innerHTML = "";

    if (data.records.length === 0) {
      visual.textContent = currentLang === "ar" ? "مكدس التراجع فارغ." : "UndoStack is empty.";
      return;
    }

    data.records.forEach((rec, idx) => {
      const div = document.createElement("div");
      div.className = "stack-frame" + (idx === 0 ? " is-top" : "");
      div.innerHTML = `
        <div>
          <div><strong>${escapeHtml(rec.actionType)}</strong></div>
          <div class="brand-subtitle" dir="ltr">${escapeHtml(rec.description)}</div>
        </div>
        <span class="stack-tag">${idx === 0 ? "TOP" : "#" + rec.index}</span>
      `;
      visual.appendChild(div);
    });
  }

  async function refreshStudents() {
    renderStudents(await apiRequest("/api/students"));
  }

  async function refreshCourses() {
    renderCourses(await apiRequest("/api/courses"));
  }

  async function refreshQueue() {
    renderQueue(await apiRequest("/api/queue"));
  }

  async function refreshUndo() {
    renderUndo(await apiRequest("/api/undo"));
  }

  async function refreshAll() {
    try {
      await Promise.all([refreshStudents(), refreshCourses(), refreshQueue(), refreshUndo()]);
    } catch (err) {
      setStatus(err.message, true);
    }
  }

  document.getElementById("student-form").addEventListener("submit", async (e) => {
    e.preventDefault();
    try {
      const id = Number(document.getElementById("stu-id").value);
      const name = document.getElementById("stu-name").value.trim();
      const major = document.getElementById("stu-major").value;
      const gpa = Number(document.getElementById("stu-gpa").value);
      const data = await apiRequest("/api/students", {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({ id, name, major, gpa })
      });
      renderStudents(data, id);
      await refreshUndo();
      e.target.reset();
      setStatus(currentLang === "ar"
        ? `تمت إضافة الطالب #${id} (السعة = ${data.capacity}).`
        : `Appended student #${id} (capacity=${data.capacity}).`);
    } catch (err) {
      setStatus(err.message, true);
    }
  });

  document.getElementById("stu-search-btn").addEventListener("click", async () => {
    const id = Number(document.getElementById("stu-search-id").value);
    if (!id) {
      setStatus(currentLang === "ar" ? "أدخل رقماً جامعياً صالحاً." : "Enter a valid Student ID.", true);
      return;
    }
    try {
      const hit = await apiRequest(`/api/students?id=${encodeURIComponent(id)}`);
      await refreshStudents();
      const slots = document.getElementById("da-slots").children;
      if (slots[hit.index]) slots[hit.index].classList.add("highlight");
      setStatus(currentLang === "ar"
        ? `تم العثور على ${hit.student.name} عند الفهرس ${hit.index}.`
        : `Found ${hit.student.name} at index ${hit.index}.`);
    } catch (err) {
      setStatus(err.message, true);
    }
  });

  async function handleCourseAction(action) {
    const code = document.getElementById("course-code").value.trim();
    const title = document.getElementById("course-title").value.trim();
    const credits = Number(document.getElementById("course-credits").value || 3);
    try {
      const data = await apiRequest("/api/courses", {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({ action, code, title, credits })
      });
      renderCourses(data);
      await refreshUndo();
      setStatus(currentLang === "ar"
        ? `تم تنفيذ '${action}' على القائمة المترابطة.`
        : `LinkedList '${action}' completed.`);
    } catch (err) {
      setStatus(err.message, true);
    }
  }

  document.getElementById("course-head-btn").addEventListener("click", () => handleCourseAction("insert_head"));
  document.getElementById("course-tail-btn").addEventListener("click", () => handleCourseAction("insert_tail"));
  document.getElementById("course-search-btn").addEventListener("click", () => handleCourseAction("search"));
  document.getElementById("course-delete-btn").addEventListener("click", () => handleCourseAction("delete"));
  document.getElementById("course-reverse-btn").addEventListener("click", () => handleCourseAction("reverse"));

  document.getElementById("queue-form").addEventListener("submit", async (e) => {
    e.preventDefault();
    try {
      const studentName = document.getElementById("ticket-student").value.trim();
      const desk = document.getElementById("ticket-desk").value;
      const data = await apiRequest("/api/queue", {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({ action: "enqueue", studentName, desk })
      });
      renderQueue(data);
      await refreshUndo();
      e.target.reset();
      setStatus(currentLang === "ar"
        ? `تمت إضافة تذكرة للطالب ${studentName}.`
        : `Enqueued ticket for ${studentName}.`);
    } catch (err) {
      setStatus(err.message, true);
    }
  });

  document.getElementById("dequeue-btn").addEventListener("click", async () => {
    try {
      const data = await apiRequest("/api/queue", {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({ action: "dequeue" })
      });
      renderQueue(data);
      await refreshUndo();
      setStatus(currentLang === "ar"
        ? "تمت خدمة التذكرة الأولى من مقدمة الطابور."
        : "Served next ticket from ServiceQueue front.");
    } catch (err) {
      setStatus(err.message, true);
    }
  });

  document.getElementById("undo-btn").addEventListener("click", async () => {
    try {
      const data = await apiRequest("/api/undo", { method: "POST" });
      await refreshAll();
      setStatus(currentLang === "ar"
        ? `تم التراجع: ${data.rolledBack}`
        : `Rolled back: ${data.rolledBack}`);
    } catch (err) {
      setStatus(err.message, true);
    }
  });

  document.getElementById("run-tests-btn").addEventListener("click", async () => {
    try {
      const report = await apiRequest("/api/run-tests", { method: "POST" });
      document.getElementById("badge-tests").textContent = `${report.passed}/${report.total}`;
      document.getElementById("test-summary").textContent = `${report.passed}/${report.total} passed`;
      const list = document.getElementById("test-results");
      list.innerHTML = "";
      report.tests.forEach((t) => {
        const li = document.createElement("li");
        li.className = "test-item" + (t.passed ? "" : " fail");
        li.textContent = `[${t.passed ? "PASS" : "FAIL"}] ${t.name}`;
        list.appendChild(li);
      });
      setStatus(currentLang === "ar"
        ? `اكتملت اختبارات الوحدة: نجح ${report.passed}/${report.total}.`
        : `Unit tests finished: ${report.passed}/${report.total} passed.`);
    } catch (err) {
      setStatus(err.message, true);
    }
  });

  document.getElementById("lang-toggle").addEventListener("click", () => {
    currentLang = currentLang === "en" ? "ar" : "en";
    document.documentElement.lang = currentLang;
    document.documentElement.dir = currentLang === "ar" ? "rtl" : "ltr";
    const dict = i18n[currentLang];
    document.querySelectorAll("[data-i18n]").forEach((el) => {
      const key = el.getAttribute("data-i18n");
      if (dict[key]) el.textContent = dict[key];
    });
    refreshAll();
  });

  function updateFontSize(delta) {
    currentFontSize = Math.min(20, Math.max(12, currentFontSize + delta));
    document.documentElement.style.setProperty("--base-font-size", `${currentFontSize}px`);
  }

  document.getElementById("font-inc").addEventListener("click", () => updateFontSize(1.5));
  document.getElementById("font-dec").addEventListener("click", () => updateFontSize(-1.5));
  document.getElementById("font-reset").addEventListener("click", () => {
    currentFontSize = 15;
    document.documentElement.style.setProperty("--base-font-size", "15px");
  });

  refreshAll();
})();
