#pragma once
// Waveshare ESP32-S3-Touch-AMOLED-2.16, Arduino example 05_LVGL_Widgets.
// https://docs.waveshare.com/ESP32-S3-Touch-AMOLED-2.16
#define XPOWERS_CHIP_AXP2101
#define TP_SQUARE_LAYOUT true

// CO5300 QSPI. Keep the existing art, UI and hitboxes in design coordinates.
#define LCD_SDIO0 4
#define LCD_SDIO1 5
#define LCD_SDIO2 6
#define LCD_SDIO3 7
#define LCD_SCLK 38
#define LCD_CS 12
#define LCD_RESET 39
#define LCD_WIDTH 466
#define LCD_HEIGHT 466
#define PANEL_W 480
#define PANEL_H 480
#define PANEL_COL_OFFSET 0

// Shared I2C bus, CST9220 touch.
#define IIC_SDA 15
#define IIC_SCL 14
#define TP_INT 11
#define TP_RESET 40

// ES8311 playback / ES7210 input.
#define I2S_MCK_IO 42
#define I2S_BCK_IO 9
#define I2S_DI_IO 10
#define I2S_WS_IO 45
#define I2S_DO_IO 8
#define PA 46

#define SDMMC_CLK 2
#define SDMMC_CMD 1
#define SDMMC_DATA 3
#define SDMMC_CS 41
