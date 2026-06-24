#include <Arduino.h>
#include <Servo.h>

// Définition des broches
const int pinLDRGauche = A0; 
const int pinLDRDroite = A1;
const int pinServo = 10;
const int pinLed = LED_BUILTIN; // LED intégrée (UNO: D13)
const bool TEST_SERVO_SWEEP = false; // mettre à true pour tester le servo au démarrage

Servo monServo;
int positionServo = 90; // Position initiale au centre (90 degrés)
int targetServoPosition = 90; // Position cible pour stabilisation
const int tolerance = 5;  // Écart minimum pour déclencher le mouvement
const int stabilizationStep = 2; // petit pas pour stabiliser le mouvement du servo

// Filtrage et hystérésis pour réduire les perturbations du signal
float ldrLeftFiltered = 0.0;
float ldrRightFiltered = 0.0;
const float alpha = 0.2; // facteur EMA (0..1), plus petit = plus lisse
int stableCounter = 0;
const int requiredStable = 3; // nb d'échantillons consécutifs requis
unsigned long lastMoveMillis = 0;
const unsigned long minMoveInterval = 150; // ms minimal entre mouvements
const int stepSize = 10; // pas de rotation par mouvement
const unsigned long printInterval = 500; // ms intervalle d'affichage série
unsigned long lastPrintMillis = 0;

void setup() {
  monServo.attach(pinServo);
  monServo.write(positionServo);
  targetServoPosition = positionServo;
  pinMode(pinLed, OUTPUT);
  // initialiser les filtres avec les valeurs actuelles
  ldrLeftFiltered = analogRead(pinLDRGauche);
  ldrRightFiltered = analogRead(pinLDRDroite);
  Serial.begin(115200);

  // Test de balayage optionnel pour vérifier le servo
  if (TEST_SERVO_SWEEP) {
    delay(500);
    for (int p = 10; p <= 170; p += 10) {
      monServo.write(p);
      delay(150);
    }
    for (int p = 170; p >= 10; p -= 10) {
      monServo.write(p);
      delay(150);
    }
    monServo.write(positionServo);
  }
}

void stabilizeMotor() {
  if (positionServo < targetServoPosition) {
    positionServo = min(positionServo + stabilizationStep, targetServoPosition);
  } else if (positionServo > targetServoPosition) {
    positionServo = max(positionServo - stabilizationStep, targetServoPosition);
  }
}

void loop() {
  // Lecture de la lumière (valeurs entre 0 et 1023)
  int valeurGauche = analogRead(pinLDRGauche);
  int valeurDroite = analogRead(pinLDRDroite);

  // Mise à jour des filtres (EMA) pour lisser le signal
  ldrLeftFiltered  = (1.0 - alpha) * ldrLeftFiltered  + alpha * valeurGauche;
  ldrRightFiltered = (1.0 - alpha) * ldrRightFiltered + alpha * valeurDroite;

  // Calcul de la différence absolue sur valeurs filtrées
  float difference = abs(ldrLeftFiltered - ldrRightFiltered);

  // Hystérésis : la différence doit être stable plusieurs cycles
  if (difference > tolerance) {
    stableCounter++;
  } else {
    stableCounter = 0;
  }

  bool movementActive = (stableCounter >= requiredStable);
  // Si stable plusieurs fois et délai minimal écoulé, définir une nouvelle position cible
  if (movementActive && (millis() - lastMoveMillis) > minMoveInterval) {
    if (ldrLeftFiltered > ldrRightFiltered) {
      targetServoPosition -= stepSize; // Tourner vers la gauche
    } else {
      targetServoPosition += stepSize; // Tourner vers la droite
    }
    lastMoveMillis = millis();
  }

  // Limitation de la position cible pour ne pas forcer sur le mécanisme (ex: entre 10 et 170°)
  targetServoPosition = constrain(targetServoPosition, 10, 170);

  // Stabilisation du moteur en douceur vers la cible
  stabilizeMotor();

  // Écriture de la nouvelle position sur le servomoteur
  monServo.write(positionServo);

  // LED allumée tant que le signal est actif (différence > tolérance)
  digitalWrite(pinLed, (difference > tolerance) ? HIGH : LOW);

  // Impressions série périodiques pour debug
  if (millis() - lastPrintMillis >= printInterval) {
    lastPrintMillis = millis();
    Serial.print("rawL="); Serial.print(valeurGauche);
    Serial.print("/"); Serial.print(valeurDroite);
    Serial.print(" filtered="); Serial.print((int)ldrLeftFiltered);
    Serial.print("/"); Serial.print((int)ldrRightFiltered);
    Serial.print(" diff="); Serial.print((int)difference);
    Serial.print(" stable="); Serial.print(stableCounter);
    Serial.print(" pos="); Serial.println(positionServo);
  }


  delay(50);
}