# Tugas 10 IoT — Dashboard Node-RED untuk Kontrol Relay dan Monitoring Suhu

**Nama:** Akhmad Rijally  
**NIM:** 2410010075  
**Kelas:** TI 5D REG BJM  

## Deskripsi Proyek
Proyek mini ini menghubungkan mikrokontroler ESP32 dengan dashboard Node-RED melalui protokol MQTT untuk memantau suhu ruangan (DHT22) secara real-time serta mengendalikan aktuator Relay dan kecerahan LED berbasis PWM.

## Topik MQTT
- **Sensor Suhu (Publish setiap 3 detik):** `iot/2410010075/sensor/suhu`
- **Kontrol Relay (`ON` / `OFF`):** `iot/2410010075/aktuator/relay`
- **Kontrol PWM LED (`0` - `255`):** `iot/2410010075/aktuator/pwm`

## Konfigurasi Pin ESP32
| Komponen | Pin ESP32 | Keterangan |
| :--- | :--- | :--- |
| Sensor DHT22 | GPIO 4 | Membaca suhu setiap 3 detik |
| Modul Relay | GPIO 26 | Kontrol digital `ON` / `OFF` |
| LED PWM | GPIO 2 | Kontrol intensitas cahaya (0–255) |

## Daftar File
- `esp32_iot_node.ino` — Kode program ESP32 (Arduino IDE / PlatformIO)
- `flows_iot_2410010075.json` — Ekspor flow Node-RED Dashboard
