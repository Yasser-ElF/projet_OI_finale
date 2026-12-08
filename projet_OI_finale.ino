#include <Arduino.h>
#include <Wire.h>
#include <Chrono.h>

Chrono monChrono;

void setup() {
    Serial.begin(115200);
    Wire.begin();
}

void loop() {

    // Lire les valeurs du joystick
    if (monChrono.hasPassed(22)) {
        monChrono.restart();

        Wire.requestFrom(0x52, 3);

        if (Wire.available() >= 3) {
            int x = Wire.read();
            int y = Wire.read();
            int bouton = Wire.read();

            Serial.print("X : ");
            Serial.print(x);
            Serial.print(" Y : ");
            Serial.print(y);
            Serial.print(" Bouton : ");
            Serial.println(bouton);
        } else {
            Serial.println("Joystick non detecte");
        }
    }
}