from __future__ import annotations
from fastapi import APIRouter, Body, HTTPException
from typing import Dict, Any, Optional, List
from datetime import datetime, timezone
from src.storage import read_db, append_reading

router = APIRouter(prefix="/api")

def utc_now() -> str:
    return datetime.now(timezone.utc).isoformat()

@router.get("/health")
def health_check():
    return {"status": "ok", "timestamp": utc_now()}

@router.get("/sensor/latest")
def get_latest_reading():
    db = read_db()
    arr: List[Dict[str, Any]] = db.get("readings", [])
    if not arr:
        return {"state": None, "timestamp": None}

    return arr[-1]

@router.post("/sensor")
def post_reading(
    state: str = Body(..., embed=True),
    moisture_level: float = Body(..., embed=True)
):
    if not isinstance(state, str):
        raise HTTPException(status_code=400, detail="Invalid state value")

    item = {"state": state, "timestamp": utc_now(), "moisture-level": moisture_level}
    append_reading(item)
    
    return {"ok": True, "saved": item}