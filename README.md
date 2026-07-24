# 🌱 Système Connecté de Détection d’Humidité du Sol

##  Description
CSystème simple et efficace permettant de mesurer en temps réel l’humidité du sol à l’aide d’un capteur analogique connecté à un microcontrôleur ESP8266. Le système affiche localement l’état du sol via deux LEDs et peut être étendu pour transmettre les données vers une plateforme IoT.

-  Rouge → Sol sec  
-  Vert → Sol humide  

---

##  Objectif
Optimiser l’arrosage et éviter :
- Le manque d’eau
- L’excès d’eau

---

##  Matériel utilisé

| Composant                     | Quantité | Broche ESP8266 | Rôle |
|------------------------------|----------|----------------|------|
| ESP8266 (NodeMCU)            | 1        | -              | Microcontrôleur principal |
| Capteur humidité du sol      | 1        | A0             | Mesure l’humidité |
| LED rouge                    | 1        | GPIO13         | Indique sol sec |
| LED verte                    | 1        | GPIO5          | Indique sol humide |
| Résistances (~220Ω)          | 2        | GND            | Protection LEDs |
| Breadboard + fils            | -        | -              | Connexions |

---

##  Câblage

### ESP8266
- VIN → +
- GND → –
- A0 → AO capteur

### Capteur
- VCC → +
- GND → –
- AO → A0

### LEDs
- Rouge → GPIO13 → résistance → GND
- Verte → GPIO5 → résistance → GND

---

##  Fonctionnement
Le capteur envoie une valeur analogique :
- Sol sec → LED rouge ON
- Sol humide → LED verte ON

---

##  Code de base 
```cpp
#define RED_LED 13
#define GREEN_LED 5
#define SENSOR A0

void setup() {
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  int value = analogRead(SENSOR);

  if (value > 600) {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
  } else {
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
  }

  delay(500);
}
```

---

##  Améliorations
- interface IoT plus developpée (WiFi)
- Application mobile connecté
- Arrosage automatique

---

## 👨‍💻 Auteur
HODONOU Ange-Hervé
