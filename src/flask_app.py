from flask import Flask, render_template
from src.storage import read_state, get_recent_readings, read_moisture_level
from datetime import datetime

flask_app = Flask(__name__, template_folder="templates")

@flask_app.template_filter('format_time')
def format_time(timestamp_str):
    """Formata timestamp ISO para formato mais legível"""
    try:
        # Parse do timestamp ISO
        dt = datetime.fromisoformat(timestamp_str.replace('Z', '+00:00'))
        # Formato brasileiro: DD/MM HH:MM
        return dt.strftime('%d/%m %H:%M')
    except:
        # Se falhar, retorna apenas os primeiros caracteres
        return timestamp_str[:16] if timestamp_str else ''

@flask_app.route("/")
def index():
    state = read_state()  # "seco" | "bom" | "inundado" | None
    moisture_level = read_moisture_level()  # Nível de umidade ou None
    history = get_recent_readings(10)  # Últimas 10 leituras
    return render_template("index.html", state=state, moisture_level=moisture_level, history=history)