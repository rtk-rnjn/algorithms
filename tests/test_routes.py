from __future__ import annotations

import unittest
from urllib.parse import quote

from server import app
from server.catalog import get_documents
from server.routes.index import get_pythontutor_url


class ServerRouteTests(unittest.TestCase):
    def test_visualizer_url_appends_parameters_once(self) -> None:
        url = get_pythontutor_url("print('hello')", "py")

        self.assertEqual(url.count("http://"), 1)
        self.assertIn("&py=3&curInstr=0&verticalStack=false", url)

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
