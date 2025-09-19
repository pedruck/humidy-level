from flask import Flask, render_template
from src.storage import read_state

flask_app = Flask(__name__, template_folder="templates")

@flask_app.route("/")
def index():
    state = read_state()  # "seco" | "bom" | "inundado" | None
    return render_template("index.html", state=state)