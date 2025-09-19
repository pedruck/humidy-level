#!/usr/bin/env python3
"""
Script de teste para validar a aplicação
"""
import json
import requests
from datetime import datetime

def test_api():
    """Testa os endpoints da API"""
    base_url = "http://localhost:8000"
    
    # Teste 1: Health check
    print("🔍 Testando health check...")
    try:
        response = requests.get(f"{base_url}/api/health")
        print(f"✅ Health check: {response.status_code} - {response.json()}")
    except Exception as e:
        print(f"❌ Erro no health check: {e}")
    
    # Teste 2: POST de um estado
    print("\n🔍 Testando POST de estado...")
    test_states = ["seco", "bom", "inundado"]
    
    for state in test_states:
        try:
            response = requests.post(
                f"{base_url}/api/sensor",
                json={"state": state}
            )
            print(f"✅ POST {state}: {response.status_code} - {response.json()}")
        except Exception as e:
            print(f"❌ Erro no POST {state}: {e}")
    
    # Teste 3: GET do último estado
    print("\n🔍 Testando GET do último estado...")
    try:
        response = requests.get(f"{base_url}/api/sensor/latest")
        print(f"✅ GET latest: {response.status_code} - {response.json()}")
    except Exception as e:
        print(f"❌ Erro no GET latest: {e}")
    
    # Teste 4: Acesso à página web
    print("\n🔍 Testando página web...")
    try:
        response = requests.get(f"{base_url}/")
        print(f"✅ Página web: {response.status_code}")
        if "Estado da Planta" in response.text:
            print("✅ Conteúdo da página correto")
        else:
            print("❌ Conteúdo da página incorreto")
    except Exception as e:
        print(f"❌ Erro na página web: {e}")

if __name__ == "__main__":
    print("🚀 Iniciando testes da aplicação...")
    print("📝 Certifique-se de que a aplicação está rodando em localhost:8000")
    print("💡 Execute: python run.py\n")
    
    input("Pressione ENTER quando a aplicação estiver rodando...")
    test_api()
