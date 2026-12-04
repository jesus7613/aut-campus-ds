/**
 * Draggable HTML5 Canvas Data-Cubes Background
 * Renders interactive data structure cubes connected by pointer vectors
 * on AUT Deep Slate (#0B1320) without blocking UI form interactions.
 */
(function () {
  const canvas = document.getElementById("ds-canvas");
  if (!canvas) return;
  const ctx = canvas.getContext("2d");

  let width = 0;
  let height = 0;
  let draggedCube = null;
  let offsetX = 0;
  let offsetY = 0;

  const labels = ["0xA1", "0xB4", "HEAD", "TAIL", "TOP", "FRONT", "REAR", "2x"];
  const cubes = [];

  function resizeCanvas() {
    width = canvas.width = window.innerWidth;
    height = canvas.height = window.innerHeight;
  }

  function initCubes() {
    cubes.length = 0;
    for (let i = 0; i < labels.length; i++) {
      cubes.push({
        x: 80 + ((i * 170) % Math.max(300, width - 160)),
        y: 120 + ((i * 110) % Math.max(240, height - 200)),
        vx: (i % 2 === 0 ? 1 : -1) * 0.25,
        vy: (i % 3 === 0 ? 1 : -1) * 0.2,
        size: 42,
        label: labels[i]
      });
    }
  }

  function draw() {
    ctx.clearRect(0, 0, width, height);

    // Draw pointer lines between consecutive cubes
    ctx.strokeStyle = "rgba(0, 150, 199, 0.22)";
    ctx.lineWidth = 1.5;
    for (let i = 0; i < cubes.length - 1; i++) {
      const a = cubes[i];
      const b = cubes[i + 1];
      ctx.beginPath();
      ctx.moveTo(a.x + a.size / 2, a.y + a.size / 2);
      ctx.lineTo(b.x + b.size / 2, b.y + b.size / 2);
      ctx.stroke();
    }

    // Update & render each cube
    for (let i = 0; i < cubes.length; i++) {
      const c = cubes[i];
      if (c !== draggedCube) {
        c.x += c.vx;
        c.y += c.vy;
        if (c.x < 10 || c.x + c.size > width - 10) c.vx *= -1;
        if (c.y < 10 || c.y + c.size > height - 10) c.vy *= -1;
      }

      ctx.fillStyle = c === draggedCube ? "rgba(244, 180, 0, 0.22)" : "rgba(0, 90, 156, 0.18)";
      ctx.strokeStyle = c === draggedCube ? "rgba(244, 180, 0, 0.7)" : "rgba(51, 65, 85, 0.7)";
      ctx.lineWidth = 1.5;
      ctx.fillRect(c.x, c.y, c.size, c.size);
      ctx.strokeRect(c.x, c.y, c.size, c.size);

      ctx.fillStyle = "rgba(148, 163, 184, 0.75)";
      ctx.font = "11px Consolas, monospace";
      ctx.textAlign = "center";
      ctx.textBaseline = "middle";
      ctx.fillText(c.label, c.x + c.size / 2, c.y + c.size / 2);
    }

    requestAnimationFrame(draw);
  }

  function findCubeAt(px, py) {
    for (let i = cubes.length - 1; i >= 0; i--) {
      const c = cubes[i];
      if (px >= c.x && px <= c.x + c.size && py >= c.y && py <= c.y + c.size) {
        return c;
      }
    }
    return null;
  }

  function isInteractiveTarget(target) {
    if (!target) return false;
    return Boolean(target.closest("input, select, button, a, table, .card"));
  }

  window.addEventListener("mousedown", function (e) {
    if (isInteractiveTarget(e.target)) return;
    const hit = findCubeAt(e.clientX, e.clientY);
    if (hit) {
      draggedCube = hit;
      offsetX = e.clientX - hit.x;
      offsetY = e.clientY - hit.y;
    }
  });

  window.addEventListener("mousemove", function (e) {
    if (!draggedCube) return;
    draggedCube.x = e.clientX - offsetX;
    draggedCube.y = e.clientY - offsetY;
  });

  window.addEventListener("mouseup", function () {
    draggedCube = null;
  });

  window.addEventListener("resize", resizeCanvas);

  resizeCanvas();
  initCubes();
  requestAnimationFrame(draw);
})();
