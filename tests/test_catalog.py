import unittest

from server.catalog import find_language_versions
from server.search import make_document


class LanguageVersionTests(unittest.TestCase):
    def test_matches_exact_relative_stem_only_in_same_collection_and_folder(self) -> None:
        documents = [
            make_document("Algorithms/Python/searching/binary_search.py", ""),
            make_document("Algorithms/C++/searching/binary_search.cpp", ""),
            make_document("Algorithms/Go/searching/binary_search.go", ""),
            make_document("Algorithms/C++/sorting/binary_search.cpp", ""),
            make_document("DataStructures/Python/searching/binary_search.py", ""),
        ]

        matches = find_language_versions(documents[0], documents)

        self.assertEqual({document.path for document in matches}, {documents[0].path, documents[1].path, documents[2].path})

    def test_matches_only_explicitly_declared_filename_aliases(self) -> None:
        paths = [
            "Algorithms/Java/FastestInverseSquareRoot.java",
            "Algorithms/Python/fastest_inverse_square_root.py",
            "Algorithms/Go/fastest_inverse_square_root.go",
            "Algorithms/C/fastest_inverse_square_root.c",
            "Algorithms/C++/fastest_inverse_square_root.cpp",
        ]
        documents = [make_document(path, "") for path in paths]

        self.assertEqual({doc.path for doc in find_language_versions(documents[0], documents)}, set(paths))


if __name__ == "__main__":
    unittest.main()
