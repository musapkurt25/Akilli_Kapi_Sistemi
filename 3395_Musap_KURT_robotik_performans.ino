#include <ESP8266WiFi.h>                  // WiFi kütüphanesi
#include <ESP8266WebServer.h>             // Web server
#include <Wire.h>                         // I2C haberleşme
#include <hd44780.h>                      // LCD sürücü
#include <hd44780ioClass/hd44780_I2Cexp.h> // I2C LCD
#include <Servo.h>                       // Servo kontrol

hd44780_I2Cexp lcd;                      // LCD nesnesi
Servo servo;                             // Servo nesnesi

ESP8266WebServer server(80);             // Web server port 80

const char* ssid = "KAPI_SISTEMI";      // WiFi adı
String correctPassword = "1234";        // Doğru şifre

// ---------------- ANA SAYFA ----------------
void handleRoot() {

  server.send(200, "text/html",
    "<h2>Kapı Sistemi</h2>"
    "<form action='/check'>"
    "Sifre: <input name='pass'>"
    "<input type='submit'>"
    "</form>"
  );
}

// ---------------- ŞİFRE KONTROL ----------------
void handleCheck() {
  if (!server.hasArg("pass")) return;   // şifre yoksa çık

  String pass = server.arg("pass");     // gelen şifre

  lcd.setCursor(0,1);                   // 2. satır
  lcd.print("                ");        // temizle
  lcd.setCursor(0,1);                   // başa dön

  if (pass == correctPassword) {        // doğru şifre

    lcd.print("Dogru Sifre");           // LCD yaz

    servo.write(170);                    // kapı aç
    delay(5000);                        // 5 sn bekle
    servo.write(0);                     // kapı kapat

  } else {                              // yanlış şifre

    lcd.print("Hatali Sifre");         // LCD yaz
    delay(2000);                       // bekle
  }

  // tekrar bekleme ekranı
  lcd.setCursor(0,1);                  // 2. satır
  lcd.print("                ");       // temizle
  lcd.setCursor(0,1);                  // başa dön
  lcd.print("Sifre Bekleniyor");       // bekleme yazısı

  server.send(200, "text/html", "OK <a href='/'>Geri</a>");
}

// ---------------- SETUP ----------------
void setup() {
  
  Serial.begin(115200);               // seri başlat

  lcd.begin(16,2);                   // LCD başlat
  lcd.clear();                       // temizle

  lcd.print("Basliyor...");         // başlangıç yazısı

  servo.attach(D5);                 // servo pini
  servo.write(0);                  // başlangıç

  WiFi.softAP(ssid);              // WiFi aç

  lcd.clear();                    // temizle
  lcd.setCursor(0,0);           // üst satır
  lcd.print("IP:");            // IP yaz
  lcd.print(WiFi.softAPIP()); // IP göster

  lcd.setCursor(0,1);        // alt satır
  lcd.print("Sifre Bekleniyor");

  server.on("/", handleRoot);     // ana sayfa
  server.on("/check", handleCheck); // kontrol
  server.begin();                // server başlat
}

// ---------------- LOOP ----------------
void loop() {
  server.handleClient();   // sürekli web kontrol
}