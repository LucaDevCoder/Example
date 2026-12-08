#include <Arduino.h>
#include <SPI.h>
#include <SD_MMC.h>
#include <GxEPD2_BW.h>
#include <Adafruit_SHTC3.h>
#include <SensorPCF85063.hpp>
#include <Freenove_ES8311.h>
#include "font/Unicode7pt7b.h"
#include "pinout.h"
#include "i2c_scanner.h"

// SEZIONE DISPLAY E-PAPER
GxEPD2_BW<GxEPD2_154_D67, GxEPD2_154_D67::HEIGHT> display(GxEPD2_154_D67(EPD_CS_PIN, EPD_DC_PIN, EPD_RST_PIN, EPD_BUSY_PIN));

void initDisplay() {
	Serial.println("[Display] Inizializzazione pannello E-Paper...");
	pinMode(EPD_PWR_PIN, OUTPUT);
	digitalWrite(EPD_PWR_PIN, LOW); // LOW accende l'alimentazione del display (EPD3V3_EN)
	SPI.begin(EPD_SCK_PIN, -1, EPD_MOSI_PIN, EPD_CS_PIN);
	display.init(115200);
	display.setFont(&Unicode7pt7b);
	display.setRotation(0);
}

// SEZIONE ALIMENTAZIONE & BATTERIA
void initPower() {
	// Mantiene acceso il circuito della batteria (Latch)
	pinMode(VBAT_PWR_PIN, OUTPUT);
	digitalWrite(VBAT_PWR_PIN, HIGH);
	Serial.println("[Power] Latch batteria attivato (VBAT_PWR_PIN -> HIGH)...");

	// Spegnimento preventivo del rail audio/amplificatore (PA_EN_PIN alto = spento)
	#ifdef PA_EN_PIN
	pinMode(PA_EN_PIN, OUTPUT);
	digitalWrite(PA_EN_PIN, HIGH); 
	#endif
}

int leggiBatteria() {
	pinMode(BAT_ADC_PIN, INPUT);
	uint32_t millivoltsLetti = analogReadMilliVolts(BAT_ADC_PIN);
	uint32_t voltaggioBatteria = millivoltsLetti * 2; // Divisore di tensione 1:2
	int percentuale = map(voltaggioBatteria, 3300, 4200, 0, 100);
	if (percentuale > 100) percentuale = 100;
	if (percentuale < 0) percentuale = 0;
	return percentuale;
}

// SEZIONE MICROSD (SDMMC 1-bit)
void initMicroSD() {
	Serial.println("[SD Card] Configurazione e mount microSD...");
	SD_MMC.setPins(SD_CLK_PIN, SD_MOSI_PIN, SD_MISO_PIN);
	if (!SD_MMC.begin("/sdcard", true)) {
		Serial.println("[SD Card] Errore: Montaggio SD fallito o scheda non presente.");
	} else {
		Serial.println("[SD Card] MicroSD montata con successo.");
	}
}

// SEZIONE RTC (Real Time Clock - PCF85063)
SensorPCF85063 rtc;

void initRTC() {
	Serial.println("[RTC] Inizializzazione PCF85063...");
	// Il bus Wire viene avviato sui pin definiti in pinout.h
	rtc.begin(Wire, ESP32_I2C_SDA_PIN, ESP32_I2C_SCL_PIN);
}

// SEZIONE SHTC3 (Sensore Temperatura e Umidità)
Adafruit_SHTC3 shtc3 = Adafruit_SHTC3();

void initSHTC3() {
	Serial.println("[SHTC3] Inizializzazione sensore Temp/Umidità...");
	if (!shtc3.begin(&Wire)) {
		Serial.println("[SHTC3] Errore: Sensore SHTC3 non trovato sul bus I2C!");
	} else {
		Serial.println("[SHTC3] Sensore SHTC3 pronto.");
	}
}

// SEZIONE CODEC AUDIO (ES8311) - ATTENZIONE: NON CHIAMATA NEL SETUP
Freenove_ES8311 audio;

void initAudio() {
	// Il metodo viene preservato ma non eseguito finché non verifichiamo l'indirizzo esatto via seriale
	audio.setI2CPins(ESP32_I2C_SDA_PIN, ESP32_I2C_SCL_PIN, 0x10); // Indirizzo di test da confermare con lo scanner
	audio.setI2SPins(I2S_SCLK_PIN, I2S_LRCK_PIN, I2S_DSDIN_PIN, I2S_ASDOUT_PIN, I2S_MCLK_PIN);
	audio.setPAPin(PA_EN_PIN);

	if (!audio.begin(24000, 256, 70, 40, true)) {
		Serial.println("[Audio] Errore: Inizializzazione ES8311 fallita!");
	} else {
		Serial.println("[Audio] ES8311 inizializzato correttamente.");
	}
}

// SETUP PRINCIPALE
void setup() {
	Serial.begin(115200);
	delay(1500);
	Serial.println("\n========================================");
	Serial.println("   Avvio Firmware ESP32-S3 ePaper      ");
	Serial.println("========================================");

	// 1. Gestione Alimentazione e Latch Batteria
	initPower();

	// 2. Configurazione Bottoni
	pinMode(BOOT_BUTTON_PIN, INPUT_PULLUP);
	pinMode(PWR_BUTTON_PIN, INPUT_PULLUP);

	// 3. Scansione I2C (Mostra a schermo RTC 0x51, SHTC3 0x70 e scova eventuali altri chip come il codec)
	scanI2CDevices();

	// 4. Inizializzazione componenti certi e verificati
	initDisplay();
	initMicroSD();
	initRTC();
	initSHTC3();

	// NOTA: initAudio() è esclusa di proposito per evitare blocchi finché non identifichiamo l'indirizzo I2C corretto tramite lo scanner.
	// Una volta trovato l'indirizzo del codec tramite la console seriale, potremo integrarla.

	Serial.println("\n[Init] Setup completato con successo!\n");
}

void loop() {
	// Esempio base di gestione tasto BOOT
	if (digitalRead(BOOT_BUTTON_PIN) == LOW) {
		Serial.println("[Button] Tasto BOOT premuto. Livello batteria: " + String(leggiBatteria()) + "%");
		delay(300);
	}

	// Spegnimento di sicurezza tramite pressione del tasto PWR
	if (digitalRead(PWR_BUTTON_PIN) == LOW) {
		Serial.println("[Power] Tasto PWR premuto: spengo la scheda (taglio latch)...");
		digitalWrite(VBAT_PWR_PIN, LOW);
	}

	delay(100);
}