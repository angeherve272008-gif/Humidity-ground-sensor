#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecureBearSSL.h>

// ================= WIFI =================
const char* ssid = "youpilab_fibre 2G";
const char* password = "Washingi_loV3_yl2025Fibre#Cit1";

// ================= API =================
const String BASE_URL = "https://iot.youpilab.com/api";

const String APP_ID  = "humfd1eb";
const String APP_KEY = "950c0e8b";

const String PARAM_ALIAS = "HGS";

// ================= PINS =================
#define AO A0
#define SENSOR_POWER 12   // D6

#define SEC 13            // D7
#define HUM 5             // D1


// ================= CALIBRATION =================
// À ajuster selon ton capteur (valeurs analogiques brutes 0-1023)
const int VALEUR_SEC  = 880;   // valeur lue quand le sol est totalement sec
const int VALEUR_HUM  = 520;   // valeur lue quand le sol est totalement humide (dans l'eau)

// ================= VARIABLES =================
int  soilRaw = 0;
int  soilPercent = 0;

// ================= TIMERS =================
unsigned long previousMillis = 0;
const long interval = 3000;

// ================= WIFI =================
void setup_wifi()
{
  WiFi.begin(ssid, password);

  Serial.print("[WIFI] Connexion");
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n[WIFI] Connecté !");
  Serial.println(WiFi.localIP());
}

// ================= LECTURE CAPTEUR =================
int readSoilMoisture()
{
  // On alimente le capteur juste avant la lecture
  // pour limiter la corrosion des électrodes
  digitalWrite(SENSOR_POWER, HIGH);
  delay(150);

  int value = analogRead(AO);

  digitalWrite(SENSOR_POWER, LOW);

  return value;
}

int toPercent(int rawValue)
{
  int percent = map(rawValue, VALEUR_SEC, VALEUR_HUM, 0, 100);
  percent = constrain(percent, 0, 100);
  return percent;
}

// ================= AFFICHAGE NIVEAU (LEDS) =================
void updateLevelLeds(int percent)
{
  digitalWrite(SEC, LOW);
  digitalWrite(HUM, LOW);

  if (percent < 30)
  {
    digitalWrite(SEC, HIGH);
    Serial.println("[NIVEAU] SEC");
  }
  else
  {
    digitalWrite(HUM, HIGH);
    Serial.println("[NIVEAU] HUMIDE");
  }
}

// ================= SEND DATA =================
void sendData(int percent)
{
  if (WiFi.status() != WL_CONNECTED) return;

  std::unique_ptr<BearSSL::WiFiClientSecure> client(new BearSSL::WiFiClientSecure);
  client->setInsecure(); // pas de vérification du certificat (simple, mais moins sécurisé)

  HTTPClient http;

  String url =
    BASE_URL +
    "/data/send?APP_ID=" + APP_ID +
    "&APP_KEY=" + APP_KEY +
    "&" + PARAM_ALIAS + "=" + String(percent);

  http.begin(*client, url);

  int httpCode = http.GET();

  Serial.print("[HTTP SEND] ");
  Serial.println(httpCode);

  if (httpCode > 0)
  {
    String payload = http.getString();
    Serial.println(payload);
  }

  http.end();
}

// ================= SETUP =================
void setup()
{
  Serial.begin(115200);

  pinMode(SENSOR_POWER, OUTPUT);
  digitalWrite(SENSOR_POWER, LOW);

  pinMode(SEC, OUTPUT);
  pinMode(HUM, OUTPUT);

  setup_wifi();

}

// ================= LOOP =================
void loop()
{
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval)
  {
    previousMillis = currentMillis;

    soilRaw = readSoilMoisture();
    soilPercent = toPercent(soilRaw);

    Serial.print("Valeur brute: ");
    Serial.println(soilRaw);

    Serial.print("Humidité sol (%): ");
    Serial.println(soilPercent);

    updateLevelLeds(soilPercent);
    sendData(soilPercent);
  }
}
