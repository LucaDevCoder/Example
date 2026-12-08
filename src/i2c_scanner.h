#ifndef I2C_SCANNER_H
#define I2C_SCANNER_H

#include <Arduino.h>
#include <Wire.h>
#include "pinout.h"

inline void scanI2CDevices() {
    Serial.println("\n--- Inizio Scansione Bus I2C ---");
    // Inizializza il bus usando i pin globali definiti in pinout.h
    Wire.begin(ESP32_I2C_SDA_PIN, ESP32_I2C_SCL_PIN);
    
    byte count = 0;
    for (byte address = 1; address < 127; address++) {
        Wire.beginTransmission(address);
        byte error = Wire.endTransmission();

        if (error == 0) {
            Serial.print("Dispositivo I2C trovato all'indirizzo: 0x");
            if (address < 16) Serial.print("0");
            Serial.print(address, HEX);
            
            // Riconoscimento basato sugli indirizzi noti
            if (address == I2C_RTC_Address) {
                Serial.print(" -> Real Time Clock (PCF85063)");
            } else if (address == I2C_SHTC3_Address) {
                Serial.print(" -> Sensore Temp/Umidita (SHTC3)");
            } else if (address == 0x10) {
                Serial.print(" -> Possibile Audio Codec / Speaker");
            }
            Serial.println();
            count++;
        }
    }
    
    if (count == 0) {
        Serial.println("Nessun dispositivo I2C trovato! Controlla i collegamenti.");
    } else {
        Serial.print("Scansione completata. Trovati ");
        Serial.print(count);
        Serial.println(" dispositivi sul bus.");
    }
    Serial.println("----------------------------------\n");
}

#endif // I2C_SCANNER_H