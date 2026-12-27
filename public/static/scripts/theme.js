/* Theme: Dark -> Light. Loaded in <head> so the right theme is
   set before first paint (no white flash). */
(function () {
    'use strict';

    var KEY = 'theme';
    var ORDER = ['dark', 'light'];
    var ICONS = { light: 'fa-sun', dark: 'fa-moon' };
    var LABELS = { light: 'Theme: light', dark: 'Theme: dark' };
    var root = document.documentElement;

    function read() {
        try {
            var value = localStorage.getItem(KEY);
            return ORDER.indexOf(value) > -1 ? value : 'dark';
        } catch (e) {
            return 'dark';
        }
    }

    function write(value) {
        try {
            localStorage.setItem(KEY, value);
        } catch (e) { /* storage blocked: the choice just won't persist */ }
    }

    function resolve(pref) {
        return pref;
    }

    function paintControls(pref) {
        var buttons = document.querySelectorAll('[data-theme-toggle]');
        for (var i = 0; i < buttons.length; i++) {
            var button = buttons[i];
            var icon = button.querySelector('i');
            button.setAttribute('aria-label', LABELS[pref] + ' (click to change)');
            button.setAttribute('title', LABELS[pref]);
            if (icon) icon.className = 'fas ' + ICONS[pref];
        }
    }

    function apply(pref) {
        var theme = resolve(pref);
        root.setAttribute('data-bs-theme', theme);
        root.setAttribute('data-theme-pref', pref);
        paintControls(pref);
        document.dispatchEvent(new CustomEvent('themechange', { detail: { preference: pref, theme: theme } }));
    }

    apply(read());

    document.addEventListener('DOMContentLoaded', function () { paintControls(read()); });

    document.addEventListener('click', function (event) {
        var button = event.target.closest ? event.target.closest('[data-theme-toggle]') : null;
        if (!button) return;
        var next = ORDER[(ORDER.indexOf(read()) + 1) % ORDER.length];
        write(next);
        apply(next);
    });

})();
