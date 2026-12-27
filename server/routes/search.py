from __future__ import annotations

import math

from flask import render_template, request

from server import app
from server.catalog import get_documents
from server.search import LANGUAGE_NAMES, highlight_html, parse_search_query, search_documents, tokenize

RESULTS_PER_PAGE = 20
DIRECTORY_FILTERS = {"Algorithms": "algo", "DataStructures": "ds", "CP": "cp"}


def _filtered_query(text: str, *, language: str | None = None, directory: str | None = None) -> str:
    parts = [text]
    if language:
        parts.append(f"lang:{language}")
    if directory:
        parts.append(f"in:{DIRECTORY_FILTERS[directory]}")
    return " ".join(part for part in parts if part).strip()


@app.template_filter("language_name")
def language_name(language: str) -> str:
    return LANGUAGE_NAMES.get(language, language)


app.add_template_filter(highlight_html, "highlight")


@app.route("/search")
def search_page():
    query = request.args.get("search", "").strip()
    parsed = parse_search_query(query)
    all_results = search_documents(query, get_documents(), limit=None)
    total = len(all_results)
    pages = max(1, math.ceil(total / RESULTS_PER_PAGE))
    page = min(max(request.args.get("page", 1, type=int), 1), pages)
    start = (page - 1) * RESULTS_PER_PAGE
    filter_links = {
        result.document.path: {
            "language": _filtered_query(parsed.text, language=result.document.language, directory=parsed.directory),
            "directory": _filtered_query(parsed.text, language=parsed.language, directory=result.document.collection),
        }
        for result in all_results
    }

    return render_template(
        "search.html",
        query=query,
        parsed=parsed,
        results=all_results[start : start + RESULTS_PER_PAGE],
        total=total,
        page=page,
        pages=pages,
        terms=tokenize(parsed.text),
        filter_links=filter_links,
        without_language=_filtered_query(parsed.text, directory=parsed.directory),
        without_directory=_filtered_query(parsed.text, language=parsed.language),
    )
