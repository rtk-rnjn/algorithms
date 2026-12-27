from __future__ import annotations

import unittest
import xml.etree.ElementTree as ET
from urllib.parse import quote

import pygments
from flask import url_for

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

    def test_sitemap_robots_and_snippet_canonical_metadata(self) -> None:
        client = app.test_client()
        with app.app_context():
            documents = get_documents()[:2]

        original_site_url = app.config["SITE_URL"]
        app.config["SITE_URL"] = "https://example.test"
        try:
            sitemap_response = client.get("/sitemap.xml")
            sitemap = ET.fromstring(sitemap_response.data)
            namespace = {"s": "http://www.sitemaps.org/schemas/sitemap/0.9"}
            locations = [node.text for node in sitemap.findall("s:url/s:loc", namespace)]

            self.assertEqual(sitemap_response.status_code, 200)
            self.assertEqual(sitemap_response.mimetype, "application/xml")
            self.assertIn("https://example.test/", locations)
            with app.test_request_context():
                expected_urls = [f"https://example.test{url_for('view', subpath=document.path)}" for document in documents]
            for expected_url in expected_urls:
                self.assertIn(expected_url, locations)

            robots = client.get("/robots.txt")
            self.assertEqual(robots.status_code, 200)
            self.assertIn("Sitemap: https://example.test/sitemap.xml", robots.get_data(as_text=True))

            pages = [
                client.get(f"/view/{quote(document.path, safe='/')}").get_data(as_text=True)
                for document in documents
            ]
            self.assertNotEqual(
                [page.split("<title>", 1)[1].split("</title>", 1)[0] for page in pages][0],
                [page.split("<title>", 1)[1].split("</title>", 1)[0] for page in pages][1],
            )
            for page, expected_url in zip(pages, expected_urls):
                self.assertIn(f'href="{expected_url}"', page)
                self.assertIn('<meta name="description" content="View, run, and compare', page)
        finally:
            app.config["SITE_URL"] = original_site_url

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
