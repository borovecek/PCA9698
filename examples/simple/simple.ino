#include <Wire.h>
#include "PCA9698.h"

// Dvě desky PCA9698
PCA9698 pca9698_1(0x20);
PCA9698 pca9698_2(0x21);

void setup() {
  Serial.begin(115200);
  Wire.begin();

  pca9698_1.begin();
  pca9698_2.begin();

  // Zapneme pár relé
  pca9698_1.digitalWrite(0, HIGH); // P1.0
  pca9698_1.digitalWrite(3, HIGH); // P1.3
  pca9698_2.digitalWrite(6, HIGH); // P0.0
}

void loop() {
  // Blikání pro test
  static bool state = false;
  state = !state;

  pca9698_1.digitalWrite(0, state ? HIGH : LOW);
  pca9698_2.digitalWrite(3, state ? HIGH : LOW);

  delay(1000);
}
