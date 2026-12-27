(function () {
    'use strict';

    var script = document.currentScript;
    var randomUrl = script.dataset.randomUrl;
    var searchUrl = script.dataset.searchUrl;

    function isTyping(target) {
        return Boolean(target.isContentEditable || (target.closest && target.closest('input, textarea, select, [contenteditable="true"], [role="textbox"]')));
    }

    document.addEventListener('keydown', function (event) {
        if (event.ctrlKey || event.altKey || event.metaKey || isTyping(event.target)) return;

        var key = event.key.toLowerCase();
        if (key === '/') {
            event.preventDefault();
            var search = document.querySelector('.search-field, input[name="search"]');
            if (search) search.focus();
            else window.location.assign(searchUrl);
        } else if (key === 'r') {
            window.location.assign(randomUrl);
        } else if (key === 'c') {
            var copyButton = document.getElementById('copy-code');
            if (copyButton) copyButton.click();
        }
    });
})();
