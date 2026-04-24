# IoT-DistanceMaster
ESP32 ve HC-SR04 tabanlı, Blynk IoT entegrasyonlu akıllı mesafe ölçüm ve uyarı sistemi./Smart distance measurement and alert system based on ESP32 and HC-SR04 with Blynk IoT integration.

Bu proje, **ESP32 DevKitV1** ve **HC-SR04** ultrasonik sensör kullanarak mesafe ölçümü yapan ve verileri anlık olarak **Blynk IoT** platformuna aktaran akıllı bir takip sistemidir.

This project is a smart tracking system that measures distance using **ESP32 DevKitV1** and **HC-SR04** sensors, transmitting real-time data to the **Blynk IoT** cloud platform.

---

## 🛠 Özellikler (Features)

* **Real-time Monitoring:** Mesafeyi Blynk mobil/web arayüzünden anlık takip. (Instant distance tracking via Blynk.)
* **Visual & Audio Alerts:** Mesafe azaldıkça hızlanan/değişen LED ve Buzzer uyarısı. (Dynamic LED and Buzzer alerts based on distance.)
* **Cloud Integration:** Verilerin WiFi üzerinden güvenli aktarımı. (Secure data transmission over WiFi.)
* **Efficiency:** `BlynkTimer` kullanımıyla işlemciyi yormayan verimli kod yapısı. (Efficient code structure using BlynkTimer.)

---

## 🚦 Çalışma Mantığı (System Logic)

| Mesafe (Distance) | Durum (Status) | Uyarı (Alert) |
| :--- | :--- | :--- |
| **> 10 cm** | Safe (Güvenli) | Yeşil LED Yanar (Green LED) |
| **5 - 10 cm** | Caution (Dikkat) | Sarı LED + Kısa Bip (Yellow LED + Short Beep) |
| **< 5 cm** | Danger (Tehlike) | Kırmızı LED + Sürekli Ses (Red LED + Constant Tone) |

---

## ⚙️ Kurulum (Installation)

1.  **Blynk Setup:**
    * Blynk Console üzerinden bir `Template` oluşturun.
    * `V1` (Integer) Sanal Pinini (Virtual Pin) ekleyin.
2.  **Arduino IDE:**
    * `Blynk` ve `WiFi` kütüphanelerini kütüphane yöneticisinden kurun.
    * Kart seçimini `DOIT ESP32 DEVKIT V1` olarak yapın.
3.  **Code:**
    * `Auth Token`, `SSID` ve `Password` bilgilerini koda girin ve yükleyin.

