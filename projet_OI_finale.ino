#include <Arduino.h>
#include <Wire.h>

// Bouton d'arcade (D2) et DEL (D3)
#include <Bounce2.h>
Bounce2::Button bouton;

// Encodeur M5 (I2C 0x40) : rotation = zoom
#include <M5_Encoder.h>
M5_Encoder monEncodeur;

// OSC par le port serie (SLIP), comme dans tes projets du cours
#include <MicroOscSlip.h>
MicroOscSlip<128> monOsc(&Serial);

// Chrono pour lire le joystick a intervalle regulier
#include <Chrono.h>
Chrono chronoJoystick;

// Joystick M5 V1.1 (I2C 0x52)
const uint8_t ADRESSE_JOYSTICK = 0x52;
int dernierX = -1;
int dernierY = -1;
int dernierBoutonJoy = -1;

// FONCTION APPELEE LORSQU'UN MESSAGE OSC EST RECU
void traiterMessageOsc(MicroOscMessage &message)
{
    // Unity controle la DEL avec /lumiere 1 ou /lumiere 0
    if (message.checkOscAddressAndTypeTags("/lumiere", "i"))
    {
        int valeur = message.nextAsInt();
        digitalWrite(3, valeur);
    }
}

void setup()
{
    // IMPORTANT : aucun Serial.print() dans ce programme,
    // le port serie ne sert qu'aux messages OSC.
    Serial.begin(115200);

    bouton.attach(2, INPUT_PULLUP);
    bouton.setPressedState(LOW);

    pinMode(3, OUTPUT);
    digitalWrite(3, LOW);

    Wire.begin(); // connecteur blanc Grove
    Wire.setClock(100000);
    monEncodeur.begin();
    Wire.setClock(100000); // on remet la vitesse apres la librairie
}

void loop()
{
    monOsc.onOscMessageReceived(traiterMessageOsc); // ACQUISITION DES MESSAGES

    // ---- Bouton d'arcade ----
    bouton.update();
    if (bouton.pressed())
    {
        monOsc.sendInt("/but0", 1);
    }
    if (bouton.released())
    {
        monOsc.sendInt("/but0", 0);
    }

    // ---- Encodeur ----
    monEncodeur.update();
    int changementEncodeur = monEncodeur.getEncoderChange();
    if (changementEncodeur != 0)
    {
        monOsc.sendInt("/enc/rot", changementEncodeur);
    }
    if (monEncodeur.wasPressed())
    {
        monOsc.sendInt("/enc/but", 1);
    }
    if (monEncodeur.wasReleased())
    {
        monOsc.sendInt("/enc/but", 0);
    }

    // ---- Joystick (toutes les 20 ms, envoye seulement si ca change) ----
    if (chronoJoystick.hasPassed(20))
    { // SI LE CHRONO DEPASSE 20 MILLISECONDES
        chronoJoystick.restart(); // REPARTIR LE CHRONO

        uint8_t recus = Wire.requestFrom(ADRESSE_JOYSTICK, (uint8_t)3);
        if (recus >= 3)
        {
            int x = Wire.read();
            int y = Wire.read();
            int b = Wire.read();

            if (x != dernierX)
            {
                dernierX = x;
                monOsc.sendInt("/joy/x", x);
            }
            if (y != dernierY)
            {
                dernierY = y;
                monOsc.sendInt("/joy/y", y);
            }
            if (b != dernierBoutonJoy)
            {
                dernierBoutonJoy = b;
                monOsc.sendInt("/joy/but", b);
            }
        }
    }
}