from __future__ import annotations

import math

from flask import render_template, request

from server import app
from server.catalog import get_documents
from server.search import LANGUAGE_NAMES, highlight_html, parse_search_query, search_documents, tokenize

RESULTS_PER_PAGE = 20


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

    return render_template(
        "search.html",
        query=query,
        parsed=parsed,
        results=all_results[start : start + RESULTS_PER_PAGE],
        total=total,
        page=page,
        pages=pages,
        terms=tokenize(parsed.text),
    )
