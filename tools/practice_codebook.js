// SPDX-License-Identifier: MIT
(() => {
  const forms = Array.from(document.querySelectorAll("form[data-practice]"));
  const progress = document.getElementById("practice-progress");
  const solved = new Set();

  for (const form of forms) {
    const name = form.dataset.practice;
    const key = "cp-practice-solved:" + name;
    const status = form.querySelector("[role=status]");
    const answer = form.nextElementSibling;

    try {
      if (localStorage.getItem(key) === "1") {
        solved.add(name);
        status.textContent = "Previously solved.";
      }
    } catch {
      // Choice checks also work when storage is unavailable.
    }
    form.hidden = false;
    form.addEventListener("submit", event => {
      event.preventDefault();
      const choice = form.querySelector("input:checked");
      if (!choice) return;
      status.textContent = choice.dataset.feedback;
      if (choice.value !== form.dataset.answer) return;
      solved.add(name);
      progress.textContent = `${solved.size} of ${forms.length} solved`;
      answer.open = true;
      try {
        localStorage.setItem(key, "1");
      } catch {
        // The current page still tracks this attempt.
      }
    });
  }

  progress.textContent = `${solved.size} of ${forms.length} solved`;
  progress.hidden = false;

  function revealExercise(hash) {
    if (!hash.startsWith("#practice-")) return;
    const exercise = document.getElementById(hash.slice(1));
    const topic = exercise?.closest(".practice-topic");
    if (topic) topic.open = true;
  }

  for (const link of document.querySelectorAll("[data-reference-exercise]")) {
    link.addEventListener("click", () => revealExercise(link.hash));
  }
  window.addEventListener("hashchange", () => revealExercise(window.location.hash));
  revealExercise(window.location.hash);
})();
