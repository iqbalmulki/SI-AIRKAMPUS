# SI-AIRKAMPUS: Smart Campus Water Monitoring System

SI-AIRKAMPUS adalah sistem monitoring ketersediaan air minum di lingkungan kampus berbasis Internet of Things (IoT). Proyek ini diimplementasikan dalam bentuk **simulasi penuh (100% Virtual)** menggunakan kombinasi platform Wokwi, cloud database Firebase, dan dashboard web interaktif yang dideploy via Vercel.

Sistem ini dirancang untuk memantau volume air pada galon/dispenser secara *real-time* guna mengoptimalkan logistik pengisian ulang air minum di area kampus.

---

## 🚀 Arsitektur Sistem

1. **Hardware Simulation (Perangkat Keras)**: ESP32 + Sensor Ultrasonik (HC-SR04) merakit simulasi pengukuran jarak/ketinggian permukaan air di dalam wadah galon melalui platform Wokwi.
2. **Cloud Database (Backend)**: Data telemetri (volume air dan suhu) dikirim oleh ESP32 menggunakan protokol HTTP (PUT request) ke **Firebase Realtime Database**.
3. **Web Dashboard (Frontend)**: Dashboard berbasis HTML, Tailwind CSS, dan Chart.js menarik data JSON langsung dari Firebase untuk menampilkan visualisasi persentase air, status logistik (`AMAN` / `KRITIS`), serta grafik tren data secara *real-time*.

---

## 📂 Struktur Folder Proyek

```text
📁 dashboard-air (Folder Utama)
 ├── 📄 index.html             <-- Source code dashboard web (Frontend)
 ├── 📄 README.md              <-- Dokumentasi proyek ini
 └── 📁 simulasi-wokwi         <-- Folder file perangkat keras (Backend)
      ├── 📄 diagram.json      <-- Tata letak sirkuit virtual Wokwi
      └── 📄 sketch.ino        <-- Kode program C++ untuk ESP32

---

## 🛠️ Teknologi yang Digunakan

1. **Simulasi Perangkat**: Wokwi Simulation 
2. **Platform**: Arduino
3. **Mikrokontroler**: ESP32 DevKit v1 (Virtual)
4. **Sensor**: HC-SR04 Ultrasonic Sensor & Random Temperature Generator
5. **Database**: Firebase Realtime Database (Google Cloud)
6. **Frontend/UI**: HTML5, Tailwind CSS (via CDN), Chart.js (Line Chart)
7. **Hosting**: Vercel

---

## 🔌 Konfigurasi Pin (Wokwi)


| Komponen           | Pin ESP32 | Keterangan      | Warna Kabel |
| ------------------ | --------- | --------------- | ----------- |
| HC-SR04 VCC        | 3V3       | Power 3.3V      | Merah       |
| HC-SR04 Trig       | GPIO 5    | Trigger         | Kuning      |
| HC-SR04 Echo       | GPIO 18   | Echo            | Hijau       |
| HC-SR04 GND        | GND       | Ground          | Hitam       |

---

## 📊 Data Flow

1. **Sensor Measurement**: Sensor mengukur jarak permukaan air.
2. **Conversion**: Jarak diubah menjadi persentase volume air.
3. **Transmission**: Data dikirim ke Firebase Realtime Database (URL: `https://si-airkampus-default-rtdb.firebaseio.com/volume`).
4. **Visualization**: Dashboard mengambil data dari URL tersebut dan menampilkannya.

---

## 💻 Cara Menjalankan Simulasi

## 1. Menjalankan Perangkat Keras (Wokwi)

1. Buka situs Wokwi.
2. Buat proyek baru dengan board ESP32.
3. Salin isi file simulasi-wokwi/sketch.ino ke editor kode Wokwi dan sesuaikan URL Firebase Database milik Anda.
4. Salin isi file simulasi-wokwi/diagram.json ke tab diagram di Wokwi untuk membentuk sirkuit otomatis.
5. Klik tombol Play/Simulate.

## 2. Membuka Dashboard Web

1. Dashboard web utama dapat diakses langsung secara online melalui tautan produksi di Vercel (masukkan link Vercel Anda di sini jika sudah dideploy).
2. Untuk pengujian lokal, cukup buka file index.html menggunakan browser pilihan Anda (Chrome/Edge/Firefox).
3. Geser slider jarak pada sensor HC-SR04 di Wokwi untuk melihat perubahan data visual pada dashboard secara instan (interfalan pembaruan data setiap 3 detik).

---

## 🔌 Konfigurasi Database (Firebase Realtime Database)

Berikut adalah struktur database yang digunakan dalam proyek ini:

```json
{
  "volume": 75,     // Persentase volume air (integer 0-100)
  "suhu": 25.5      // Suhu ruangan dalam Celsius (float)
}
```

--- 