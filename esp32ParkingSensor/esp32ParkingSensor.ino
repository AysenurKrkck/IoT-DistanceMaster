// Buraya Blynk konsolundan aldığınız özel bilgileri ekleyin.
// Fill in your specific details from the Blynk console here.
#define BLYNK_TEMPLATE_ID ""
#define BLYNK_TEMPLATE_NAME ""
#define BLYNK_AUTH_TOKEN ""

// 2. LIBRARIES / KÜTÜPHANELER
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// 3. WIFI & AUTH CREDENTIALS / WİFİ VE YETKİLENDİRME BİLGİLERİ
char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "";      // WiFi Name / Modem Adı
char pass[] = "";      // WiFi Password / Modem Şifresi

// PIN DEFINITIONS / PİN TANIMLAMALARI
const int trigPin = 5;      // HC-SR04 Trig
const int echoPin = 18;     // HC-SR04 Echo
const int buzzerPin = 19;   // Passive/Active Buzzer
const int ledYesil = 21;    // Green LED (Safe distance / Güvenli mesafe)
const int ledSari = 22;     // Yellow LED (Caution / Dikkat)
const int ledKirmizi = 23;  // Red LED (Danger / Tehlike)

BlynkTimer timer; // Timer to send data periodically / Veriyi periyodik göndermek için zamanlayıcı

// MEASUREMENT AND CONTROL FUNCTION / MESAFE ÖLÇÜM VE KONTROL FONKSİYONU
void mesafeOlcuveGonder() {
  long sure;
  int mesafe;

  // Trigger the ultrasonic sensor / Ultrasonik sensörü tetikle
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // Calculate the duration of the pulse / Sinyal süresini hesapla
  sure = pulseIn(echoPin, HIGH);
  // Calculate distance in cm / Mesafeyi cm cinsinden hesapla
  mesafe = sure * 0.034 / 2;

  // Debugging info to Serial Monitor / Hata ayıklama için seri monitör çıktısı
  Serial.print("Mesafe: ");
  Serial.println(mesafe);

  // --- SEND TO BLYNK / BLYNK'E GÖNDER ---
  // Sends the distance value to Virtual Pin V1 / Mesafe değerini V1 sanal pinine gönderir
  Blynk.virtualWrite(V1, mesafe); 

  // --- PHYSICAL ALERT LOGIC / FİZİKSEL UYARI MANTIĞI ---
  
  // SAFE ZONE / GÜVENLİ BÖLGE (>10cm)
  if (mesafe > 10 || mesafe == 0) { 
    digitalWrite(ledYesil, HIGH);
    digitalWrite(ledSari, LOW);
    digitalWrite(ledKirmizi, LOW);
    noTone(buzzerPin);
  } 
  // CAUTION / DİKKAT (5cm - 10cm)
  else if (mesafe <= 10 && mesafe > 5) { 
    digitalWrite(ledYesil, LOW);
    digitalWrite(ledSari, HIGH);
    digitalWrite(ledKirmizi, LOW);
    // Short beep / Kısa bip sesi
    digitalWrite(buzzerPin, HIGH); delay(50); digitalWrite(buzzerPin, LOW); 
  } 
  // DANGER / TEHLİKE (0cm - 5cm)
  else if (mesafe <= 5 && mesafe > 0) { 
    digitalWrite(ledYesil, LOW);
    digitalWrite(ledSari, LOW);
    digitalWrite(ledKirmizi, HIGH);
    tone(buzzerPin, 1000); // Continuous tone / Sürekli ses
  }
}

void setup() {
  // Start serial communication / Seri haberleşmeyi başlat
  Serial.begin(115200);
  
  // Initialize Blynk and WiFi / Blynk ve WiFi bağlantısını başlat
  Blynk.begin(auth, ssid, pass);
  
  // Set pin modes / Pinlerin giriş/çıkış modlarını ayarla
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledYesil, OUTPUT);
  pinMode(ledSari, OUTPUT);
  pinMode(ledKirmizi, OUTPUT);

  // Run the function every 1000ms (1 second) / Fonksiyonu her 1 saniyede bir çalıştır
  timer.setInterval(1000L, mesafeOlcuveGonder);
}

void loop() {
  Blynk.run(); // Maintains Blynk connection / Blynk bağlantısını sürdürür
  timer.run(); // Keeps the timer running / Zamanlayıcıyı çalıştırır
}
