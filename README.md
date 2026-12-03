# 🚪 IoT Tabanlı ESP8266 Şifreli Kapı Otomasyonu

ESP8266 (NodeMCU) mikrodenetleyicisi kullanarak geliştirilen; kendi Wi-Fi ağını (Access Point) yayan, web arayüzü üzerinden şifre doğrulaması yapabilen ve  şifre yönetimi sunan akıllı kapı sistemi projesidir.

---

## 🛠️ Teknik Özellikler ve Mimari

- **Access Point (AP) Modu:** Harici bir yönlendiriciye ihtiyaç duymadan kendi Wi-Fi ağını (`KAPI_SISTEMI`) oluşturur.
- **Dahili Web Sunucusu (`ESP8266WebServer`):** Port 80 üzerinden tarayıcı tabanlı kullanıcı arayüzü sunar.
- **Kalıcı Hafıza Yönetimi (`EEPROM`):** Şifre değişikliklerinin cihaz yeniden başlatıldığında kaybolmamasını sağlar.
- **Donanım Entegrasyonu:** I2C LCD ekran ile anlık durum/IP takibi ve Servo motor ile kilit mekanizması kontrolü.

---

## 💻 Kullanılan Donanım ve Kütüphaneler

- **Mikrodenetleyici:** ESP8266 (NodeMCU)
- **Aktüatör:** Servo Motor
- **Görüntüleme:** I2C 16x2 LCD Ekran
- **Yazılım Dili:** C++ (Arduino IDE)
- **Temel Kütüphaneler:** `ESP8266WiFi`, `ESP8266WebServer`, `hd44780`, `Servo`, `EEPROM`
