# Documentacao de Hardware

## Identificacao da placa
- Modelo: Heltec WiFi LoRa 32 V3 (confirmado pelo usuario)
- SoC: ESP32-S3
- Radio LoRa: SX1262
- Tela: OLED onboard
- Conectividade: Wi-Fi e Bluetooth embarcados
- Alimentacao/USB: cabo USB-C

## Interface USB-Serial
- Conversor: Silicon Labs CP2102
- Driver no Linux: `cp210x`
- Porta detectada: `/dev/ttyUSB0`
- Caminho estavel sugerido: `/dev/serial/by-id/usb-Silicon_Labs_CP2102_USB_to_UART_Bridge_Controller_0001-if00-port0`

## Status de identificacao por software
- Leitura do chip via `esptool` concluida em 2026-02-04.

## Resultado do `esptool`
- Versao: `esptool v5.1.0`
- Chip: ESP32-S3 (QFN56), revisao v0.2
- Frequencia do cristal: 40MHz
- MAC: 48:ca:43:3b:28:b0
- Flash embutida: 8MB (GD)
- Flash manufacturer: c8
- Flash device: 4017
- Flash mode (eFuse): quad (4 linhas de dados)
- Flash voltage (eFuse): 3.3V

## Software embarcado (projeto atual)
- Framework: Arduino via PlatformIO
- Board (PlatformIO): `heltec_wifi_lora_32_V3`
- Funcionalidade: conecta no Wi-Fi e busca o preco spot do BTC (USD) via API HTTPs, exibindo no Serial e no OLED

### API de preco
- Endpoint: `https://api.coinbase.com/v2/prices/BTC-USD/spot`
- Campo usado: `data.amount`

### Pinagem OLED (Heltec WiFi LoRa 32 V3)
- SDA: GPIO17
- SCL: GPIO18
- RST: GPIO21
- Vext Ctrl: GPIO36

### Como compilar e gravar
1. Copie `include/secrets.h.example` para `include/secrets.h` e preencha SSID/senha.
2. Build: `pio run`
3. Upload: `pio run -t upload`
4. Monitor serial: `pio device monitor -b 115200`

### Troubleshooting Wi-Fi/TLS
- Se aparecer `start_ssl_client: -1` ou `-76`, verifique:
  - SSID/senha corretos.
  - A rede tem internet (sem portal cativo).
  - O ESP32 conseguiu obter IP, gateway e DNS (log no serial).
- O firmware agora sincroniza hora via NTP antes de HTTPS, o que ajuda em conexoes TLS mais estritas.
