from __future__ import annotations

import random
import re
import urllib.parse
import xml.etree.ElementTree as ET
from io import BytesIO
from pathlib import PurePosixPath

import pygments
import pygments.lexers
from flask import abort, redirect, render_template, request, send_file, url_for
from pygments.formatters import HtmlFormatter

from server import app
from server.catalog import find_document, find_language_versions, get_documents, list_directory, site_stats
from server.forms import SearchForm
from server.search import LANGUAGE_NAMES, resolve_collection, resolve_language
from server.utils import Tio, parse_output

tio = Tio("", "")


def get_pythontutor_url(code: str, language: str) -> str:
    url = f"http://pythontutor.com/iframe-embed.html#code={urllib.parse.quote(code)}"
    params = {
        "cumulative": "false",
        "py": "3" if language.endswith("py") else language,
        "curInstr": "0",
        "verticalStack": "false",
    }
    return f"{url}&{urllib.parse.urlencode(params)}"


def natural_sort_key(value: str) -> tuple[tuple[int, int | str], ...]:
    return tuple((1, int(part)) if part.isdigit() else (0, part) for part in re.split(r"(\d+)", value.casefold()))


@app.route("/", methods=["GET", "POST"])
def index():
    search_form: SearchForm = SearchForm()
    return render_template("index.html", search_form=search_form)


@app.route("/view/<path:subpath>")
def view(subpath: str):
    document = find_document(subpath)
    if document is None:
        abort(404)

    crumbs = []
    current = ""
    for name in document.directory.split("/") if document.directory else ():
        current = f"{current}/{name}".lstrip("/")
        crumbs.append((name, current))

    siblings = sorted(
        (item for item in get_documents() if item.directory == document.directory),
        key=lambda item: natural_sort_key(PurePosixPath(item.path).name),
    )
    sibling_index = next(index for index, item in enumerate(siblings) if item.path == document.path)

    code, css = code_to_html(document.code, document.path)
    site_url = app.config["SITE_URL"].rstrip("/")
    return render_template(
        "view.html",
        path=document.path,
        code=code,
        css=css,
        crumbs=crumbs,
        previous=siblings[sibling_index - 1] if sibling_index > 0 else None,
        next=siblings[sibling_index + 1] if sibling_index + 1 < len(siblings) else None,
        language_versions=find_language_versions(document),
        code_querystring=urllib.parse.quote(document.code),
        pythontutor_url=get_pythontutor_url(document.code, document.language),
        parent=document.directory or None,
        language=LANGUAGE_NAMES.get(document.language, document.language),
        lines=document.lines,
        page_title=f"{PurePosixPath(document.path).name} - {document.directory} | Algorithms",
        meta_description=f"View, run, and compare {document.path} ({LANGUAGE_NAMES.get(document.language, document.language)}) on Algorithms.",
        canonical_url=f"{site_url}{url_for('view', subpath=document.path)}",
    )


@app.route("/browse")
@app.route("/browse/<path:subpath>")
def browse(subpath: str = ""):
    documents = get_documents()
    language = resolve_language(request.args.get("lang"))
    listing = list_directory(documents, subpath, language)
    if listing is None:
        abort(404)

    crumbs = []
    current = ""
    for name in listing.prefix.split("/") if listing.prefix else ():
        current = f"{current}/{name}".lstrip("/")
        crumbs.append((name, current))

    languages = {key: LANGUAGE_NAMES.get(key, key) for key in sorted({document.language for document in documents})}
    return render_template(
        "browse.html",
        listing=listing,
        crumbs=crumbs,
        language=language,
        languages=languages,
    )


@app.route("/random")
def random_snippet():
    language = resolve_language(request.args.get("lang"))
    collection = resolve_collection(request.args.get("in"))
    pool = [
        document
        for document in get_documents()
        if (language is None or document.language == language) and (collection is None or document.collection == collection)
    ]
    if not pool:
        abort(404)
    return redirect(url_for("view", subpath=random.choice(pool).path))


@app.route("/raw/<path:subpath>")
def raw(subpath: str):
    document = find_document(subpath)
    if document is None:
        abort(404)
    return app.response_class(document.code, mimetype="text/plain")


@app.route("/download/<path:subpath>")
def download(subpath: str):
    document = find_document(subpath)
    if document is None:
        abort(404)
    return send_file(
        BytesIO(document.code.encode("utf-8")),
        as_attachment=True,
        download_name=PurePosixPath(document.path).name,
        mimetype="text/plain",
    )


@app.route("/stats")
def stats_page():
    return render_template("stats.html", stats=site_stats(get_documents()))


@app.route("/sitemap.xml")
def sitemap():
    namespace = "http://www.sitemaps.org/schemas/sitemap/0.9"
    root = ET.Element("urlset", xmlns=namespace)
    site_url = app.config["SITE_URL"].rstrip("/")
    paths = [url_for("index"), *(url_for("view", subpath=document.path) for document in get_documents())]
    for path in paths:
        entry = ET.SubElement(root, f"{{{namespace}}}url")
        ET.SubElement(entry, f"{{{namespace}}}loc").text = f"{site_url}{path}"
    content = ET.tostring(root, encoding="utf-8", xml_declaration=True)
    return app.response_class(content, mimetype="application/xml")


@app.route("/robots.txt")
def robots():
    site_url = app.config["SITE_URL"].rstrip("/")
    return app.response_class(f"User-agent: *\nAllow: /\nSitemap: {site_url}/sitemap.xml\n", mimetype="text/plain")


def lexer_for(filename: str):
    lang_tp_lex = {
        "py": pygments.lexers.Python3Lexer,
        "java": pygments.lexers.JavaLexer,
        "c": pygments.lexers.CLexer,
        "cpp": pygments.lexers.CppLexer,
        "js": pygments.lexers.JavascriptLexer,
        "go": pygments.lexers.GoLexer,
    }
    return lang_tp_lex.get(filename.rsplit(".", 1)[-1].casefold(), pygments.lexers.TextLexer)()


def code_to_html(code: str, filename: str) -> tuple[str, str]:
    formatter_options = {
        "linenos": "table",
        "lineanchors": "L",
        "anchorlinenos": True,
        "linespans": "code-line",
    }
    formatter = HtmlFormatter(style="github-dark", **formatter_options)
    html = pygments.highlight(code, lexer_for(filename), formatter)
    html = html.replace("#L-", "#L").replace('id="L-', 'id="L').replace('name="L-', 'name="L')

    dark_css = formatter.get_style_defs('html[data-bs-theme="dark"] .highlight')
    light_css = HtmlFormatter(style="friendly", **formatter_options).get_style_defs(
        'html[data-bs-theme="light"] .highlight',
    )
    return html, f"{dark_css}\n{light_css}"


@app.route("/tio/", methods=["POST"])
async def tio_route():
    payload = request.get_json()
    path = payload.get("path") if isinstance(payload, dict) else None
    if not isinstance(path, str) or not path:
        abort(400, description="A snippet path is required")
    document = find_document(path)
    if document is None:
        abort(404)

    lang = document.language
    code = document.code

    tio.init(lang, code)
    st: str = await tio.send()
    return {"language": lang, "code": code, **parse_output(st)}
