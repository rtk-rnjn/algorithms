(function () {
    'use strict';

    var key = 'particles';
    var script = document.currentScript;
    var particleScriptUrl = script.dataset.particlesScript;
    var configUrl = script.dataset.particlesConfig;
    var container = document.getElementById('particles-js');
    var reducedMotion = window.matchMedia && window.matchMedia('(prefers-reduced-motion: reduce)').matches;
    var enabled = readPreference();
    var loadVersion = 0;

    function readPreference() {
        try {
            var value = localStorage.getItem(key);
            return value === 'on' || (value !== 'off' && !reducedMotion);
        } catch (error) {
            return !reducedMotion;
        }
    }

    function savePreference(value) {
        try {
            localStorage.setItem(key, value ? 'on' : 'off');
        } catch (error) { /* storage blocked: the choice remains active for this page */ }
    }

    function stop() {
        var instances = Array.isArray(window.pJSDom) ? window.pJSDom.slice() : [];
        instances.forEach(function (instance) {
            instance.pJS.fn.vendors.destroypJS();
        });
        window.pJSDom = [];
        container.replaceChildren();
    }

    function start(version) {
        if (!enabled || version !== loadVersion) return;
        if (!Array.isArray(window.pJSDom)) window.pJSDom = [];

        function loadConfig() {
            if (!enabled || version !== loadVersion) return;
            window.particlesJS.load('particles-js', configUrl, function () {
                if (!enabled || version !== loadVersion) stop();
            });
        }

        if (window.particlesJS) {
            loadConfig();
            return;
        }

        var particleScript = document.createElement('script');
        particleScript.src = particleScriptUrl;
        particleScript.onload = loadConfig;
        particleScript.onerror = function () {
            console.error('Unable to load background particles.');
        };
        document.head.appendChild(particleScript);
    }

    function paint() {
        container.classList.toggle('d-none', !enabled);
        document.querySelectorAll('[data-particles-toggle]').forEach(function (button) {
            button.setAttribute('aria-pressed', String(enabled));
            button.setAttribute('title', enabled ? 'Background particles: on' : 'Background particles: off');
            button.setAttribute('aria-label', enabled ? 'Turn background particles off' : 'Turn background particles on');
        });
    }

    function apply() {
        loadVersion += 1;
        paint();
        if (enabled) start(loadVersion);
        else stop();
    }

    document.addEventListener('click', function (event) {
        var button = event.target.closest && event.target.closest('[data-particles-toggle]');
        if (!button) return;
        enabled = !enabled;
        savePreference(enabled);
        apply();
    });

    apply();
})();
