from __future__ import annotations
from pathlib import Path
from typing import Dict, Any
import json, threading, tempfile, os

DATA_PATH = Path(__file__).parent / "data.json"
_LOCK = threading.Lock()

def _ensure_file():
    if not DATA_PATH.exists():
        with _LOCK:
            if not DATA_PATH.exists():
                DATA_PATH.write_text(json.dumps({"readings": []}, ensure_ascii=False, indent=2), encoding="utf-8")

def read_db() -> Dict[str, Any]:
    _ensure_file()
    try:
        with DATA_PATH.open("r", encoding="utf-8") as f:
            return json.load(f)
    except json.JSONDecodeError:
        return {"readings": []}

def _atomic_write(data: Dict[str, Any]):
    dirpath = DATA_PATH.parent
    with tempfile.NamedTemporaryFile("w", dir=dirpath, delete=False, encoding="utf-8") as tf:
        json.dump(data, tf, ensure_ascii=False, indent=2)
        temp_name = tf.name
    os.replace(temp_name, DATA_PATH)

def append_reading(item: Dict[str, Any]):
    with _LOCK:
        db = read_db()
        db.setdefault("readings", []).append(item)
        _atomic_write(db)

def read_state() -> str | None:
    """Retorna o último estado registrado ou None se não houver dados"""
    db = read_db()
    readings = db.get("readings", [])
    if not readings:
        return None
    return readings[-1].get("state")

def read_moisture_level() -> float | None:
    """Retorna o último nível de umidade registrado ou None se não houver dados"""
    db = read_db()
    readings = db.get("readings", [])
    if not readings:
        return None
    return readings[-1].get("moisture-level")

def get_recent_readings(limit: int = 10) -> list[Dict[str, Any]]:
    """Retorna as últimas N leituras, ordenadas da mais recente para a mais antiga"""
    db = read_db()
    readings = db.get("readings", [])
    # Retorna as últimas 'limit' leituras em ordem reversa (mais recente primeiro)
    return readings[-limit:][::-1] if readings else []