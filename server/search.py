from __future__ import annotations

import re
from collections.abc import Iterable, Sequence
from dataclasses import dataclass, replace
from pathlib import PurePosixPath

from markupsafe import Markup, escape
from rapidfuzz import fuzz

LANGUAGE_NAMES = {
    "py": "Python",
    "cpp": "C++",
    "c": "C",
    "java": "Java",
    "js": "JavaScript",
    "go": "Go",
}

LANGUAGES = {
    "c": "c",
    "c++": "cpp",
    "cpp": "cpp",
    "go": "go",
    "golang": "go",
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

# Bare words that may act as a language filter ("binary search python").
# "c" and "go" are left out: they are far too common as ordinary words.
BARE_LANGUAGES = {key for key in LANGUAGES if key not in {"c", "go"}}

NUMBER_WORDS = {
    "1": "one", "2": "two", "3": "three", "4": "four", "5": "five",
    "6": "six", "7": "seven", "8": "eight", "9": "nine", "10": "ten",
}  # fmt: skip

QUALIFIER_RE = re.compile(r"(?<!\S)(lang|in):(\S*)", re.IGNORECASE)

MIN_SCORE = 55.0
CONTENT_SCORE = 58.0
RESULT_LIMIT = 5
SNIPPET_LENGTH = 240

_CAMEL_LOWER_UPPER = re.compile(r"(?<=[a-z0-9])(?=[A-Z])")
_CAMEL_ACRONYM = re.compile(r"(?<=[A-Z])(?=[A-Z][a-z])")
_DIGIT_LETTER = re.compile(r"(?<=\d)(?=[A-Za-z])")
_NON_WORD = re.compile(r"[\W_]+")


@dataclass(frozen=True)
class SearchQuery:
    text: str
    language: str | None = None
    directory: str | None = None
    ignored: tuple[str, ...] = ()


def resolve_language(value: str | None) -> str | None:
    return LANGUAGES.get((value or "").strip().casefold())


def resolve_collection(value: str | None) -> str | None:
    return DIRECTORIES.get((value or "").strip().casefold())


def parse_search_query(query: str) -> SearchQuery:
    """Split `two sum lang:cpp in:cp` into free text and filters.

    Unknown qualifier values (`lang:rust`, a half-typed `lang:`) are dropped from the text
    and reported in `ignored` instead of polluting the fuzzy match.
    """
    language: str | None = None
    directory: str | None = None
    ignored: list[str] = []

    def take(match: re.Match[str]) -> str:
        nonlocal language, directory
        qualifier = match.group(1).casefold()
        value = match.group(2).strip(" ,;").casefold()
        if qualifier == "lang" and value in LANGUAGES:
            language = LANGUAGES[value]
        elif qualifier == "in" and value in DIRECTORIES:
            directory = DIRECTORIES[value]
        else:
            ignored.append(match.group(0))
        return " "

    terms = QUALIFIER_RE.sub(take, query).split()

    if language is None and len(terms) > 1:
        for index, term in enumerate(terms):
            candidate = term.strip(" ,;").casefold()
            if candidate in BARE_LANGUAGES:
                language = LANGUAGES[candidate]
                del terms[index]
                break

    return SearchQuery(" ".join(terms), language, directory, tuple(ignored))


def tokenize(text: str) -> tuple[str, ...]:
    """`TwoSum_II-2.cpp` -> ('two', 'sum', 'ii', 'two').  Digits 1-10 become words so
    `3sum`, `3 sum` and `ThreeSum` all agree."""
    text = _CAMEL_LOWER_UPPER.sub(" ", text)
    text = _CAMEL_ACRONYM.sub(" ", text)
    text = _DIGIT_LETTER.sub(" ", text)
    words = _NON_WORD.sub(" ", text).casefold().split()
    return tuple(NUMBER_WORDS.get(word, word) for word in words)


@dataclass(frozen=True)
class Document:
    filename: str  # exactly as stored in the database
    path: str  # posix form, used in URLs
    code: str
    language: str
    collection: str
    directory: str
    name_tokens: tuple[str, ...]
    path_tokens: tuple[str, ...]
    code_lower: str
    lines: int
    size: int


def make_document(filename: str, code: str) -> Document:
    path = filename.replace("\\", "/").lstrip("/")
    posix = PurePosixPath(path)
    parents = posix.parts[:-1]
    return Document(
        filename=filename,
        path=path,
        code=code,
        language=posix.suffix.lstrip(".").casefold(),
        collection=parents[0] if parents else "",
        directory="/".join(parents),
        name_tokens=tokenize(posix.stem),
        path_tokens=tokenize(" ".join(parents)),
        code_lower=code.casefold(),
        lines=len(code.splitlines()),
        size=len(code.encode("utf-8")),
    )


@dataclass(frozen=True)
class Score:
    total: float
    name: float
    content: float


@dataclass(frozen=True)
class SearchResult:
    document: Document
    score: float
    matched_in: str  # "name", "code" or "filter"
    snippet: str

    @property
    def display_score(self) -> int:
        return min(100, round(self.score))


def _token_similarity(query_token: str, candidate: str) -> float:
    if query_token == candidate:
        return 100.0
    if len(query_token) >= 3 and candidate.startswith(query_token):
        return 92.0
    if len(candidate) >= 3 and query_token.startswith(candidate):
        return 80.0
    ratio = fuzz.ratio(query_token, candidate)  # typo tolerance: "sorrt" ~ "sort"
    return ratio if ratio >= 75 else 0.0


def _score_name(query_text: str, query_tokens: Sequence[str], doc: Document) -> float:
    per_token = []
    for token in query_tokens:
        in_name = max((_token_similarity(token, word) for word in doc.name_tokens), default=0.0)
        in_path = max((_token_similarity(token, word) for word in doc.path_tokens), default=0.0)
        per_token.append(max(in_name, in_path * 0.8))

    score = sum(per_token) / len(per_token)
    score -= 2.0 * min(max(0, len(doc.name_tokens) - len(query_tokens)), 5)  # unrelated extra words

    name_text = " ".join(doc.name_tokens)
    if name_text == query_text:
        score += 5.0
    elif query_text in name_text:
        score += 2.0

    # "twosum" vs "two sum": compare with the spaces removed
    joined_query, joined_name = query_text.replace(" ", ""), name_text.replace(" ", "")
    if joined_query == joined_name:
        score = max(score, 98.0)
    elif len(joined_query) >= 4 and joined_query in joined_name:
        score = max(score, 90.0 - 2.0 * min(len(doc.name_tokens), 5))
    return score


def _score_content(query_tokens: Sequence[str], doc: Document) -> float:
    significant = [token for token in query_tokens if len(token) >= 3]
    if significant and all(token in doc.code_lower for token in significant):
        return CONTENT_SCORE
    return 0.0


def score_document(query_text: str, query_tokens: Sequence[str], doc: Document) -> Score:
    name = _score_name(query_text, query_tokens, doc)
    content = _score_content(query_tokens, doc)
    return Score(max(name, content), name, content)


def make_snippet(code: str, tokens: Sequence[str], length: int = SNIPPET_LENGTH) -> str:
    lines = [line.strip() for line in code.splitlines()]
    significant = [token for token in tokens if len(token) >= 3]
    start = 0
    for index, line in enumerate(lines):
        lowered = line.casefold()
        if line and any(token in lowered for token in significant):
            start = index
            break
    snippet = "\n".join(line for line in lines[start:] if line)
    return snippet if len(snippet) <= length else snippet[: length - 1].rstrip() + "…"


def _matching_pool(documents: Iterable[Document], language: str | None, collection: str | None) -> list[Document]:
    return [doc for doc in documents if (language is None or doc.language == language) and (collection is None or doc.collection == collection)]


def search_documents(
    query: str,
    documents: Iterable[Document],
    *,
    language: str | None = None,
    collection: str | None = None,
    limit: int | None = RESULT_LIMIT,
) -> list[SearchResult]:
    """Rank documents for `query`.  Qualifiers inside the query win over the keyword
    arguments.  A query with only filters (`lang:cpp`) lists matching files alphabetically."""
    parsed = parse_search_query(query)
    language = parsed.language or language
    collection = parsed.directory or collection
    pool = _matching_pool(documents, language, collection)
    tokens = tokenize(parsed.text)

    if not tokens:
        if language is None and collection is None:
            return []
        ranked = [SearchResult(doc, 0.0, "filter", "") for doc in sorted(pool, key=lambda d: d.path.casefold())]
    else:
        query_text = " ".join(tokens)
        ranked = []
        for doc in pool:
            score = score_document(query_text, tokens, doc)
            if score.total >= MIN_SCORE:
                ranked.append(SearchResult(doc, score.total, "name" if score.name >= score.content else "code", ""))
        ranked.sort(key=lambda r: (-r.score, len(r.document.path), r.document.path.casefold()))

    if limit is not None:
        ranked = ranked[:limit]
    return [replace(result, snippet=make_snippet(result.document.code, tokens)) for result in ranked]


def search_codes(query: str, documents: Iterable[tuple[str, str]]) -> list[tuple[str, int, str]]:
    """Keep the original tuple-based search interface for existing callers."""
    if not parse_search_query(query).text.strip():
        return []
    results = search_documents(query, (make_document(filename, code) for filename, code in documents))
    return [(result.snippet, result.display_score, result.document.path) for result in results]


def explain(query: str, documents: Sequence[Document], *, limit: int = 25) -> dict:
    """Debug view: why a file is (not) in the results.  Includes files below the cut-off."""
    parsed = parse_search_query(query)
    tokens = tokenize(parsed.text)
    pool = _matching_pool(documents, parsed.language, parsed.directory)
    query_text = " ".join(tokens)

    rows = []
    for doc in pool if tokens else []:
        score = score_document(query_text, tokens, doc)
        rows.append(
            {
                "path": doc.path,
                "name_tokens": list(doc.name_tokens),
                "name_score": round(score.name, 1),
                "content_score": round(score.content, 1),
                "total": round(score.total, 1),
                "shown": score.total >= MIN_SCORE,
            },
        )
    rows.sort(key=lambda row: -row["total"])

    languages: dict[str, int] = {}
    collections: dict[str, int] = {}
    for doc in documents:
        languages[doc.language] = languages.get(doc.language, 0) + 1
        collections[doc.collection] = collections.get(doc.collection, 0) + 1

    return {
        "query": query,
        "parsed": {
            "text": parsed.text,
            "language": parsed.language,
            "directory": parsed.directory,
            "ignored": list(parsed.ignored),
        },
        "tokens": list(tokens),
        "min_score": MIN_SCORE,
        "documents_in_index": len(documents),
        "documents_after_filters": len(pool),
        "languages_in_index": languages,
        "collections_in_index": collections,
        "top": rows[:limit],
    }


def highlight_html(text: str, terms: Iterable[str]) -> Markup:
    """Escape `text` and wrap every occurrence of `terms` in <mark>."""
    unique = sorted({term for term in terms if len(term) >= 2}, key=len, reverse=True)
    if not unique:
        return Markup(escape(text))
    pattern = re.compile("|".join(re.escape(term) for term in unique), re.IGNORECASE)
    parts: list[Markup] = []
    last = 0
    for match in pattern.finditer(text):
        parts.append(escape(text[last : match.start()]))
        parts.append(Markup("<mark>") + escape(match.group()) + Markup("</mark>"))
        last = match.end()
    parts.append(escape(text[last:]))
    return Markup("").join(parts)
