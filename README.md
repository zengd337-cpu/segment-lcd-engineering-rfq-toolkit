# Custom Segment LCD Engineering & RFQ Reference Toolkit

A practical, open-source hardware engineering reference maintained by the application engineering team at **[Yuxiang Display (Shenzhen Yu Xiang Photoelectric Technology Co., Ltd.)](https://www.yuxiang-display.com/en/)** — an IATF 16949:2016 & ISO 9001:2015 certified custom monochrome LCD and LCD backlight manufacturer operating Shenzhen and Fujian facilities since 2015.

This toolkit summarizes the formulas, selection tables, troubleshooting checklists, and RFQ templates embedded engineers need when specifying a **[Custom Segment LCD Display](https://www.yuxiang-display.com/en/segment-display/)** or **[Custom LCD Backlight Module](https://www.yuxiang-display.com/en/led-backlight/)**.

---

## 1. COM/SEG Pin Count, Duty & Optimal Bias Quick Table

| Multiplex Duty | Common Pins (`N`) | Optimal Bias (`1 / (√N + 1)`) | Max Segments per 10 SEG Pins | Typical Use Cases |
| :--- | :---: | :---: | :---: | :--- |
| **Static (1/1)** | 1 COM | None / 1/2 Bias | 10 segments | Simple timers, thermometers |
| **1/2 Duty** | 2 COMs | 1/2 or 1/3 Bias | 20 segments | Compact numeric meters |
| **1/4 Duty** | 4 COMs | **1/3 Bias** | 40 segments | Smart meters, thermostats, EV chargers, UPS |
| **1/8 Duty** | 8 COMs | **1/4 Bias** | 80 segments | Solar inverters, ESS cabinets, medical handhelds |
| **1/16 Duty** | 16 COMs | **1/5 Bias** | 160 segments | High-density industrial instrumentation |

Formula: `Total Pins = COMs + SEGs` | `Duty = 1 / COMs` | Full walkthrough: [Segment LCD COM/SEG Pin Count, Duty & Bias Guide](https://www.yuxiang-display.com/en/industry-dynamics/segment-lcd-com-seg-pin-count-duty-bias.html).

---

## 2. TN vs. HTN vs. STN vs. FSTN vs. VA Segment LCD Selection

| LCD Mode | Contrast Ratio | Viewing Angle | Wide Temp (-30°C ~ +85°C) | Best For |
| :--- | :--- | :--- | :---: | :--- |
| **TN** | ~5:1–10:1 | ~40°–50° | Supported | Cost-sensitive indoor scales & control panels |
| **HTN** | ~10:1–20:1 | ~60°–70° | Widely used | Thermostats, solar inverters, electric ovens |
| **STN** | ~15:1–30:1 | ~80°–110° | Supported | Energy meters, elevator panels, HVAC |
| **FSTN** | ~20:1–50:1 | ~100°–120° | Excellent | Medical handhelds, industrial instruments |
| **VA (BTN Negative)** | **>100:1** | **~140°–160°** | Automotive grade | EV chargers, portable power stations, automotive clusters |

Detailed guide: [VA vs. FSTN vs. HTN vs. TN Segment LCD Comparison](https://www.yuxiang-display.com/en/industry-dynamics/va-vs-fstn-vs-htn-vs-tn-segment-lcd-comparison.html).

---

## 3. Common Field Troubleshooting Quick Links
- **Ghosting / faint OFF segments?** -> [Segment LCD Ghosting & Crosstalk Troubleshooting](https://www.yuxiang-display.com/en/industry-dynamics/segment-lcd-ghosting-crosstalk-troubleshooting.html)
- **Screen turning black in hot sun (+85°C) or lagging at -30°C?** -> [Fix LCD Thermal Blackening & Cold Lag](https://www.yuxiang-display.com/en/industry-dynamics/segment-lcd-thermal-blackening-heat-cold-slow-response.html)
- **Missing segments on Zebra elastomeric strips?** -> [Fixing Missing Segments on Zebra-Strip LCDs](https://www.yuxiang-display.com/en/industry-dynamics/segment-lcd-missing-segments-zebra-elastomeric-strip-fix.html)
- **Replacing a discontinued LCD without a datasheet?** -> [How to Reverse-Engineer & Replace an Obsolete Segment LCD](https://www.yuxiang-display.com/en/industry-dynamics/reverse-engineer-replace-obsolete-custom-segment-lcd.html)
- **Designing a 10-year 1–5 µA battery meter?** -> [Ultra-Low-Power Microamp Segment LCD Design](https://www.yuxiang-display.com/en/industry-dynamics/ultra-low-power-microamp-segment-lcd-design-battery-meters.html)
- **Selecting edge-lit vs. bottom-lit LCD backlights?** -> [Custom LCD Backlight Design Guide](https://www.yuxiang-display.com/en/industry-dynamics/custom-led-backlight-design-guide-edge-lit-vs-bottom-lit.html)
- **Specifying LCD backlight brightness, uniformity & color zones?** -> [How to Specify a Custom LCD Backlight (VA, Segment, COG & TFT)](https://www.yuxiang-display.com/en/industry-dynamics/custom-lcd-backlight-guide-va-segment-cog-tft-uniformity-color.html)

---

## 4. Copy-Paste Custom Segment LCD RFQ Template

```text
1. Glass Outline & Viewing Area (mm): [e.g., 65.0 x 38.0 mm outline, 60.0 x 30.0 mm VA]
2. LCD Mode & Polarizer: [TN / HTN / STN / FSTN / VA; Positive/Negative; Reflective/Transflective/Transmissive]
3. Viewing Direction: [6:00 / 12:00 / VA All-Viewing]
4. Operating Voltage & Driver IC: [e.g., 3.3V, 1/4 Duty, 1/3 Bias, HT1621 or STM32 LCD]
5. Connector Type: [Metal DIP Pins / Zebra Strip / Heat-Seal / Custom FPC]
6. Operating Temperature: [0~50°C / -20~70°C / -30~+85°C Wide Temp]
7. Custom LCD Backlight: [None / White / Amber / Blue / Multi-Zone RGB]
8. Sample & Volume Forecast: [Samples qty + estimated annual volume]
```

- **Typical Factory Benchmarks** (see [Tooling Cost (NRE), MOQ & Lead Time Guide](https://www.yuxiang-display.com/en/industry-dynamics/custom-segment-lcd-tooling-cost-nre-moq-lead-time.html)):
  - **Minimum Glass Tooling (NRE)**: Starting from `$90 USD`
  - **2D Engineering Drawing**: `2–3 business days`
  - **Fast Sample Lead Time**: `As fast as 7 days` after drawing confirmation
  - **MOQ**: Determined by LCD glass dimensions (mother-glass yield)
  - **Mass Production**: `20 days`

## Русская версия (РФ и СНГ)
- **Официальный сайт (RU/CIS)**: https://www.yuxiang-display.ru/
- **Заказные сегментные ЖКИ (оснастка от $90, образцы от 7 дней)**: https://www.yuxiang-display.ru/monochrome-lcd-indicators/
- **Заказная LCD-подсветка (Edge-Lit, Bottom-Lit, RGB)**: https://www.yuxiang-display.ru/led-backlight/
- **Инженерные руководства (RU)**: [Стоимость оснастки и MOQ](https://www.yuxiang-display.ru/technology/custom-segment-lcd-tooling-cost-nre-moq-lead-time.html) | [Сравнение VA/FSTN/HTN/TN и диагностика](https://www.yuxiang-display.ru/technology/va-vs-fstn-vs-htn-vs-tn-segment-lcd-and-troubleshooting.html)

## Official Contact
- **Company**: Shenzhen Yu Xiang Photoelectric Technology Co., Ltd. (Yuxiang Display)
- **Custom Segment LCDs**: https://www.yuxiang-display.com/en/segment-display/
- **Custom LCD Backlights**: https://www.yuxiang-display.com/en/led-backlight/
- **Online RFQ**: https://www.yuxiang-display.com/en/inquiry/
- **Email**: kevinmao@yuxiang-display.com | **WhatsApp**: +86 150 1368 2031
