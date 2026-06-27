/*
 * Copyright (c) 2023, Texas Instruments Incorporated - http://www.ti.com
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 *  ============ ti_msp_dl_config.h =============
 *  Configured MSPM0 DriverLib module declarations
 *
 *  DO NOT EDIT - This file is generated for the MSPM0G350X
 *  by the SysConfig tool.
 */
#ifndef ti_msp_dl_config_h
#define ti_msp_dl_config_h

#define CONFIG_MSPM0G350X
#define CONFIG_MSPM0G3507

#if defined(__ti_version__) || defined(__TI_COMPILER_VERSION__)
#define SYSCONFIG_WEAK __attribute__((weak))
#elif defined(__IAR_SYSTEMS_ICC__)
#define SYSCONFIG_WEAK __weak
#elif defined(__GNUC__)
#define SYSCONFIG_WEAK __attribute__((weak))
#endif

#include <ti/devices/msp/msp.h>
#include <ti/driverlib/driverlib.h>
#include <ti/driverlib/m0p/dl_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 *  ======== SYSCFG_DL_init ========
 *  Perform all required MSP DL initialization
 *
 *  This function should be called once at a point before any use of
 *  MSP DL.
 */


/* clang-format off */

#define POWER_STARTUP_DELAY                                                (16)



#define CPUCLK_FREQ                                                     70000000



/* Defines for BACKLIGHT_CONTROL */
#define BACKLIGHT_CONTROL_INST                                             TIMA1
#define BACKLIGHT_CONTROL_INST_IRQHandler                        TIMA1_IRQHandler
#define BACKLIGHT_CONTROL_INST_INT_IRQN                         (TIMA1_INT_IRQn)
#define BACKLIGHT_CONTROL_INST_CLK_FREQ                                  8750000
/* GPIO defines for channel 1 */
#define GPIO_BACKLIGHT_CONTROL_C1_PORT                                     GPIOB
#define GPIO_BACKLIGHT_CONTROL_C1_PIN                             DL_GPIO_PIN_18
#define GPIO_BACKLIGHT_CONTROL_C1_IOMUX                          (IOMUX_PINCM44)
#define GPIO_BACKLIGHT_CONTROL_C1_IOMUX_FUNC             IOMUX_PINCM44_PF_TIMA1_CCP1
#define GPIO_BACKLIGHT_CONTROL_C1_IDX                        DL_TIMER_CC_1_INDEX



/* Defines for one_sec_timer */
#define one_sec_timer_INST                                               (TIMA0)
#define one_sec_timer_INST_IRQHandler                           TIMA0_IRQHandler
#define one_sec_timer_INST_INT_IRQN                             (TIMA0_INT_IRQn)
#define one_sec_timer_INST_LOAD_VALUE                                    (8191U)
/* Defines for READ_TOUCH_TIMER */
#define READ_TOUCH_TIMER_INST                                            (TIMG7)
#define READ_TOUCH_TIMER_INST_IRQHandler                        TIMG7_IRQHandler
#define READ_TOUCH_TIMER_INST_INT_IRQN                          (TIMG7_INT_IRQn)
#define READ_TOUCH_TIMER_INST_LOAD_VALUE                                 (3499U)



/* Defines for Putty_uart */
#define Putty_uart_INST                                                    UART0
#define Putty_uart_INST_FREQUENCY                                        4000000
#define Putty_uart_INST_IRQHandler                              UART0_IRQHandler
#define Putty_uart_INST_INT_IRQN                                  UART0_INT_IRQn
#define GPIO_Putty_uart_RX_PORT                                            GPIOA
#define GPIO_Putty_uart_TX_PORT                                            GPIOA
#define GPIO_Putty_uart_RX_PIN                                    DL_GPIO_PIN_31
#define GPIO_Putty_uart_TX_PIN                                    DL_GPIO_PIN_28
#define GPIO_Putty_uart_IOMUX_RX                                  (IOMUX_PINCM6)
#define GPIO_Putty_uart_IOMUX_TX                                  (IOMUX_PINCM3)
#define GPIO_Putty_uart_IOMUX_RX_FUNC                   IOMUX_PINCM6_PF_UART0_RX
#define GPIO_Putty_uart_IOMUX_TX_FUNC                   IOMUX_PINCM3_PF_UART0_TX
#define Putty_uart_BAUD_RATE                                              (9600)
#define Putty_uart_IBRD_4_MHZ_9600_BAUD                                     (26)
#define Putty_uart_FBRD_4_MHZ_9600_BAUD                                      (3)




