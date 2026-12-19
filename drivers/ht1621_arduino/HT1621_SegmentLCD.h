/**
 * @file    HT1621_SegmentLCD.h
 * @brief   Lightweight, zero-dependency Arduino C++ driver for HT1621 (32x4) Segment LCDs
 * @author  Yuxiang Display Engineering Team (Shenzhen Yu Xiang Photoelectric Technology Co., Ltd.)
 * @license MIT
 *
 * Supports custom monochrome TN / HTN / STN / FSTN / VA Negative Segment LCD panels
 * configured for 1/4 Duty, 1/3 Bias (up to 128 segments via 32 SEG x 4 COM).
 *
 * Engineering Resources:
 *  - Interactive COM/SEG Pin & Duty/Bias Calculator:
 *      https://www.yuxiang-display.com/en/segment-display/#yx-seg-calc-wrap
 *  - Free 4-Page Custom Segment LCD Design & RFQ Guide (PDF):
 *      https://www.yuxiang-display.com/Yuxiang-Custom-Segment-LCD-Design-RFQ-Guide.pdf
 *  - Turnkey Segment LCD + PCBA + Firmware:
 *      https://www.yuxiang-display.com/en/pcba-solution/
 *  - Technical Support: Kevin Mao <kevinmao@yuxiang-display.com>
 */

#ifndef YUXIANG_HT1621_SEGMENT_LCD_H
#define YUXIANG_HT1621_SEGMENT_LCD_H

#include <Arduino.h>
#include <stdint.h>

class HT1621_SegmentLCD {
public:
  // Standard HT1621 8-bit command codes (sent after 3-bit command ID 0b100)
  static constexpr uint8_t CMD_SYS_DIS      = 0x00; // Turn off system oscillator & LCD bias gen
  static constexpr uint8_t CMD_SYS_EN       = 0x01; // Enable system oscillator
  static constexpr uint8_t CMD_LCD_OFF      = 0x02; // Turn off LCD bias generator
  static constexpr uint8_t CMD_LCD_ON       = 0x03; // Turn on LCD bias generator
  static constexpr uint8_t CMD_RC_256K      = 0x18; // Internal 256 kHz RC oscillator
  static constexpr uint8_t CMD_BIAS_1_2_2C  = 0x20; // 1/2 bias, 2 commons
  static constexpr uint8_t CMD_BIAS_1_2_3C  = 0x24; // 1/2 bias, 3 commons
  static constexpr uint8_t CMD_BIAS_1_2_4C  = 0x28; // 1/2 bias, 4 commons
  static constexpr uint8_t CMD_BIAS_1_3_2C  = 0x21; // 1/3 bias, 2 commons
  static constexpr uint8_t CMD_BIAS_1_3_3C  = 0x25; // 1/3 bias, 3 commons
  static constexpr uint8_t CMD_BIAS_1_3_4C  = 0x29; // 1/3 bias, 4 commons (Industry Standard)
  static constexpr uint8_t CMD_WDT_DIS      = 0x05; // Disable watchdog timer output

  static constexpr uint8_t RAM_SIZE         = 32;   // 32 SEG addresses (4 bits per address = 128 segs)

  HT1621_SegmentLCD(uint8_t csPin, uint8_t wrPin, uint8_t dataPin, uint8_t backlightPin = 255)
    : _cs(csPin), _wr(wrPin), _data(dataPin), _bl(backlightPin) {
    for (uint8_t i = 0; i < RAM_SIZE; ++i) _ram[i] = 0;
  }

  /**
   * @brief Initialize GPIO pins and configure HT1621 (default: 1/3 Bias, 4 COM).
   */
  void begin(uint8_t biasComCmd = CMD_BIAS_1_3_4C) {
    pinMode(_cs, OUTPUT);
    pinMode(_wr, OUTPUT);
    pinMode(_data, OUTPUT);
    digitalWrite(_cs, HIGH);
    digitalWrite(_wr, HIGH);
    digitalWrite(_data, HIGH);

    if (_bl != 255) {
      pinMode(_bl, OUTPUT);
      digitalWrite(_bl, HIGH);
    }

    delay(10);
    sendCommand(CMD_SYS_EN);
    sendCommand(CMD_RC_256K);
    sendCommand(biasComCmd);
    sendCommand(CMD_WDT_DIS);
    sendCommand(CMD_LCD_ON);
    clearAll();
  }

  /**
   * @brief Send a single HT1621 configuration command.
   */
  void sendCommand(uint8_t cmd) {
    digitalWrite(_cs, LOW);
    writeBitsMSB(0b100, 3);  // Command mode ID
    writeBitsMSB(cmd, 8);    // 8-bit command
    writeBitsMSB(0, 1);      // Don't-care bit
    digitalWrite(_cs, HIGH);
  }

