from __future__ import annotations

import os
from pathlib import Path

from sqlalchemy import select

from server import db
from server.models import Code

FOLDERS = ("Algorithms", "DataStructures", "CP")
EXTENSIONS = (".py", ".java", ".cpp", ".c", ".js", ".go")


def iter_snippet_files(base: str | os.PathLike[str] = ".", folders: tuple[str, ...] = FOLDERS):
    root_path = Path(base)
    for folder in folders:
        for root, _, files in os.walk(root_path / folder):
            for name in sorted(files):
                if name.lower().endswith(EXTENSIONS):
                    yield Path(root, name)


def sync_snippets(base: str | os.PathLike[str] = ".") -> dict[str, int]:
    """Insert new files, refresh edited ones, drop duplicates and rows for deleted files.

    The old loader compared the bare file name against the stored *path*, which never
    matched, so every restart inserted every snippet again.
    """
    existing: dict[str, list[Code]] = {}
    for row in db.session.scalars(select(Code)).all():
        existing.setdefault(row.filename.replace("\\", "/"), []).append(row)

    added = updated = removed = 0
    seen: set[str] = set()

    for file in iter_snippet_files(base):
        path = file.relative_to(base).as_posix()
        try:
            code = file.read_text(encoding="utf-8")
        except UnicodeDecodeError, OSError:
            continue
        seen.add(path)

        rows = existing.get(path)
        if not rows:
            db.session.add(Code(filename=path, code=code))
            added += 1
            continue

        keep, *duplicates = rows
        if keep.filename != path:
            keep.filename = path
        if keep.code != code:
            keep.code = code
            updated += 1
        for duplicate in duplicates:
            db.session.delete(duplicate)
            removed += 1

    if seen:  # never prune when the folders were not found (wrong working directory)
        for path, rows in existing.items():
            if path not in seen:
                for row in rows:
                    db.session.delete(row)
                    removed += 1

    db.session.commit()
    return {"added": added, "updated": updated, "removed": removed}