/* Defines for SPI_LCD */
#define SPI_LCD_INST                                                       SPI0
#define SPI_LCD_INST_IRQHandler                                 SPI0_IRQHandler
#define SPI_LCD_INST_INT_IRQN                                     SPI0_INT_IRQn
#define GPIO_SPI_LCD_PICO_PORT                                            GPIOA
#define GPIO_SPI_LCD_PICO_PIN                                    DL_GPIO_PIN_14
#define GPIO_SPI_LCD_IOMUX_PICO                                 (IOMUX_PINCM36)
#define GPIO_SPI_LCD_IOMUX_PICO_FUNC                 IOMUX_PINCM36_PF_SPI0_PICO
/* GPIO configuration for SPI_LCD */
#define GPIO_SPI_LCD_SCLK_PORT                                            GPIOA
#define GPIO_SPI_LCD_SCLK_PIN                                    DL_GPIO_PIN_12
#define GPIO_SPI_LCD_IOMUX_SCLK                                 (IOMUX_PINCM34)
#define GPIO_SPI_LCD_IOMUX_SCLK_FUNC                 IOMUX_PINCM34_PF_SPI0_SCLK
/* Defines for SPI_TOUCH */
#define SPI_TOUCH_INST                                                     SPI1
#define SPI_TOUCH_INST_IRQHandler                               SPI1_IRQHandler
#define SPI_TOUCH_INST_INT_IRQN                                   SPI1_INT_IRQn
#define GPIO_SPI_TOUCH_PICO_PORT                                          GPIOB
#define GPIO_SPI_TOUCH_PICO_PIN                                   DL_GPIO_PIN_8
#define GPIO_SPI_TOUCH_IOMUX_PICO                               (IOMUX_PINCM25)
#define GPIO_SPI_TOUCH_IOMUX_PICO_FUNC               IOMUX_PINCM25_PF_SPI1_PICO
#define GPIO_SPI_TOUCH_POCI_PORT                                          GPIOB
#define GPIO_SPI_TOUCH_POCI_PIN                                   DL_GPIO_PIN_7
#define GPIO_SPI_TOUCH_IOMUX_POCI                               (IOMUX_PINCM24)
#define GPIO_SPI_TOUCH_IOMUX_POCI_FUNC               IOMUX_PINCM24_PF_SPI1_POCI
/* GPIO configuration for SPI_TOUCH */
#define GPIO_SPI_TOUCH_SCLK_PORT                                          GPIOA
#define GPIO_SPI_TOUCH_SCLK_PIN                                  DL_GPIO_PIN_17
#define GPIO_SPI_TOUCH_IOMUX_SCLK                               (IOMUX_PINCM39)
#define GPIO_SPI_TOUCH_IOMUX_SCLK_FUNC               IOMUX_PINCM39_PF_SPI1_SCLK



/* Defines for ADC12_0 */
#define ADC12_0_INST                                                        ADC0
#define ADC12_0_INST_IRQHandler                                  ADC0_IRQHandler
#define ADC12_0_INST_INT_IRQN                                    (ADC0_INT_IRQn)
#define ADC12_0_ADCMEM_0                                      DL_ADC12_MEM_IDX_0
#define ADC12_0_ADCMEM_0_REF                     DL_ADC12_REFERENCE_VOLTAGE_VDDA
#define ADC12_0_ADCMEM_0_REF_VOLTAGE_V                                       3.3
#define GPIO_ADC12_0_C0_PORT                                               GPIOA
#define GPIO_ADC12_0_C0_PIN                                       DL_GPIO_PIN_27
#define GPIO_ADC12_0_IOMUX_C0                                    (IOMUX_PINCM60)
#define GPIO_ADC12_0_IOMUX_C0_FUNC                (IOMUX_PINCM60_PF_UNCONNECTED)



/* Port definition for Pin Group GPIO_Touch_IRQ_PORT */
#define GPIO_Touch_IRQ_PORT_PORT                                         (GPIOB)

