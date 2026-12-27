from __future__ import annotations

import unittest
from urllib.parse import quote

import pygments

from server import app
from server.catalog import get_documents
from server.routes.index import code_to_html, get_pythontutor_url, lexer_for, natural_sort_key


class ServerRouteTests(unittest.TestCase):
    def test_visualizer_url_appends_parameters_once(self) -> None:
        url = get_pythontutor_url("print('hello')", "py")

        self.assertEqual(url.count("http://"), 1)
        self.assertIn("&py=3&curInstr=0&verticalStack=false", url)

    def test_code_highlighting_uses_language_lexers_and_theme_scoped_styles(self) -> None:
        self.assertIsInstance(lexer_for("hello.go"), pygments.lexers.GoLexer)
        self.assertIsInstance(lexer_for("hello.cpp"), pygments.lexers.CppLexer)
        html, css = code_to_html("package main\n", "hello.go")

        self.assertIn('href="#L1"', html)
        self.assertIn('id="L1"', html)
        self.assertIn('data-bs-theme="dark"] .highlight', css)
        self.assertIn('data-bs-theme="light"] .highlight', css)

    def test_natural_sort_key_orders_numbered_files_naturally(self) -> None:
        self.assertEqual(
            sorted(("sample10.py", "sample2.py", "sample1.py"), key=natural_sort_key),
            ["sample1.py", "sample2.py", "sample10.py"],
        )

    def test_snippet_page_has_breadcrumbs_and_mobile_panel_tabs(self) -> None:
        client = app.test_client()
        with app.app_context():
            document = next(doc for doc in get_documents() if doc.path == "CP/LeetCode/Python/1.py")

        response = client.get(f"/view/{quote(document.path, safe='/')}")
        page = response.get_data(as_text=True)

        self.assertEqual(response.status_code, 200)
        self.assertIn('aria-label="breadcrumb"', page)
        self.assertIn("CP", page)
        self.assertIn('data-panel="code-panel"', page)
        self.assertIn('data-panel="output-panel"', page)
        self.assertIn('querySelector(\'.highlight td.code pre\')', page)

    def test_search_filter_pills_apply_and_remove_qualifiers(self) -> None:
        client = app.test_client()
        response = client.get("/search", query_string={"search": "two sum lang:py in:cp"})
        page = response.get_data(as_text=True)

        self.assertEqual(response.status_code, 200)
        self.assertIn('value="two sum lang:py in:cp"', page)
        self.assertIn("Language: Python", page)
        self.assertIn("Category: CP", page)
        self.assertIn("search=two+sum+in:cp", page)
        self.assertIn("search=two+sum+lang:py", page)

    def test_pages_render_and_snippet_actions_work(self) -> None:
        client = app.test_client()

        for path in ("/", "/browse", "/search", "/stats"):
            with self.subTest(path=path):
                self.assertEqual(client.get(path).status_code, 200)

        with app.app_context():
            document = get_documents()[0]

        encoded_path = quote(document.path, safe="/")
        for path in (f"/view/{encoded_path}", f"/raw/{encoded_path}", f"/download/{encoded_path}"):
            with self.subTest(path=path):
                self.assertEqual(client.get(path).status_code, 200)


if __name__ == "__main__":
    unittest.main()
