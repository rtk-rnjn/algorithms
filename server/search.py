from __future__ import annotations

import re
import urllib.parse
from collections.abc import Iterable
from dataclasses import dataclass
from pathlib import PurePosixPath

from rapidfuzz import fuzz, process

LANGUAGES = {
    "c": "c",
    "c++": "cpp",
    "cpp": "cpp",
    "go": "go",
    "java": "java",
    "javascript": "js",
    "js": "js",
    "py": "py",
    "python": "py",
}

DIRECTORIES = {
    "algo": "Algorithms",
    "algorithms": "Algorithms",
    "cp": "CP",
    "ds": "DataStructures",
    "datastructures": "DataStructures",
}

QUALIFIER_RE = re.compile(r"(?<!\S)(lang|in):(\S+)", re.IGNORECASE)
MIN_SCORE = 45
CONTENT_SCORE_WEIGHT = 0.7
RESULT_LIMIT = 5


@dataclass(frozen=True)
class SearchQuery:
    text: str
    language: str | None
    directory: str | None


def parse_search_query(query: str) -> SearchQuery:
    query = urllib.parse.unquote(query).casefold()
    language: str | None = None
    directory: str | None = None

    def remove_qualifier(match: re.Match[str]) -> str:
        nonlocal language, directory
        qualifier, value = match.groups()
        value = value.strip(" ,;")

        if qualifier.casefold() == "lang" and value in LANGUAGES:
            language = LANGUAGES[value]
            return " "
        if qualifier.casefold() == "in" and value in DIRECTORIES:
            directory = DIRECTORIES[value]
            return " "
        return match.group(0)

    remaining = QUALIFIER_RE.sub(remove_qualifier, query)
    terms: list[str] = []

    for term in remaining.split():
        normalized_term = term.strip(" ,;")
        if language is None and normalized_term in LANGUAGES:
            language = LANGUAGES[normalized_term]
        elif directory is None and normalized_term in DIRECTORIES:
            directory = DIRECTORIES[normalized_term]
        else:
            terms.append(term)

    return SearchQuery(" ".join(terms).strip(), language, directory)


def search_codes(query: str, documents: Iterable[tuple[str, str]]) -> list[tuple[str, int, str]]:
    parsed = parse_search_query(query)
    if not parsed.text:
        return []

    candidates = [
        (filename, code)
        for filename, code in documents
        if (parsed.language is None or filename.casefold().endswith(f".{parsed.language}"))
        and (parsed.directory is None or filename.startswith(f"{parsed.directory}/"))
    ]
    if not candidates:
        return []

    names = {
        filename: f"{PurePosixPath(filename).parent.name} {PurePosixPath(filename).stem}".replace("_", " ").replace("-", " ")
        for filename, _ in candidates
    }
    contents = {filename: code for filename, code in candidates}

    name_scores = {filename: score for _, score, filename in process.extract(parsed.text, names, scorer=fuzz.WRatio, limit=None)}
    content_scores = {filename: score for _, score, filename in process.extract(parsed.text, contents, scorer=fuzz.token_set_ratio, limit=None)}
    code_by_filename = dict(candidates)

    ranked = []
    for filename in names:
        score = max(name_scores[filename], content_scores[filename] * CONTENT_SCORE_WEIGHT)
        if score >= MIN_SCORE:
            ranked.append((code_by_filename[filename], round(score), filename))

    ranked.sort(key=lambda result: (-result[1], result[2].casefold()))
    return ranked[:RESULT_LIMIT]
