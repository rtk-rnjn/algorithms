/* Theme: Auto (follow the OS) -> Light -> Dark.  Loaded in <head> so the right theme is
   set before first paint (no white flash). */
(function () {
    "use strict";

    var KEY = "theme";
    var ORDER = ["auto", "light", "dark"];
    var ICONS = { auto: "fa-adjust", light: "fa-sun", dark: "fa-moon" };
    var LABELS = { auto: "Theme: follow system", light: "Theme: light", dark: "Theme: dark" };
    var root = document.documentElement;
    var media = window.matchMedia ? window.matchMedia("(prefers-color-scheme: dark)") : null;

    function read() {
        try {
            var value = localStorage.getItem(KEY);
            return ORDER.indexOf(value) > -1 ? value : "auto";
        } catch (e) {
            return "auto";
        }
    }

    function write(value) {
        try {
            if (value === "auto") localStorage.removeItem(KEY);
            else localStorage.setItem(KEY, value);
        } catch (e) { /* storage blocked: the choice just won't persist */ }
    }

    function resolve(pref) {
        if (pref === "auto") return media && media.matches ? "dark" : "light";
        return pref;
    }

    function paintControls(pref) {
        var buttons = document.querySelectorAll("[data-theme-toggle]");
        for (var i = 0; i < buttons.length; i++) {
            var button = buttons[i];
            var icon = button.querySelector("i");
            button.setAttribute("aria-label", LABELS[pref] + " (click to change)");
            button.setAttribute("title", LABELS[pref]);
            if (icon) icon.className = "fas " + ICONS[pref];
        }
    }

    function apply(pref) {
        var theme = resolve(pref);
        root.setAttribute("data-bs-theme", theme);
        root.setAttribute("data-theme-pref", pref);
        paintControls(pref);
        document.dispatchEvent(new CustomEvent("themechange", { detail: { preference: pref, theme: theme } }));
    }

    apply(read());

    document.addEventListener("DOMContentLoaded", function () { paintControls(read()); });

    document.addEventListener("click", function (event) {
        var button = event.target.closest ? event.target.closest("[data-theme-toggle]") : null;
        if (!button) return;
        var next = ORDER[(ORDER.indexOf(read()) + 1) % ORDER.length];
        write(next);
        apply(next);
    });

    function onSystemChange() { if (read() === "auto") apply("auto"); }
    if (media) {
        if (media.addEventListener) media.addEventListener("change", onSystemChange);
        else if (media.addListener) media.addListener(onSystemChange);
    }
})();
