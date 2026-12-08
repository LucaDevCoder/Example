#ifndef PINOUT_H
#define PINOUT_H

// 1. DISPLAY (E-Paper)
#define EPD_SCK_PIN       GPIO_NUM_12
#define EPD_MOSI_PIN      GPIO_NUM_13
#define EPD_CS_PIN        GPIO_NUM_11
#define EPD_DC_PIN        GPIO_NUM_10
#define EPD_RST_PIN       GPIO_NUM_9
#define EPD_BUSY_PIN      GPIO_NUM_8
#define EPD_PWR_PIN       GPIO_NUM_6    // EPD3V3_EN (alimentazione pannello)
#define EPD_TP_RST_PIN    GPIO_NUM_7
#define EPD_TP_INT_PIN    GPIO_NUM_21

// 2. BOTTONI E INPUT/OUTPUT
#define BOOT_BUTTON_PIN   GPIO_NUM_0    // BOOT / Key1 (active-low)
#define PWR_BUTTON_PIN    GPIO_NUM_18   // PWR / BAT_KEY (soft-off long press)

// 3. I2C (Pin e Indirizzi Dispositivi)
#define ESP32_I2C_SDA_PIN GPIO_NUM_47
#define ESP32_I2C_SCL_PIN GPIO_NUM_48
#define RTC_INT_PIN       GPIO_NUM_5    // PCF85063 INT

// 4. AUDIO (I2S)
#define I2S_MCLK_PIN      GPIO_NUM_14
#define I2S_SCLK_PIN      GPIO_NUM_15
#define I2S_ASDOUT_PIN    GPIO_NUM_16
#define I2S_LRCK_PIN      GPIO_NUM_38
#define I2S_DSDIN_PIN     GPIO_NUM_45

// 5. SPEAKER / AMPLIFICATORE
#define PA_EN_PIN         GPIO_NUM_42   // Power rail alimentazione amplificatore/codec/mic
#define PA_CTRL_PIN       GPIO_NUM_46   // Amp enable (attivo durante la riproduzione)

// 6. ADDRESS I2C
#define I2C_RTC_Address        0x51     // RealTime Clock
#define I2C_SHTC3_Address      0x70     // Sensore Temperatura e umidita

// 7. SD CARD (microSD 1-bit SDIO)
#define SD_CLK_PIN        GPIO_NUM_39
#define SD_MISO_PIN       GPIO_NUM_40   // D0
#define SD_MOSI_PIN       GPIO_NUM_41   // CMD

// 8. ALIMENTAZIONE E BATTERIA
#define VBAT_PWR_PIN      GPIO_NUM_17   // BatControl / Latch batteria (mantiene acceso se HIGH)
#define BAT_ADC_PIN       GPIO_NUM_4    // ADC per lettura tensione batteria

#endif