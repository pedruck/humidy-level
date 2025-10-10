# Sistema de Monitoramento de Planta 🌱

Sistema que oferece uma API REST para ESP32 postar estados da planta (seco, bom, inundado) e uma interface web para visualização.

## 🏗️ Arquitetura

- **FastAPI**: API REST para receber dados do ESP32
- **Flask**: Interface web com templates
- **JSON**: Armazenamento simples em arquivo

## 📦 Instalação

1. Clone o repositório
2. Instale as dependências:
```bash
pip install -r requirements.txt
```

## 🚀 Execução

```bash
python run.py
```

A aplicação estará disponível em: http://localhost:8000

## 📡 API Endpoints

### Health Check
```
GET /api/health
```
Resposta:
```json
{
  "status": "ok",
  "timestamp": "2024-01-01T12:00:00.000000+00:00"
}
```

### Enviar Estado (ESP32)
```
POST /api/sensor
Content-Type: application/json

{
  "state": "seco",           // "seco" | "bom" | "inundado"
  "moisture_level": 15.5     // Nível de umidade (0.0 - 100.0)
}
```

Resposta:
```json
{
  "ok": true,
  "saved": {
    "state": "seco",
    "moisture-level": 15.5,
    "timestamp": "2024-01-01T12:00:00.000000+00:00"
  }
}
```

### Obter Último Estado
```
GET /api/sensor/latest
```

Resposta:
```json
{
  "state": "seco",
  "timestamp": "2024-01-01T12:00:00.000000+00:00"
}
```

## 🌐 Interface Web

Acesse `http://localhost:8000` para ver a interface web que mostra:
- Estado atual da planta com cores visuais
- Botão para atualizar
- Link para ver dados em JSON

## 🧪 Comandos curl para Teste

### Testar Estado Seco
```bash
curl -X POST http://localhost:8000/api/sensor \
  -H "Content-Type: application/json" \
  -d '{"state":"seco", "moisture_level": 15.5}'
```

### Testar Estado Bom
```bash
curl -X POST http://localhost:8000/api/sensor \
  -H "Content-Type: application/json" \
  -d '{"state":"bom", "moisture_level": 65.0}'
```

### Testar Estado Inundado
```bash
curl -X POST http://localhost:8000/api/sensor \
  -H "Content-Type: application/json" \
  -d '{"state":"inundado", "moisture_level": 95.2}'
```

### Verificar Último Estado
```bash
curl http://localhost:8000/api/sensor/latest
```

## 📁 Estrutura do Projeto

```
├── src/
│   ├── api.py           # Endpoints FastAPI
│   ├── flask_app.py     # Aplicação Flask
│   ├── init.py          # Configuração principal
│   ├── storage.py       # Funções de armazenamento
│   ├── main.py          # Módulo principal
│   ├── data.json        # Dados persistidos
│   └── templates/
│       └── index.html   # Template da interface web
├── requirements.txt     # Dependências
├── run.py              # Script de execução
├── test_app.py         # Script de teste
└── README.md           # Este arquivo
```

## 🎨 Estados Visuais

- 🔴 **Seco**: Vermelho - Precisa regar
- 🟢 **Bom**: Verde - Estado ideal
- 🔵 **Inundado**: Azul - Excesso de água
