#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";

// GANTI dengan URL Firebase kamu sendiri (pastikan diakhiri dengan /telemetry.json)
const String firebaseURL = "https://si-airkampus-default-rtdb.asia-southeast1.firebasedatabase.app/telemetry.json";

const int trigPin = 5;
const int echoPin = 18;
const int TINGGI_MAKSIMAL_GALON = 40; 

void setup() {
  Serial.begin(115200);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.print("Menghubungkan ke Wi-Fi");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nTerhubung ke Jaringan Wokwi!");
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  float jarakCm = duration * 0.034 / 2;

  if (jarakCm > TINGGI_MAKSIMAL_GALON) jarakCm = TINGGI_MAKSIMAL_GALON;

  float tinggiAir = TINGGI_MAKSIMAL_GALON - jarakCm;
  float persentaseAir = (tinggiAir / TINGGI_MAKSIMAL_GALON) * 100;
  if (persentaseAir < 0) persentaseAir = 0;
  
  float suhuAcak = 25.0 + random(0, 50) / 10.0; 

  Serial.print("Volume Air: ");   Serial.print(persentaseAir);
  Serial.print("% | Suhu: "); Serial.print(suhuAcak); Serial.println("C");

  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(firebaseURL);
    http.addHeader("Content-Type", "application/json");

    String jsonPayload = "{\"volume\":" + String(persentaseAir, 1) + 
                         ",\"suhu\":" + String(suhuAcak, 1) + "}";

    int httpResponseCode = http.PUT(jsonPayload);

    if (httpResponseCode > 0) {
      Serial.print("Respon Firebase Server: ");
      Serial.println(httpResponseCode);
    } else {
      Serial.print("Error Pengiriman HTTP: ");
      Serial.println(httpResponseCode);
    }
    http.end();
  }

  delay(3000); 
}