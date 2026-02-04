# Bitcoin_Arduino

Projeto para desenvolvimento em placa Heltec com ESP32 e LoRa.

## Setup rapido
1. Crie/ative o ambiente virtual:
   - `python3 -m venv .venv`
   - `source .venv/bin/activate`
2. Instale as dependencias:
   - `pip install -r requirements.txt`
3. Configure o Wi-Fi:
   - copie `include/secrets.h.example` para `include/secrets.h`

## Estrutura
- `documentacao/`: notas tecnicas sobre o hardware e o ambiente
- `src/`: codigo do projeto
- `tests/`: testes automatizados
- `scripts/`: utilitarios de suporte (ex.: flash, monitoramento)
 - `include/`: configuracoes e cabecalhos do projeto

## Hardware
Veja `documentacao/README.md`.

## Build/Upload
- Build: `pio run`
- Upload: `pio run -t upload`
- Monitor serial: `pio device monitor -b 115200`
