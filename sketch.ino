#include <ESP32Servo.h>

// --- DEFINISI PIN ---
// Sensor 1: Deteksi Tangan (Depan)
const int trigPin1 = 5;
const int echoPin1 = 18;

// Sensor 2: Deteksi Sampah Penuh (Dalam)
const int trigPin2 = 19;
const int echoPin2 = 21;

// Aktuator & Indikator
const int servoPin = 13;
const int ledPin = 2;
const int buzzerPin = 4;

// Variabel untuk Servo dan Pengukuran
Servo tutupSampah;
long durasi, jarakTangan, jarakSampah;

void setup() {
  Serial.begin(115200);
  
  // Atur mode pin
  pinMode(trigPin1, OUTPUT);
  pinMode(echoPin1, INPUT);
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  
  // Inisialisasi Servo
  tutupSampah.attach(servoPin);
  tutupSampah.write(0); // Posisi awal: Tutup (0 derajat)
  
  // Matikan indikator di awal
  digitalWrite(ledPin, LOW);
  digitalWrite(buzzerPin, LOW);
  
  Serial.println("Sistem Smart Trash Bin Aktif...");
}

void loop() {
  // --- 1. BACA SENSOR TANGAN (BUKA TUTUP) ---
  digitalWrite(trigPin1, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin1, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin1, LOW);
  durasi = pulseIn(echoPin1, HIGH);
  jarakTangan = durasi * 0.034 / 2;

  // Jika ada tangan/tangan mendekat (< 20 cm)
  if (jarakTangan < 20) {
    tutupSampah.write(90); // Buka tutup (90 derajat)
    Serial.println("Tangan Terdeteksi: Tutup Terbuka");
  } else {
    tutupSampah.write(0);  // Tutup kembali
  }

  delay(500); // Jeda agar servo tidak bergerak terlalu cepat/bergetar

  // --- 2. BACA SENSOR SAMPAH (DETEKSI PENUH) ---
  digitalWrite(trigPin2, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin2, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin2, LOW);
  durasi = pulseIn(echoPin2, HIGH);
  jarakSampah = durasi * 0.034 / 2;

  // Jika sampah sudah mendekati sensor (< 10 cm dari atas)
  if (jarakSampah < 10) {
    digitalWrite(ledPin, HIGH); // Nyalakan LED Merah
    tone(buzzerPin, 1000);      // Bunyikan Buzzer (frekuensi 1000Hz)
    Serial.println("PERINGATAN: SAMPAH PENUH!");
  } else {
    digitalWrite(ledPin, LOW);  // Matikan LED
    noTone(buzzerPin);          // Matikan Buzzer
  }

  delay(500); // Jeda pembacaan sensor (setengah detik)
}