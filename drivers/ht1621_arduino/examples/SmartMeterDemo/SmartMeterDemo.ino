/**
 * @file    SmartMeterDemo.ino
 * @brief   Example Arduino sketch for a 6-digit Custom Segment LCD driven by HT1621 (1/4 Duty, 1/3 Bias)
 * @author  Yuxiang Display Engineering Team (https://www.yuxiang-display.com/en/segment-display/)
 *
 * Wiring (Arduino Uno / Nano / Mega / ESP32):
 *   CS   -> D10
 *   WR   -> D11
 *   DATA -> D12
 *   BL   -> D9 (optional custom LED backlight control)
 *   VDD  -> 3.3V or 5.0V (match your custom LCD V_LCD specification)
 *   GND  -> GND
 *
 * Calculate your custom glass COM/SEG pins & Duty/Bias online:
 *   https://www.yuxiang-display.com/en/segment-display/#yx-seg-calc-wrap
 */

#include "../../HT1621_SegmentLCD.h"

constexpr uint8_t PIN_CS   = 10;
constexpr uint8_t PIN_WR   = 11;
constexpr uint8_t PIN_DATA = 12;
constexpr uint8_t PIN_BL   = 9;

HT1621_SegmentLCD lcd(PIN_CS, PIN_WR, PIN_DATA, PIN_BL);

/**
 * Example mapping for a typical 1/4 Duty (4 COM) 7-segment digit occupying 2 consecutive SEG pins:
 *   SEG_even: COM0=A, COM1=B, COM2=C, COM3=DP
 *   SEG_odd:  COM0=F, COM1=G, COM2=E, COM3=D
 * Adjust bit order according to the COM/SEG truth table in your Yuxiang Display 2D engineering drawing.
 */
void writeCustomDigit(uint8_t digitIndex, uint8_t value, bool decimalPoint) {
  uint8_t mask = HT1621_SegmentLCD::encodeDigit7Seg(value);
  uint8_t a = (mask >> 0) & 1;
  uint8_t b = (mask >> 1) & 1;
  uint8_t c = (mask >> 2) & 1;
  uint8_t d = (mask >> 3) & 1;
  uint8_t e = (mask >> 4) & 1;
  uint8_t f = (mask >> 5) & 1;
  uint8_t g = (mask >> 6) & 1;

  uint8_t segEven = digitIndex * 2;
  uint8_t segOdd  = segEven + 1;

  uint8_t nibEven = (a << 0) | (b << 1) | (c << 2) | ((decimalPoint ? 1 : 0) << 3);
  uint8_t nibOdd  = (f << 0) | (g << 1) | (e << 2) | (d << 3);

  lcd.writeRam(segEven, nibEven);
  lcd.writeRam(segOdd, nibOdd);
}

void setup() {
  lcd.begin(HT1621_SegmentLCD::CMD_BIAS_1_3_4C);

  // 1. Power-on self-test: turn on every segment for visual verification
  lcd.testAllOn();
  delay(1000);
  lcd.clearAll();
}

void loop() {
  static uint32_t counter = 123450;

  // Display 6-digit reading (e.g., 1234.50 kWh)
  uint32_t tmp = counter;
  for (int8_t pos = 5; pos >= 0; --pos) {
    uint8_t digit = tmp % 10;
    tmp /= 10;
    bool showDot = (pos == 3); // Decimal point after 4th digit
    writeCustomDigit(pos, digit, showDot);
  }

  // Toggle an example custom status icon on SEG12, COM0 (e.g., communication indicator)
  lcd.setSegment(12, 0, (counter % 2) == 0);

  counter++;
  delay(500);
}
