/**
 * @file    ht1621_hal.c
 * @brief   STM32 HAL C driver implementation for HT1621 (32x4) Custom Segment LCDs
 * @author  Yuxiang Display Engineering Team (https://www.yuxiang-display.com/en/segment-display/)
 * @license MIT
 */

#include "ht1621_hal.h"

/* Conservative software microsecond delay (~3-5 us across 16-168 MHz STM32 clocks).
 * Replace with DWT cycle counter or hardware timer if tighter timing is required. */
static void ht1621_delay_us(volatile uint32_t us) {
  volatile uint32_t loops = us * (SystemCoreClock / 4000000U + 1U);
  while (loops--) {
    __NOP();
  }
}

static inline void ht1621_pulse_wr(HT1621_HandleTypeDef *hlcd) {
  HAL_GPIO_WritePin(hlcd->wr_port, hlcd->wr_pin, GPIO_PIN_RESET);
  ht1621_delay_us(4U);
  HAL_GPIO_WritePin(hlcd->wr_port, hlcd->wr_pin, GPIO_PIN_SET);
  ht1621_delay_us(4U);
}

static void ht1621_write_bits_msb(HT1621_HandleTypeDef *hlcd, uint16_t data, uint8_t count) {
  for (int8_t i = (int8_t)count - 1; i >= 0; --i) {
    GPIO_PinState bit = ((data >> i) & 0x01U) ? GPIO_PIN_SET : GPIO_PIN_RESET;
    HAL_GPIO_WritePin(hlcd->data_port, hlcd->data_pin, bit);
    ht1621_pulse_wr(hlcd);
  }
}

static void ht1621_write_bits_lsb(HT1621_HandleTypeDef *hlcd, uint8_t data, uint8_t count) {
  for (uint8_t i = 0; i < count; ++i) {
    GPIO_PinState bit = ((data >> i) & 0x01U) ? GPIO_PIN_SET : GPIO_PIN_RESET;
    HAL_GPIO_WritePin(hlcd->data_port, hlcd->data_pin, bit);
    ht1621_pulse_wr(hlcd);
  }
}

void HT1621_Init(HT1621_HandleTypeDef *hlcd) {
  HAL_GPIO_WritePin(hlcd->cs_port,   hlcd->cs_pin,   GPIO_PIN_SET);
  HAL_GPIO_WritePin(hlcd->wr_port,   hlcd->wr_pin,   GPIO_PIN_SET);
  HAL_GPIO_WritePin(hlcd->data_port, hlcd->data_pin, GPIO_PIN_SET);
  HAL_Delay(10U);

  HT1621_SendCommand(hlcd, HT1621_CMD_SYS_EN);
  HT1621_SendCommand(hlcd, HT1621_CMD_RC_256K);
  HT1621_SendCommand(hlcd, HT1621_CMD_BIAS_1_3_4C);
  HT1621_SendCommand(hlcd, HT1621_CMD_WDT_DIS);
  HT1621_SendCommand(hlcd, HT1621_CMD_LCD_ON);
  HT1621_ClearAll(hlcd);
}

void HT1621_SendCommand(HT1621_HandleTypeDef *hlcd, uint8_t cmd) {
  HAL_GPIO_WritePin(hlcd->cs_port, hlcd->cs_pin, GPIO_PIN_RESET);
  ht1621_write_bits_msb(hlcd, 0x04U, 3U); /* Command mode ID: 100 */
  ht1621_write_bits_msb(hlcd, cmd,   8U); /* 8-bit command code   */
  ht1621_write_bits_msb(hlcd, 0x00U, 1U); /* Trailing X bit       */
  HAL_GPIO_WritePin(hlcd->cs_port, hlcd->cs_pin, GPIO_PIN_SET);
}

void HT1621_WriteRam(HT1621_HandleTypeDef *hlcd, uint8_t seg_addr, uint8_t com_nibble) {
  if (seg_addr >= HT1621_RAM_LEN) return;
  com_nibble &= 0x0FU;
  hlcd->ram[seg_addr] = com_nibble;

  HAL_GPIO_WritePin(hlcd->cs_port, hlcd->cs_pin, GPIO_PIN_RESET);
  ht1621_write_bits_msb(hlcd, 0x05U,      3U); /* WRITE mode ID: 101 */
  ht1621_write_bits_msb(hlcd, seg_addr,   6U); /* 6-bit SEG address  */
  ht1621_write_bits_lsb(hlcd, com_nibble, 4U); /* 4-bit COM0..COM3   */
  HAL_GPIO_WritePin(hlcd->cs_port, hlcd->cs_pin, GPIO_PIN_SET);
}

void HT1621_SetSegment(HT1621_HandleTypeDef *hlcd, uint8_t seg_addr, uint8_t com_idx, bool on) {
  if (seg_addr >= HT1621_RAM_LEN || com_idx > 3U) return;
  uint8_t v = hlcd->ram[seg_addr];
  if (on) v |= (uint8_t)(1U << com_idx);
  else    v &= (uint8_t)~(1U << com_idx);
  HT1621_WriteRam(hlcd, seg_addr, v);
}

void HT1621_FlushAll(HT1621_HandleTypeDef *hlcd) {
  HAL_GPIO_WritePin(hlcd->cs_port, hlcd->cs_pin, GPIO_PIN_RESET);
  ht1621_write_bits_msb(hlcd, 0x05U, 3U);
  ht1621_write_bits_msb(hlcd, 0x00U, 6U);
  for (uint8_t i = 0; i < HT1621_RAM_LEN; ++i) {
    ht1621_write_bits_lsb(hlcd, hlcd->ram[i] & 0x0FU, 4U);
  }
  HAL_GPIO_WritePin(hlcd->cs_port, hlcd->cs_pin, GPIO_PIN_SET);
}

void HT1621_ClearAll(HT1621_HandleTypeDef *hlcd) {
  HT1621_FillAll(hlcd, 0x00U);
}

void HT1621_FillAll(HT1621_HandleTypeDef *hlcd, uint8_t nibble_pattern) {
  nibble_pattern &= 0x0FU;
  for (uint8_t i = 0; i < HT1621_RAM_LEN; ++i) {
    hlcd->ram[i] = nibble_pattern;
  }
  HT1621_FlushAll(hlcd);
}

void HT1621_Sleep(HT1621_HandleTypeDef *hlcd) {
  HT1621_SendCommand(hlcd, HT1621_CMD_LCD_OFF);
  HT1621_SendCommand(hlcd, HT1621_CMD_SYS_DIS);
}

void HT1621_Wake(HT1621_HandleTypeDef *hlcd) {
  HT1621_SendCommand(hlcd, HT1621_CMD_SYS_EN);
  HT1621_SendCommand(hlcd, HT1621_CMD_LCD_ON);
}

uint8_t HT1621_Encode7Seg(uint8_t digit) {
  static const uint8_t lut[16] = {
    0x3FU, 0x06U, 0x5BU, 0x4FU, 0x66U, 0x6DU, 0x7DU, 0x07U,
    0x7FU, 0x6FU, 0x77U, 0x7CU, 0x39U, 0x5EU, 0x79U, 0x71U
  };
  return (digit < 16U) ? lut[digit] : 0x00U;
}
