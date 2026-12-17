#pragma once

// M5Stack PaperDIY pin map. The parallel-EPD bus is the M5Stack PaperS3 one
// except for OE: the panel's XOE is tied to the PM1-driven EPD rail, so no GPIO
// drives it. The other differences are the two user buttons, the M5PM1 PMIC
// rails, and the absence of touch/RTC/IMU.

// ED047TC1 8-bit parallel data bus, D0..D7.
#define PAPERDIY_EP_D0 6
#define PAPERDIY_EP_D1 14
#define PAPERDIY_EP_D2 7
#define PAPERDIY_EP_D3 12
#define PAPERDIY_EP_D4 9
#define PAPERDIY_EP_D5 11
#define PAPERDIY_EP_D6 8
#define PAPERDIY_EP_D7 10

// Row/frame timing. Bus_EPD's stock power sequence drives PWR/SPV itself;
// the PM1 GPIO2 EPD rail is raised by BoardPaperDiy::prepareEpdPower().
#define PAPERDIY_EP_SPH 13  // XSTL: start pulse, horizontal
#define PAPERDIY_EP_CL 16   // XCL: pixel clock
#define PAPERDIY_EP_LE 15   // XLE: latch enable
#define PAPERDIY_EP_SPV 17  // start pulse, vertical
#define PAPERDIY_EP_CKV 18  // vertical clock
// Output enable: none. XOE follows the PM1 GPIO2 EPD rail, and G45 (the PaperS3
// OE) is MCLK on the FPC-I2S expansion connector, so Bus_EPD must leave it
// alone; it skips a negative pin. Source: M5GFX a5fdf82 (0.3.1), from the
// official PinMap and schematic.
#define PAPERDIY_EP_OE -1
#define PAPERDIY_EP_PWR 46  // EPD rail enable (boost converter)

// Two user buttons, active-low (M5Unified BtnA = GPIO4, BtnB = GPIO3).
#define PAPERDIY_BTN_A 4
#define PAPERDIY_BTN_B 3

// M5PM1 PMIC on the internal I2C bus (shared with the EPD power rail).
#define PAPERDIY_PM1_SDA 41
#define PAPERDIY_PM1_SCL 42
