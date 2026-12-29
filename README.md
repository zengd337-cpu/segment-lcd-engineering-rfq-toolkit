# Custom Segment LCD Engineering Toolkit & HT1621 Drivers (Arduino / STM32 HAL)

> **Languages:** English | **[Русский (README.ru.md)](README.ru.md)**

Open-source hardware engineering toolkit and production-ready **HT1621 (32×4, 1/4 Duty, 1/3 Bias) Segment LCD drivers** for **Arduino** and **STM32 HAL**, maintained by the application engineering team at **[Yuxiang Display (Shenzhen Yu Xiang Photoelectric Technology Co., Ltd.)](https://www.yuxiang-display.com/en/)** — an **IATF 16949:2016** & **ISO 9001:2015** certified **segment LCD display manufacturer**, segment LCD manufacturer China, custom LCD manufacturer Shenzhen, monochrome LCD manufacturer, LCD glass manufacturer, and OEM/ODM segment display supplier operating Shenzhen and Fujian facilities since 2015 — specializing in custom segment LCD display panels, 7 segment LCD display readouts, and monochrome segment LCD modules (-40°C to +85°C).

> **Free Online Engineering Tools & Downloads (No Login Required):**
> - **Interactive COM/SEG Pin & Project Estimator**: [Calculate LCD Pins, Duty/Bias & Driver IC Online](https://www.yuxiang-display.com/en/segment-display/#yx-seg-calc-wrap)
> - **Free 4-Page Engineering Handbook (PDF)**: [Download Custom Segment LCD Design & RFQ Guide (PDF)](https://www.yuxiang-display.com/Yuxiang-Custom-Segment-LCD-Design-RFQ-Guide.pdf)
> - **Core Solutions**: [Custom Monochrome Segment LCDs (TN/HTN/STN/FSTN/VA)](https://www.yuxiang-display.com/en/segment-display/) | [Custom LCD-Only Backlights](https://www.yuxiang-display.com/en/led-backlight/) | [Turnkey Segment LCD on PCBA + MCU Firmware](https://www.yuxiang-display.com/en/pcba-solution/)

---

## Repository Structure

```text
segment-lcd-engineering-rfq-toolkit/
├── README.md
├── LICENSE                                                      # MIT License
└── drivers/
    ├── ht1621_arduino/
    │   ├── HT1621_SegmentLCD.h                                  # Zero-dependency Arduino C++ driver (32x4)
    │   └── examples/SmartMeterDemo/SmartMeterDemo.ino           # 1/4 Duty, 1/3 Bias smart meter demo
    └── ht1621_stm32_hal/
        ├── ht1621_hal.h                                         # STM32 HAL C header (F0/F1/F4/L0/L4/G0)
        └── ht1621_hal.c                                         # STM32 HAL C driver implementation
```

---

## Quick Start: HT1621 3-Wire Wiring (Arduino & STM32)

The **HT1621** drives up to **128 segments (32 SEG × 4 COM, 1/4 Duty, 1/3 Bias)** using only **3 MCU GPIO pins** (`CS`, `WR`, `DATA`) and generates a true zero-DC AC waveform to prevent LCD electrolysis burn-in.

```text
+-----------------------+                        +----------------------------+
|  Arduino / STM32 MCU  |                        |   HT1621 + Segment LCD     |
|                       |    CS   (Active Low)   |                            |
|     GPIO (e.g. D10)   |----------------------->|  CS                        |
|     GPIO (e.g. D11)   |    WR   (Rising Edge)  |  WR       COM0..COM3 ----> | Custom TN/HTN/
|     GPIO (e.g. D12)   |    DATA (MSB / LSB)    |  DATA     SEG0..SEG31 ---> | STN/FSTN/VA
|     3.3V / 5.0V       |----------------------->|  VDD / VLCD (via bias R)   | Segment LCD
|     GND               |----------------------->|  VSS                       |
+-----------------------+                        +----------------------------+
```

### Arduino Example (`HT1621_SegmentLCD.h`)
```cpp
#include "HT1621_SegmentLCD.h"

HT1621_SegmentLCD lcd(/*cs=*/10, /*wr=*/11, /*data=*/12);

void setup() {
  lcd.begin();       // Configures 1/3 Bias, 4 COM (1/4 Duty), internal 256 kHz RC oscillator
  lcd.testAllOn();   // Factory visual check: illuminates all 128 segments
  delay(800);
  lcd.clearAll();
}

void loop() {
  lcd.writeRam(0, 0x0F); // Set 4 COM bits at SEG address 0 (map to your custom glass truth table)
  delay(1000);
}
```

### STM32 HAL Example (`ht1621_hal.h` / `ht1621_hal.c`)
```c
#include "ht1621_hal.h"

HT1621_HandleTypeDef hlcd = {
  .cs_port = GPIOA, .cs_pin = GPIO_PIN_4,
  .wr_port = GPIOA, .wr_pin = GPIO_PIN_5,
  .data_port = GPIOA, .data_pin = GPIO_PIN_7
};

HT1621_Init(&hlcd);          // 1/3 Bias, 4 COM, SYS_EN, LCD_ON
HT1621_FillAll(&hlcd, 0x0F); // All segments ON for optical check
HAL_Delay(500);
HT1621_ClearAll(&hlcd);
HT1621_WriteRam(&hlcd, 0, 0x0B); // Drive SEG0 according to your LCD COM/SEG mapping table
```

> Need a custom glass COM/SEG truth table or a pre-engineered **[Segment LCD Mounted Directly on PCBA + MCU Firmware](https://www.yuxiang-display.com/en/pcba-solution/)**? Send your sketch to `kevinmao@yuxiang-display.com`.

---

## 1. COM/SEG Pin Count, Duty & Optimal Bias Quick Table

Use our **[Online COM/SEG Pin & Project Estimator](https://www.yuxiang-display.com/en/segment-display/#yx-seg-calc-wrap)** or the formula below:

| Multiplex Duty | Common Pins (`N`) | Optimal Bias (`1 / (√N + 1)`) | Max Segments per 10 SEG Pins | Typical Driver IC / MCU |
| :--- | :---: | :---: | :---: | :--- |
| **Static (1/1)** | 1 COM | 1/1 Bias | 10 segments | Direct MCU GPIO / CD4056 |
| **1/2 Duty** | 2 COMs | 1/2 Bias | 20 segments | Low-pin LCD MCU (STM8L, MSP430) |
| **1/4 Duty (Standard)** | 4 COMs | **1/3 Bias** | 40 segments | **HT1621 (32×4)**, PCF8576, STM32L |
| **1/8 Duty** | 8 COMs | **1/4 Bias** | 80 segments | **HT1622 (32×8)**, HT1623, BU9796 |
| **1/16 Duty** | 16 COMs | **1/5 Bias** | 160 segments | High-density industrial LCD controllers |

Formula: `Total Pins = COM + ceil(Segments / COM)` | Full walkthrough: [Segment LCD COM/SEG Pin Count, Duty & Bias Guide](https://www.yuxiang-display.com/en/industry-dynamics/segment-lcd-com-seg-pin-count-duty-bias.html).

---

## 2. TN vs. HTN vs. STN vs. FSTN vs. VA Segment LCD Selection

| LCD Mode | Contrast Ratio | Viewing Angle | Wide Temp (-40°C ~ +85°C) | Best For |
| :--- | :--- | :--- | :---: | :--- |
| **TN** | ~5:1–10:1 | Standard (6:00 / 12:00) | Supported | Cost-sensitive indoor scales, timers, basic controls |
| **HTN** | ~10:1–15:1 | ~80°–100° | Widely used | Smart water/gas meters, thermostats, solar inverters |
| **STN** | ~15:1–25:1 | >120° | Supported | Energy meters, elevator panels, HVAC |
| **FSTN** | ~20:1–30:1 | >120°–140° | Excellent | Medical handhelds, outdoor precision instruments |
| **VA (BTN Negative)** | **>100:1** | **>160°** | Automotive grade | EV chargers, portable power stations, automotive & premium appliances |

Detailed guide: [VA vs. FSTN vs. HTN vs. TN Segment LCD Comparison](https://www.yuxiang-display.com/en/industry-dynamics/va-vs-fstn-vs-htn-vs-tn-segment-lcd-comparison.html).

---

## 3. Common Field Troubleshooting & Engineering Guides
- **Download Complete 4-Page PDF Desk Reference**: [Custom Segment LCD Design & RFQ Guide (PDF)](https://www.yuxiang-display.com/Yuxiang-Custom-Segment-LCD-Design-RFQ-Guide.pdf)
- **Ghosting / faint OFF segments?** -> [Segment LCD Ghosting & Crosstalk Troubleshooting](https://www.yuxiang-display.com/en/industry-dynamics/segment-lcd-ghosting-crosstalk-troubleshooting.html)
- **Screen turning black in hot sun (+85°C) or lagging at -40°C?** -> [Fix LCD Thermal Blackening & Cold Lag](https://www.yuxiang-display.com/en/industry-dynamics/segment-lcd-thermal-blackening-heat-cold-slow-response.html)
- **Missing segments on Zebra elastomeric strips?** -> [Fixing Missing Segments on Zebra-Strip LCDs](https://www.yuxiang-display.com/en/industry-dynamics/segment-lcd-missing-segments-zebra-elastomeric-strip-fix.html)
- **Replacing a discontinued LCD without a datasheet?** -> [How to Reverse-Engineer & Replace an Obsolete Segment LCD](https://www.yuxiang-display.com/en/industry-dynamics/reverse-engineer-replace-obsolete-custom-segment-lcd.html)
- **Designing a 10-year 1–5 µA battery meter?** -> [Ultra-Low-Power Microamp Segment LCD Design](https://www.yuxiang-display.com/en/industry-dynamics/ultra-low-power-microamp-segment-lcd-design-battery-meters.html)
- **Designing the Segment LCD + Driver PCB?** -> [Segment LCD PCBA Design (HT1621/MCU, COM/SEG Routing & ESD/EMI)](https://www.yuxiang-display.com/en/industry-dynamics/segment-lcd-driver-ic-mcu-pcb-design-emi-esd-guide.html)
- **Selecting edge-lit vs. bottom-lit LCD backlights?** -> [Custom LCD Backlight Design Guide](https://www.yuxiang-display.com/en/industry-dynamics/custom-led-backlight-design-guide-edge-lit-vs-bottom-lit.html)
- **Specifying LCD backlight brightness, uniformity & color zones?** -> [How to Specify a Custom Segment LCD Backlight (Brightness, Uniformity & Color)](https://www.yuxiang-display.com/en/industry-dynamics/custom-lcd-backlight-guide-va-segment-cog-tft-uniformity-color.html)

---

## 4. Copy-Paste Custom Segment LCD RFQ Template & Factory Benchmarks

```text
1. Glass Outline & Viewing Area (mm): [e.g., 65.0 x 38.0 mm outline, 60.0 x 30.0 mm VA]
2. LCD Mode & Polarizer: [TN / HTN / STN / FSTN / VA; Positive/Negative; Reflective/Transflective/Transmissive]
3. Viewing Direction: [6:00 / 12:00 / VA Ultra-Wide]
4. Operating Voltage & Driver IC: [e.g., 3.3V, 1/4 Duty, 1/3 Bias, HT1621 or STM32 LCD]
5. Connector Type: [Metal DIP Pins / Zebra Strip / Heat-Seal / Custom ACF FPC]
6. Operating Temperature: [0~+50°C / -20~+70°C / -30~+80°C / -40~+85°C Wide Temp]
7. Custom LCD Backlight: [None / White / Amber / Blue / Green / Multi-Zone RGB]
8. Turnkey PCBA + Firmware Needed?: [LCD Glass Only / Segment LCD Mounted on Custom PCBA + Firmware]
9. Sample & Annual Volume Forecast: [Samples qty + estimated annual volume]
```

- **Verified Factory Benchmarks** (see [Tooling Cost (NRE), MOQ & Lead Time Guide](https://www.yuxiang-display.com/en/industry-dynamics/custom-segment-lcd-tooling-cost-nre-moq-lead-time.html)):
  - **Minimum Segment LCD Glass Tooling (NRE)**: Starting from `$90 USD` (includes 2D/3D drawing confirmation & initial engineering samples; NRE credit negotiable for qualifying high-volume annual contracts)
  - **2D/3D Engineering Counter-Drawing**: `2–3 business days`
  - **Fast Sample Lead Time**: `As fast as 7 days` after drawing sign-off
  - **MOQ**: Determined by LCD glass dimensions (mother-glass sheet yield)
  - **Mass Production**: `20 days`
  - **Quality & Warranty**: IATF 16949:2016, ISO 9001:2015, ISO 14001:2015, ISO 45001, RoHS, REACH • 100% pre-shipment electrical & visual/optical inspection • **36-month factory warranty** against manufacturing and workmanship defects

---

## Русская версия (РФ и СНГ)
Подробная документация на русском языке вынесена в отдельный файл: **[README.ru.md](README.ru.md)**.

- **Официальный сайт (RU/CIS)**: https://www.yuxiang-display.ru/
- **Заказные сегментные ЖКИ (оснастка от $90, образцы от 7 дней, −40°C…+85°C)**: https://www.yuxiang-display.ru/monochrome-lcd-indicators/
- **Онлайн-калькулятор COM/SEG, Duty/Bias**: https://www.yuxiang-display.ru/monochrome-lcd-indicators/#yx-seg-calc-wrap
- **Бесплатный PDF-справочник (4 стр., RU)**: https://www.yuxiang-display.ru/Yuxiang-Custom-Segment-LCD-Design-RFQ-Guide-RU.pdf
- **Заказная LCD-подсветка (Edge-Lit, Bottom-Lit, RGB)**: https://www.yuxiang-display.ru/led-backlight/
- **Готовые решения ЖКИ + PCBA + прошивка МК**: https://www.yuxiang-display.ru/pcba-solution/
- **Инженерные руководства (RU)**:
  - [Подключение HT1621 к STM32: типовые ошибки и код](https://www.yuxiang-display.ru/technology/podklyuchenie-segmentnogo-zhki-ht1621-stm32-tipovye-oshibki.html)
  - [Морозостойкий сегментный ЖКИ −40°C для счетчиков и КИПиА](https://www.yuxiang-display.ru/technology/morozostoykiy-segmentnyy-zhki-minus-40-dlya-schetchikov-kipia.html)
  - [Реверс-инжиниринг и 1:1 аналоги ЖКИ (МЭЛТ, Интеграл и др.)](https://www.yuxiang-display.ru/technology/zamena-zakaznyh-zhki-melt-integral-analog-pod-zakaz.html)
  - [Изготовление ЖК-индикаторов в Китае: цена, оснастка и шаблон ТЗ](https://www.yuxiang-display.ru/technology/izgotovlenie-zhk-indikatorov-na-zakaz-tsena-osnastka-sroki-kitay.html)
  - [Диагностика VLCD, угла обзора и контраста ЖКИ](https://www.yuxiang-display.ru/technology/fix-dim-low-contrast-washed-out-segment-lcd-vlcd-viewing-angle.html)
  - [Стоимость оснастки, MOQ и сроки](https://www.yuxiang-display.ru/technology/custom-segment-lcd-tooling-cost-nre-moq-lead-time.html) | [Сравнение VA/FSTN/HTN/TN](https://www.yuxiang-display.ru/technology/va-vs-fstn-vs-htn-vs-tn-segment-lcd-and-troubleshooting.html)
- **Сообщества**: [Telegram @yuxiang_display_ru](https://t.me/yuxiang_display_ru) | [VK vk.ru/yuxianglcd](https://vk.ru/yuxianglcd)

---

## Official Contact
- **Company**: Shenzhen Yu Xiang Photoelectric Technology Co., Ltd. (Yuxiang Display)
- **Address**: Building 2, Egongling Century Industrial Zone, Pinghu Street, Longgang District, Shenzhen (Manufacturing facilities in Shenzhen & Fujian, China)
- **Custom Segment LCDs & Calculator**: https://www.yuxiang-display.com/en/segment-display/
- **Free Engineering PDF Guide**: https://www.yuxiang-display.com/Yuxiang-Custom-Segment-LCD-Design-RFQ-Guide.pdf
- **Custom LCD Backlights**: https://www.yuxiang-display.com/en/led-backlight/
- **Turnkey LCD + PCBA + Firmware**: https://www.yuxiang-display.com/en/pcba-solution/
- **Online RFQ**: https://www.yuxiang-display.com/en/inquiry/
- **Contact**: Kevin Mao (Sales & Technical Consultation) — `kevinmao@yuxiang-display.com` | **WhatsApp**: `+86 150 1368 2031`
