from __future__ import annotations

import math
import random
from pathlib import PurePosixPath

from flask import abort, jsonify, request, url_for

from server import app, db
from server.catalog import find_document, get_documents, list_directory, site_stats
from server.search import LANGUAGE_NAMES, RESULT_LIMIT, Document, explain, parse_search_query, resolve_collection, resolve_language, search_documents

DEFAULT_PER_PAGE = 20
MAX_PER_PAGE = 100


def _int_arg(name: str, default: int, *, maximum: int | None = None) -> int:
    value = max(request.args.get(name, default, type=int), 1)
    return min(value, maximum) if maximum else value


def _filters() -> tuple[str | None, str | None]:
    return resolve_language(request.args.get("lang")), resolve_collection(request.args.get("in"))


def _summary(doc: Document, *, include_code: bool = False) -> dict:
    data = {
        "path": doc.path,
        "name": PurePosixPath(doc.path).stem,
        "language": doc.language,
        "language_name": LANGUAGE_NAMES.get(doc.language, doc.language),
        "collection": doc.collection,
        "lines": doc.lines,
        "size": doc.size,
        "url": url_for("view", subpath=doc.path),
        "raw_url": url_for("raw", subpath=doc.path),
        "download_url": url_for("download", subpath=doc.path),
    }
    if include_code:
        data["code"] = doc.code
    return data


def _page(items: list, page: int, per_page: int) -> tuple[list, dict]:
    pages = max(1, math.ceil(len(items) / per_page))
    page = min(page, pages)
    start = (page - 1) * per_page
    meta = {"total": len(items), "page": page, "per_page": per_page, "pages": pages}
    return items[start : start + per_page], meta


@app.route("/auto-complete", methods=["GET"])
def auto_complete_route():
    """Feeds the search box: [[snippet, score, path], ...] (kept for the existing frontend).
    "No results" is a normal answer, so it is a 200 instead of a 404."""
    query = request.args.get("query", "").strip()
    results = search_documents(query, get_documents(), limit=RESULT_LIMIT) if query else []
    if not results:
        return jsonify(
            [["No results found", -1, "Please contribute by adding more code snippets by opening a PR"]],
        )
    return jsonify([[r.snippet, r.display_score, r.document.path] for r in results])


@app.route("/api/search")
def api_search():
    """?q=two sum lang:cpp   (also: lang=, in=, page=, per_page=)"""
    query = (request.args.get("q") or request.args.get("query") or "").strip()
    language, collection = _filters()
    parsed = parse_search_query(query)

    results = search_documents(query, get_documents(), language=language, collection=collection, limit=None)
    page_items, meta = _page(results, _int_arg("page", 1), _int_arg("per_page", DEFAULT_PER_PAGE, maximum=MAX_PER_PAGE))
    return jsonify(
        query=query,
        parsed={
            "text": parsed.text,
            "language": parsed.language or language,
            "collection": parsed.directory or collection,
            "ignored": list(parsed.ignored),
        },
        **meta,
        results=[{**_summary(r.document), "score": r.display_score, "matched_in": r.matched_in, "snippet": r.snippet} for r in page_items],
    )


@app.route("/api/files")
def api_files():
    """?lang=cpp&in=cp&prefix=CP/Arrays&page=1&per_page=20  -> metadata only, no source."""
    language, collection = _filters()
    prefix = request.args.get("prefix", "").strip("/")
    files = [
        doc
        for doc in get_documents()
        if (language is None or doc.language == language)
        and (collection is None or doc.collection == collection)
        and (not prefix or doc.path.startswith(f"{prefix}/"))
    ]
    page_items, meta = _page(files, _int_arg("page", 1), _int_arg("per_page", DEFAULT_PER_PAGE, maximum=MAX_PER_PAGE))
    return jsonify(**meta, files=[_summary(doc) for doc in page_items])


@app.route("/api/files/<path:subpath>")
def api_file(subpath: str):
    document = find_document(subpath)
    if document is None:
        abort(404)
    return jsonify(_summary(document, include_code=True))


@app.route("/api/tree")
@app.route("/api/tree/<path:subpath>")
def api_tree(subpath: str = ""):
    listing = list_directory(get_documents(), subpath, resolve_language(request.args.get("lang")))
    if listing is None:
        abort(404)
    return jsonify(
        path=listing.prefix,
        directories=[{"name": name, "files": count} for name, count in listing.directories],
        files=[_summary(doc) for doc in listing.files],
    )


@app.route("/api/random")
def api_random():
    language, collection = _filters()
    pool = [doc for doc in get_documents() if (language is None or doc.language == language) and (collection is None or doc.collection == collection)]
    if not pool:
        abort(404)
    return jsonify(_summary(random.choice(pool), include_code=request.args.get("code") == "1"))


@app.route("/api/stats")
def api_stats():
    return jsonify(site_stats(get_documents()))


@app.route("/api/debug/search")
def api_debug_search():
    """Why is (or isn't) a file in the results?  Only available with debug/testing on."""
    if not (app.debug or app.testing):
        abort(404)
    query = (request.args.get("q") or request.args.get("query") or "").strip()
    return jsonify(explain(query, get_documents()))


@app.route("/healthz")
def healthz():
    try:
        count = len(get_documents())
        db.session.execute(db.text("SELECT 1"))
    except Exception:  # noqa: BLE001 - a health check must never raise
        return jsonify(status="error"), 503
    return jsonify(status="ok", snippets=count)
