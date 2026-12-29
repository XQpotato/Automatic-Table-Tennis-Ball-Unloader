/*
  程序说明: 1.3寸OLED显示屏(SSD1306) I2C软件模拟驱动程序
  软件环境: Keil MDK-ARM / STM32 HAL库
  硬件平台: STM32G431RBT6
  移    植: 由STM32F103C8T6标准外设库例程移植而来
            仅将GPIO/RCC/延时接口替换为HAL函数，显示功能与原驱动保持一致
*/
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __OLED_H
#define __OLED_H

/* Includes ------------------------------------------------------------------*/
#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include <stdlib.h>

/* Exported types ------------------------------------------------------------*/
/* lcd.h 风格的数据类型定义，保持原OLED驱动的u8/u16/u32接口不变 */
typedef int32_t  s32;
typedef int16_t  s16;
typedef int8_t   s8;
typedef __IO uint32_t vu32;
typedef __IO uint16_t vu16;
typedef __IO uint8_t  vu8;
typedef uint32_t u32;
typedef uint16_t u16;
typedef uint8_t  u8;
typedef const uint32_t uc32;  /*!< Read Only */
typedef const uint16_t uc16;  /*!< Read Only */
typedef const uint8_t  uc8;   /*!< Read Only */

/* Exported constants --------------------------------------------------------*/
/*************** 根据实际接线修改OLED引脚 ****************/
#define OLED_SCL_PORT            GPIOA
#define OLED_SCL_PIN             GPIO_PIN_12
#define OLED_SCL_GPIO_CLK_ENABLE()  __HAL_RCC_GPIOA_CLK_ENABLE()

#define OLED_SDA_PORT            GPIOC
#define OLED_SDA_PIN             GPIO_PIN_8
#define OLED_SDA_GPIO_CLK_ENABLE()  __HAL_RCC_GPIOA_CLK_ENABLE()
/********************* END **********************/

/* 软件I2C底层操作宏：SCL/DIN */
#define OLED_SCL_Clr()  HAL_GPIO_WritePin(OLED_SCL_PORT, OLED_SCL_PIN, GPIO_PIN_RESET)
#define OLED_SCL_Set()  HAL_GPIO_WritePin(OLED_SCL_PORT, OLED_SCL_PIN, GPIO_PIN_SET)

#define OLED_SDA_Clr()  HAL_GPIO_WritePin(OLED_SDA_PORT, OLED_SDA_PIN, GPIO_PIN_RESET)
#define OLED_SDA_Set()  HAL_GPIO_WritePin(OLED_SDA_PORT, OLED_SDA_PIN, GPIO_PIN_SET)

#define OLED_CMD        0    /* 写命令 */
#define OLED_DATA       1    /* 写数据 */

/* Exported functions ------------------------------------------------------- */
/*----- High layer function -----*/
void OLED_ColorTurn(u8 i);
void OLED_DisplayTurn(u8 i);
void OLED_Refresh(void);
void OLED_Clear(void);
void OLED_DrawPoint(u8 x, u8 y, u8 t);
void OLED_DrawLine(u8 x1, u8 y1, u8 x2, u8 y2, u8 mode);
void OLED_DrawCircle(u8 x, u8 y, u8 r);
void OLED_ShowChar(u8 x, u8 y, u8 chr, u8 size1, u8 mode);
void OLED_ShowChar6x8(u8 x, u8 y, u8 chr, u8 mode);
void OLED_ShowString(u8 x, u8 y, u8 *chr, u8 size1, u8 mode);
void OLED_ShowNum(u8 x, u8 y, u32 num, u8 len, u8 size1, u8 mode);
void OLED_ShowChinese(u8 x, u8 y, u8 num, u8 size1, u8 mode);
void OLED_ScrollDisplay(u8 num, u8 space, u8 mode);
void OLED_ShowPicture(u8 x, u8 y, u8 sizex, u8 sizey, u8 BMP[], u8 mode);
void OLED_Init(void);

/*----- Medium layer function -----*/
void OLED_ClearPoint(u8 x, u8 y);
void OLED_DisPlay_On(void);
void OLED_DisPlay_Off(void);
void OLED_WR_Byte(u8 dat, u8 mode);

/*----- Low layer function -----*/
void OLED_I2C_Start(void);
void OLED_I2C_Stop(void);
void OLED_I2C_WaitAck(void);
void OLED_Send_Byte(u8 dat);

#ifdef __cplusplus
}
#endif

#endif /* __OLED_H */

/******************* (C) COPYRIGHT 2008 STMicroelectronics *****END OF FILE****/