/* Defines for GPIO_Touch_IRQ_PIN: GPIOB.12 with pinCMx 29 on package pin 64 */
// groups represented: ["Input_Pin_port","GPIO_Touch_IRQ_PORT"]
// pins affected: ["utility_state","GPIO_Touch_IRQ_PIN"]
#define GPIO_MULTIPLE_GPIOB_INT_IRQN                            (GPIOB_INT_IRQn)
#define GPIO_MULTIPLE_GPIOB_INT_IIDX            (DL_INTERRUPT_GROUP1_IIDX_GPIOB)
#define GPIO_Touch_IRQ_PORT_GPIO_Touch_IRQ_PIN_IIDX         (DL_GPIO_IIDX_DIO12)
#define GPIO_Touch_IRQ_PORT_GPIO_Touch_IRQ_PIN_PIN              (DL_GPIO_PIN_12)
#define GPIO_Touch_IRQ_PORT_GPIO_Touch_IRQ_PIN_IOMUX             (IOMUX_PINCM29)
/* Port definition for Pin Group GPIO_RS_485_GRP */
#define GPIO_RS_485_GRP_PORT                                             (GPIOA)

/* Defines for DE_RE: GPIOA.15 with pinCMx 37 on package pin 8 */
#define GPIO_RS_485_GRP_DE_RE_PIN                               (DL_GPIO_PIN_15)
#define GPIO_RS_485_GRP_DE_RE_IOMUX                              (IOMUX_PINCM37)
/* Port definition for Pin Group GPIO_test_LEDs */
#define GPIO_test_LEDs_PORT                                              (GPIOB)

/* Defines for My_Pin1_Blue: GPIOB.22 with pinCMx 50 on package pin 21 */
#define GPIO_test_LEDs_My_Pin1_Blue_PIN                         (DL_GPIO_PIN_22)
#define GPIO_test_LEDs_My_Pin1_Blue_IOMUX                        (IOMUX_PINCM50)
/* Defines for My_pin2_Red: GPIOB.26 with pinCMx 57 on package pin 28 */
#define GPIO_test_LEDs_My_pin2_Red_PIN                          (DL_GPIO_PIN_26)
#define GPIO_test_LEDs_My_pin2_Red_IOMUX                         (IOMUX_PINCM57)
/* Defines for My_pin2_Green: GPIOB.27 with pinCMx 58 on package pin 29 */
#define GPIO_test_LEDs_My_pin2_Green_PIN                        (DL_GPIO_PIN_27)
#define GPIO_test_LEDs_My_pin2_Green_IOMUX                       (IOMUX_PINCM58)
/* Port definition for Pin Group GPIO_CONTROL_PORT */
#define GPIO_CONTROL_PORT_PORT                                           (GPIOA)

