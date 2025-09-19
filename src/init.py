from fastapi import FastAPI
from fastapi.middleware.cors import CORSMiddleware
from starlette.middleware.wsgi import WSGIMiddleware
from src.api import router as api_router
from src.flask_app import flask_app

app = FastAPI(title="Estado da Planta (Flask + FastAPI na mesma porta)")

app.add_middleware(
    CORSMiddleware,
    allow_origins=["*"],  # restrinja se quiser
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

# API em /api/...
app.include_router(api_router)

# Site Flask (templates) em "/"
app.mount("/", WSGIMiddleware(flask_app))