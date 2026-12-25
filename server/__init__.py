from __future__ import annotations

from flask import Flask
from flask_security.core import Security
from flask_security.datastore import SQLAlchemyUserDatastore
from flask_security.models import fsqla_v3 as fsqla
from flask_sqlalchemy import SQLAlchemy

app = Flask(__name__)
app.config.from_pyfile("config.py")

db = SQLAlchemy(app)
fsqla.FsModels.set_db_info(db)

from server.models import *

user_datastore = SQLAlchemyUserDatastore(db, User, Role)

security = Security(app, user_datastore)

from server.loader import sync_snippets

with app.app_context():
    db.create_all()
    sync_snippets()

# Keep whatever import you already use for the git-graph module next to these.
from server import api as api
from server import routes as routes
