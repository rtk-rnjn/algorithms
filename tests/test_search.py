import unittest

from server.search import parse_search_query, search_codes


class SearchTests(unittest.TestCase):
    def setUp(self) -> None:
        self.documents = [
            ("Algorithms/Python/searching/binary_search.py", "def binary_search(values, target):\n    return -1\n"),
            ("Algorithms/C++/sorting/merge_sort.cpp", "void merge_sort() {}"),
            ("CP/LeetCode/Python/two_sum.py", "def two_sum(nums, target):\n    return []\n"),
            ("DataStructures/Python/linked_list.py", "class LinkedList: pass"),
        ]

    def test_parser_handles_qualified_language_and_directory(self) -> None:
        self.assertEqual(
            parse_search_query("binary serch lang:Python in:algo").text,
            "binary serch",
        )
        self.assertEqual(
            parse_search_query("binary serch lang:Python in:algo").language,
            "py",
        )
        self.assertEqual(
            parse_search_query("binary serch lang:Python in:algo").directory,
            "Algorithms",
        )

    def test_typo_matches_filename_and_respects_filters(self) -> None:
        results = search_codes("binary serch lang:py in:algo", self.documents)

        self.assertEqual([result[2] for result in results], ["Algorithms/Python/searching/binary_search.py"])

    def test_content_search_and_empty_filter_query(self) -> None:
        results = search_codes("LinkedList lang:py in:ds", self.documents)

        self.assertEqual([result[2] for result in results], ["DataStructures/Python/linked_list.py"])
        self.assertEqual(search_codes("lang:py in:algo", self.documents), [])

    def test_language_alias_selects_exact_extension(self) -> None:
        results = search_codes("merge sort lang:c++", self.documents)

        self.assertEqual([result[2] for result in results], ["Algorithms/C++/sorting/merge_sort.cpp"])


if __name__ == "__main__":
    unittest.main()
