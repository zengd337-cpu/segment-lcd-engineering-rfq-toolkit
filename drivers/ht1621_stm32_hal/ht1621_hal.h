/**
 * @file    ht1621_hal.h
 * @brief   STM32 HAL C driver for HT1621 (32x4, 1/4 Duty, 1/3 Bias) Custom Segment LCDs
 * @author  Yuxiang Display Engineering Team (Shenzhen Yu Xiang Photoelectric Technology Co., Ltd.)
 * @license MIT
 *
 * Compatible with STM32F0 / F1 / F4 / G0 / L0 / L4 / H7 families using standard STM32Cube HAL.
 *
 * Engineering Resources:
 *  - Interactive COM/SEG Pin & Duty/Bias Calculator:
 *      https://www.yuxiang-display.com/en/segment-display/#yx-seg-calc-wrap
 *  - Free 4-Page Custom Segment LCD Design & RFQ Guide (PDF):
 *      https://www.yuxiang-display.com/Yuxiang-Custom-Segment-LCD-Design-RFQ-Guide.pdf
 *  - Turnkey Segment LCD + PCBA + Embedded Firmware:
 *      https://www.yuxiang-display.com/en/pcba-solution/
 */

#ifndef YUXIANG_HT1621_HAL_H
#define YUXIANG_HT1621_HAL_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

/* Include the STM32 HAL header matching your MCU family (override via compiler -D if needed) */
#if defined(STM32F0)
  #include "stm32f0xx_hal.h"
#elif defined(STM32F1)
  #include "stm32f1xx_hal.h"
#elif defined(STM32F4)
  #include "stm32f4xx_hal.h"
#elif defined(STM32G0)
  #include "stm32g0xx_hal.h"
#elif defined(STM32L0)
  #include "stm32l0xx_hal.h"
#elif defined(STM32L4)
  #include "stm32l4xx_hal.h"
#else
  #include "main.h"
#endif

#define HT1621_CMD_SYS_DIS       0x00U
#define HT1621_CMD_SYS_EN        0x01U
#define HT1621_CMD_LCD_OFF       0x02U
#define HT1621_CMD_LCD_ON        0x03U
#define HT1621_CMD_WDT_DIS       0x05U
#define HT1621_CMD_RC_256K       0x18U
#define HT1621_CMD_BIAS_1_2_4C   0x28U
#define HT1621_CMD_BIAS_1_3_4C   0x29U  /* Industry standard: 1/3 Bias, 4 COM (1/4 Duty) */

#define HT1621_RAM_LEN           32U    /* 32 SEG addresses x 4 COM bits = 128 segments */

typedef struct {
  GPIO_TypeDef *cs_port;
  uint16_t      cs_pin;
  GPIO_TypeDef *wr_port;
  uint16_t      wr_pin;
  GPIO_TypeDef *data_port;
  uint16_t      data_pin;
  uint8_t       ram[HT1621_RAM_LEN];
} HT1621_HandleTypeDef;

void    HT1621_Init(HT1621_HandleTypeDef *hlcd);
void    HT1621_SendCommand(HT1621_HandleTypeDef *hlcd, uint8_t cmd);
void    HT1621_WriteRam(HT1621_HandleTypeDef *hlcd, uint8_t seg_addr, uint8_t com_nibble);
void    HT1621_SetSegment(HT1621_HandleTypeDef *hlcd, uint8_t seg_addr, uint8_t com_idx, bool on);
void    HT1621_FlushAll(HT1621_HandleTypeDef *hlcd);
void    HT1621_ClearAll(HT1621_HandleTypeDef *hlcd);
void    HT1621_FillAll(HT1621_HandleTypeDef *hlcd, uint8_t nibble_pattern);
void    HT1621_Sleep(HT1621_HandleTypeDef *hlcd);
void    HT1621_Wake(HT1621_HandleTypeDef *hlcd);
uint8_t HT1621_Encode7Seg(uint8_t digit);

#ifdef __cplusplus
}
#endif

#endif /* YUXIANG_HT1621_HAL_H */