/* Defines for LCD_CS: GPIOA.26 with pinCMx 59 on package pin 30 */
#define GPIO_CONTROL_PORT_LCD_CS_PIN                            (DL_GPIO_PIN_26)
#define GPIO_CONTROL_PORT_LCD_CS_IOMUX                           (IOMUX_PINCM59)
/* Defines for LCD_RST: GPIOA.24 with pinCMx 54 on package pin 25 */
#define GPIO_CONTROL_PORT_LCD_RST_PIN                           (DL_GPIO_PIN_24)
#define GPIO_CONTROL_PORT_LCD_RST_IOMUX                          (IOMUX_PINCM54)
/* Defines for LCD_D_C: GPIOA.25 with pinCMx 55 on package pin 26 */
#define GPIO_CONTROL_PORT_LCD_D_C_PIN                           (DL_GPIO_PIN_25)
#define GPIO_CONTROL_PORT_LCD_D_C_IOMUX                          (IOMUX_PINCM55)
/* Defines for TOUCH_CS: GPIOA.22 with pinCMx 47 on package pin 18 */
#define GPIO_CONTROL_PORT_TOUCH_CS_PIN                          (DL_GPIO_PIN_22)
#define GPIO_CONTROL_PORT_TOUCH_CS_IOMUX                         (IOMUX_PINCM47)
/* Defines for lp_ctrl_relay: GPIOB.13 with pinCMx 30 on package pin 1 */
#define Control_port_lp_ctrl_relay_PORT                                  (GPIOB)
#define Control_port_lp_ctrl_relay_PIN                          (DL_GPIO_PIN_13)
#define Control_port_lp_ctrl_relay_IOMUX                         (IOMUX_PINCM30)
/* Defines for ac_ctrl_relay: GPIOA.11 with pinCMx 22 on package pin 57 */
#define Control_port_ac_ctrl_relay_PORT                                  (GPIOA)
#define Control_port_ac_ctrl_relay_PIN                          (DL_GPIO_PIN_11)
#define Control_port_ac_ctrl_relay_IOMUX                         (IOMUX_PINCM22)
/* Defines for ref_ctrl_relay: GPIOB.15 with pinCMx 32 on package pin 3 */
#define Control_port_ref_ctrl_relay_PORT                                 (GPIOB)
#define Control_port_ref_ctrl_relay_PIN                         (DL_GPIO_PIN_15)
#define Control_port_ref_ctrl_relay_IOMUX                        (IOMUX_PINCM32)
/* Defines for fan_ctrl_relay: GPIOA.8 with pinCMx 19 on package pin 54 */
#define Control_port_fan_ctrl_relay_PORT                                 (GPIOA)
#define Control_port_fan_ctrl_relay_PIN                          (DL_GPIO_PIN_8)
#define Control_port_fan_ctrl_relay_IOMUX                        (IOMUX_PINCM19)
/* Defines for wifi_ctrl: GPIOB.3 with pinCMx 16 on package pin 51 */
#define Control_port_wifi_ctrl_PORT                                      (GPIOB)
#define Control_port_wifi_ctrl_PIN                               (DL_GPIO_PIN_3)
#define Control_port_wifi_ctrl_IOMUX                             (IOMUX_PINCM16)
/* Defines for lp_state: GPIOA.18 with pinCMx 40 on package pin 11 */
#define Input_Pin_port_lp_state_PORT                                     (GPIOA)
#define Input_Pin_port_lp_state_PIN                             (DL_GPIO_PIN_18)
#define Input_Pin_port_lp_state_IOMUX                            (IOMUX_PINCM40)
/* Defines for utility_state: GPIOB.24 with pinCMx 52 on package pin 23 */
#define Input_Pin_port_utility_state_PORT                                (GPIOB)
#define Input_Pin_port_utility_state_IIDX                   (DL_GPIO_IIDX_DIO24)
#define Input_Pin_port_utility_state_PIN                        (DL_GPIO_PIN_24)
#define Input_Pin_port_utility_state_IOMUX                       (IOMUX_PINCM52)
/* Defines for ac_state: GPIOB.9 with pinCMx 26 on package pin 61 */
#define Input_Pin_port_ac_state_PORT                                     (GPIOB)
#define Input_Pin_port_ac_state_PIN                              (DL_GPIO_PIN_9)
#define Input_Pin_port_ac_state_IOMUX                            (IOMUX_PINCM26)
/* Defines for ref_state: GPIOB.19 with pinCMx 45 on package pin 16 */
#define Input_Pin_port_ref_state_PORT                                    (GPIOB)
#define Input_Pin_port_ref_state_PIN                            (DL_GPIO_PIN_19)
#define Input_Pin_port_ref_state_IOMUX                           (IOMUX_PINCM45)
/* Defines for fan_state: GPIOB.16 with pinCMx 33 on package pin 4 */
#define Input_Pin_port_fan_state_PORT                                    (GPIOB)
#define Input_Pin_port_fan_state_PIN                            (DL_GPIO_PIN_16)
#define Input_Pin_port_fan_state_IOMUX                           (IOMUX_PINCM33)


/* clang-format on */

void SYSCFG_DL_init(void);
void SYSCFG_DL_initPower(void);
void SYSCFG_DL_GPIO_init(void);
void SYSCFG_DL_SYSCTL_init(void);
void SYSCFG_DL_BACKLIGHT_CONTROL_init(void);
void SYSCFG_DL_one_sec_timer_init(void);
void SYSCFG_DL_READ_TOUCH_TIMER_init(void);
void SYSCFG_DL_Putty_uart_init(void);
void SYSCFG_DL_SPI_LCD_init(void);
void SYSCFG_DL_SPI_TOUCH_init(void);
void SYSCFG_DL_ADC12_0_init(void);


bool SYSCFG_DL_saveConfiguration(void);
bool SYSCFG_DL_restoreConfiguration(void);

#ifdef __cplusplus
}
#endif

#endif /* ti_msp_dl_config_h */
