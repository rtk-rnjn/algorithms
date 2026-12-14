from __future__ import annotations

from flask import jsonify, request
from sqlalchemy import select

from server import app, db
from server.models import Code
from server.search import parse_search_query, search_codes


def auto_complete(query: str) -> list[tuple[str, int, str]]:
    parsed = parse_search_query(query)
    statement = select(Code.filename, Code.code)
    if parsed.language:
        statement = statement.where(Code.filename.endswith(f".{parsed.language}"))
    if parsed.directory:
        statement = statement.where(Code.filename.startswith(f"{parsed.directory}/"))

    documents = db.session.execute(statement).all()
    return search_codes(parsed.text, ((row.filename, row.code) for row in documents))


@app.route("/auto-complete", methods=["GET"])
def auto_complete_route():
    query = request.args.get("query", "")

    results: list[tuple[str, int, str]] = auto_complete(query)

    if not results:
        return [["No results found", -1, "Please contribute by adding more code snippets by opening a PR"]], 404

    return jsonify(results), 200
