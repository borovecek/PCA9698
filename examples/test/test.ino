#include <Wire.h>
#include "PCA9698.h"

// Dvě desky PCA9698
PCA9698 pca9698_1(0x20);
PCA9698 pca9698_2(0x21);

// Celkový počet výstupů na jedné desce
const uint8_t TOTAL_PINS = 24;

// Délka prodlevy mezi kroky (ms)
const uint16_t STEP_DELAY = 300;

void setup() {
  Serial.begin(115200);
  Wire.begin();

  Serial.println("Inicializace PCA9698...");
  pca9698_1.begin();
  pca9698_2.begin();
  Serial.println("Hotovo.");

  // Vypne všechny výstupy na začátku
  for (uint8_t i = 0; i < TOTAL_PINS; i++) {
    pca9698_1.digitalWrite(i, LOW);
    pca9698_2.digitalWrite(i, LOW);
  }
  Serial.println("Všechny výstupy vypnuty.");
}

void loop() {
  static int lastPin = -1;
  static int currentPin = 0;
  static bool board2 = false; // přepínání mezi deskami

  // Zhasni předchozí výstup
  if (lastPin >= 0) {
    if (board2)
      pca9698_2.digitalWrite(lastPin, LOW);
    else
      pca9698_1.digitalWrite(lastPin, LOW);
  }

  // Rozsviť aktuální výstup
  if (board2)
    pca9698_2.digitalWrite(currentPin, HIGH);
  else
    pca9698_1.digitalWrite(currentPin, HIGH);

  // Vypiš do Serialu
  Serial.print("Deska ");
  Serial.print(board2 ? "2" : "1");
  Serial.print(" -> pin ");
  Serial.println(currentPin);

  // Posun na další pin
  lastPin = currentPin;
  currentPin++;

  // Po 24 pinech přepne na druhou desku
  if (currentPin >= TOTAL_PINS) {
    currentPin = 0;
    board2 = !board2;
    Serial.println("----------------------");
  }

  delay(STEP_DELAY);
}