  /**
   * @brief Write 4-bit COM data (COM0=bit0 .. COM3=bit3) to a SEG address (0..31).
   */
  void writeRam(uint8_t segAddr, uint8_t comNibble) {
    if (segAddr >= RAM_SIZE) return;
    comNibble &= 0x0F;
    _ram[segAddr] = comNibble;

    digitalWrite(_cs, LOW);
    writeBitsMSB(0b101, 3);       // WRITE mode ID
    writeBitsMSB(segAddr, 6);     // 6-bit SEG RAM address (A5..A0)
    writeBitsLSB(comNibble, 4);   // 4-bit COM data (D0=COM0 .. D3=COM3)
    digitalWrite(_cs, HIGH);
  }

  /**
   * @brief Set or clear a single segment pixel by (segAddr: 0..31, comIdx: 0..3).
   */
  void setSegment(uint8_t segAddr, uint8_t comIdx, bool on) {
    if (segAddr >= RAM_SIZE || comIdx > 3) return;
    uint8_t val = _ram[segAddr];
    if (on) val |= (1U << comIdx);
    else    val &= ~(1U << comIdx);
    writeRam(segAddr, val);
  }

  /**
   * @brief Flush the entire 32-nibble local shadow buffer in one successive write burst.
   */
  void flushAll() {
    digitalWrite(_cs, LOW);
    writeBitsMSB(0b101, 3);
    writeBitsMSB(0, 6);
    for (uint8_t i = 0; i < RAM_SIZE; ++i) {
      writeBitsLSB(_ram[i] & 0x0F, 4);
    }
    digitalWrite(_cs, HIGH);
  }

  /**
   * @brief Clear all 128 segments.
   */
  void clearAll() {
    for (uint8_t i = 0; i < RAM_SIZE; ++i) _ram[i] = 0x00;
    flushAll();
  }

  /**
   * @brief Illuminate all 128 segments (optical & pinout verification test).
   */
  void testAllOn() {
    for (uint8_t i = 0; i < RAM_SIZE; ++i) _ram[i] = 0x0F;
    flushAll();
  }

  /**
   * @brief Enter ultra-low-power sleep (disables LCD bias & oscillator).
   */
  void sleep() {
    sendCommand(CMD_LCD_OFF);
    sendCommand(CMD_SYS_DIS);
    if (_bl != 255) digitalWrite(_bl, LOW);
  }

  /**
   * @brief Wake from sleep mode.
   */
  void wake() {
    sendCommand(CMD_SYS_EN);
    sendCommand(CMD_LCD_ON);
    if (_bl != 255) digitalWrite(_bl, HIGH);
  }

  /**
   * @brief Control optional LED backlight pin (if configured in constructor).
   */
  void setBacklight(bool on) {
    if (_bl != 255) digitalWrite(_bl, on ? HIGH : LOW);
  }

  /**
   * @brief Standard 7-segment font lookup (bits: 0=A, 1=B, 2=C, 3=D, 4=E, 5=F, 6=G).
   *        Remap bits to match your custom segment LCD glass truth table.
   */
  static uint8_t encodeDigit7Seg(uint8_t digit) {
    static const uint8_t LUT[16] = {
      0x3F, // 0
      0x06, // 1
      0x5B, // 2
      0x4F, // 3
      0x66, // 4
      0x6D, // 5
      0x7D, // 6
      0x07, // 7
      0x7F, // 8
      0x6F, // 9
      0x77, // A
      0x7C, // b
      0x39, // C
      0x5E, // d
      0x79, // E
      0x71  // F
    };
    return (digit < 16) ? LUT[digit] : 0x00;
  }

private:
  uint8_t _cs, _wr, _data, _bl;
  uint8_t _ram[RAM_SIZE];

  inline void pulseWr() {
    digitalWrite(_wr, LOW);
    delayMicroseconds(4);
    digitalWrite(_wr, HIGH);
    delayMicroseconds(4);
  }

  void writeBitsMSB(uint16_t data, uint8_t bitCount) {
    for (int8_t i = bitCount - 1; i >= 0; --i) {
      digitalWrite(_data, (data & (1U << i)) ? HIGH : LOW);
      pulseWr();
    }
  }

  void writeBitsLSB(uint8_t data, uint8_t bitCount) {
    for (uint8_t i = 0; i < bitCount; ++i) {
      digitalWrite(_data, (data & (1U << i)) ? HIGH : LOW);
      pulseWr();
    }
  }
};

#endif // YUXIANG_HT1621_SEGMENT_LCD_H
