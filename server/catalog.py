from __future__ import annotations

import threading
from collections import Counter
from collections.abc import Sequence
from dataclasses import dataclass, field

from sqlalchemy import func, select

from server import db
from server.models import Code
from server.search import LANGUAGE_NAMES, Document, make_document

_lock = threading.Lock()
_state: dict = {"signature": None, "documents": (), "by_path": {}}


def _load() -> None:
    by_path: dict[str, Document] = {}
    for row in db.session.execute(select(Code.filename, Code.code)).all():
        document = make_document(row.filename, row.code)
        by_path.setdefault(document.path, document)  # duplicate rows collapse to one
    ordered = sorted(by_path.values(), key=lambda d: d.path.casefold())
    _state["documents"] = tuple(ordered)
    _state["by_path"] = {d.path: d for d in ordered}


def get_documents() -> tuple[Document, ...]:
    count, last_id = db.session.execute(select(func.count(Code.id), func.max(Code.id))).one()
    with _lock:
        if _state["signature"] != (count, last_id):
            _load()
            _state["signature"] = (count, last_id)
        return _state["documents"]


def find_document(path: str) -> Document | None:
    get_documents()
    return _state["by_path"].get(path.replace("\\", "/").lstrip("/"))


def invalidate() -> None:
    with _lock:
        _state["signature"] = None


@dataclass
class Listing:
    prefix: str
    directories: list[tuple[str, int]] = field(default_factory=list)
    files: list[Document] = field(default_factory=list)


def list_directory(documents: Sequence[Document], prefix: str = "", language: str | None = None) -> Listing | None:
    """Immediate children of `prefix`.  None when nothing exists under it."""
    prefix = prefix.strip("/")
    head = f"{prefix}/" if prefix else ""
    directories: Counter[str] = Counter()
    files: list[Document] = []
    exists = False

    for doc in documents:
        if not doc.path.startswith(head):
            continue
        exists = True
        if language and doc.language != language:
            continue
        rest = doc.path[len(head) :]
        if "/" in rest:
            directories[rest.split("/", 1)[0]] += 1
        else:
            files.append(doc)

    if not exists:
        return None
    return Listing(prefix, sorted(directories.items(), key=lambda item: item[0].casefold()), files)


def site_stats(documents: Sequence[Document]) -> dict:
    languages = Counter(doc.language for doc in documents)
    collections = Counter(doc.collection or "(root)" for doc in documents)
    return {
        "total_files": len(documents),
        "total_lines": sum(doc.lines for doc in documents),
        "total_bytes": sum(doc.size for doc in documents),
        "languages": [{"key": key, "name": LANGUAGE_NAMES.get(key, key), "count": count} for key, count in languages.most_common()],
        "collections": [{"name": name, "count": count} for name, count in collections.most_common()],
    }
