/*
 * Copyright (c) 2023, Texas Instruments Incorporated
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
 *  ============ ti_msp_dl_config.c =============
 *  Configured MSPM0 DriverLib module definitions
 *
 *  DO NOT EDIT - This file is generated for the MSPM0G350X
 *  by the SysConfig tool.
 */

#include "ti_msp_dl_config.h"

DL_TimerA_backupConfig gBACKLIGHT_CONTROLBackup;
DL_TimerA_backupConfig gTIMER_testBackup;
DL_TimerG_backupConfig gREAD_TOUCH_TIMERBackup;
DL_UART_Main_backupConfig gRS_485_UARTBackup;
DL_SPI_backupConfig gSPI_LCDBackup;
DL_SPI_backupConfig gSPI_TOUCHBackup;

/*
 *  ======== SYSCFG_DL_init ========
 *  Perform any initialization needed before using any board APIs
 */
SYSCONFIG_WEAK void SYSCFG_DL_init(void)
{
    SYSCFG_DL_initPower();
    SYSCFG_DL_GPIO_init();
    /* Module-Specific Initializations*/
    SYSCFG_DL_SYSCTL_init();
    SYSCFG_DL_BACKLIGHT_CONTROL_init();
    SYSCFG_DL_TIMER_test_init();
    SYSCFG_DL_READ_TOUCH_TIMER_init();
    SYSCFG_DL_RS_485_UART_init();
    SYSCFG_DL_Putty_uart_init();
    SYSCFG_DL_SPI_LCD_init();
    SYSCFG_DL_SPI_TOUCH_init();
    SYSCFG_DL_DMA_init();
    /* Ensure backup structures have no valid state */
	gBACKLIGHT_CONTROLBackup.backupRdy 	= false;
	gTIMER_testBackup.backupRdy 	= false;
	gREAD_TOUCH_TIMERBackup.backupRdy 	= false;
	gRS_485_UARTBackup.backupRdy 	= false;
	gSPI_LCDBackup.backupRdy 	= false;
	gSPI_TOUCHBackup.backupRdy 	= false;

}
/*
 * User should take care to save and restore register configuration in application.
 * See Retention Configuration section for more details.
 */
SYSCONFIG_WEAK bool SYSCFG_DL_saveConfiguration(void)
{
    bool retStatus = true;

	retStatus &= DL_TimerA_saveConfiguration(BACKLIGHT_CONTROL_INST, &gBACKLIGHT_CONTROLBackup);
	retStatus &= DL_TimerA_saveConfiguration(TIMER_test_INST, &gTIMER_testBackup);
	retStatus &= DL_TimerG_saveConfiguration(READ_TOUCH_TIMER_INST, &gREAD_TOUCH_TIMERBackup);
	retStatus &= DL_UART_Main_saveConfiguration(RS_485_UART_INST, &gRS_485_UARTBackup);
	retStatus &= DL_SPI_saveConfiguration(SPI_LCD_INST, &gSPI_LCDBackup);
	retStatus &= DL_SPI_saveConfiguration(SPI_TOUCH_INST, &gSPI_TOUCHBackup);

    return retStatus;
}


SYSCONFIG_WEAK bool SYSCFG_DL_restoreConfiguration(void)
{
    bool retStatus = true;

	retStatus &= DL_TimerA_restoreConfiguration(BACKLIGHT_CONTROL_INST, &gBACKLIGHT_CONTROLBackup, false);
	retStatus &= DL_TimerA_restoreConfiguration(TIMER_test_INST, &gTIMER_testBackup, false);
	retStatus &= DL_TimerG_restoreConfiguration(READ_TOUCH_TIMER_INST, &gREAD_TOUCH_TIMERBackup, false);
	retStatus &= DL_UART_Main_restoreConfiguration(RS_485_UART_INST, &gRS_485_UARTBackup);
	retStatus &= DL_SPI_restoreConfiguration(SPI_LCD_INST, &gSPI_LCDBackup);
	retStatus &= DL_SPI_restoreConfiguration(SPI_TOUCH_INST, &gSPI_TOUCHBackup);

    return retStatus;
}

SYSCONFIG_WEAK void SYSCFG_DL_initPower(void)
{
    DL_GPIO_reset(GPIOA);
    DL_GPIO_reset(GPIOB);
    DL_TimerA_reset(BACKLIGHT_CONTROL_INST);
    DL_TimerA_reset(TIMER_test_INST);
    DL_TimerG_reset(READ_TOUCH_TIMER_INST);
    DL_UART_Main_reset(RS_485_UART_INST);
    DL_UART_Main_reset(Putty_uart_INST);
    DL_SPI_reset(SPI_LCD_INST);
    DL_SPI_reset(SPI_TOUCH_INST);


    DL_GPIO_enablePower(GPIOA);
    DL_GPIO_enablePower(GPIOB);
    DL_TimerA_enablePower(BACKLIGHT_CONTROL_INST);
    DL_TimerA_enablePower(TIMER_test_INST);
    DL_TimerG_enablePower(READ_TOUCH_TIMER_INST);
    DL_UART_Main_enablePower(RS_485_UART_INST);
    DL_UART_Main_enablePower(Putty_uart_INST);
    DL_SPI_enablePower(SPI_LCD_INST);
    DL_SPI_enablePower(SPI_TOUCH_INST);

    delay_cycles(POWER_STARTUP_DELAY);
}

SYSCONFIG_WEAK void SYSCFG_DL_GPIO_init(void)
{

    DL_GPIO_initPeripheralOutputFunction(GPIO_BACKLIGHT_CONTROL_C1_IOMUX,GPIO_BACKLIGHT_CONTROL_C1_IOMUX_FUNC);
    DL_GPIO_enableOutput(GPIO_BACKLIGHT_CONTROL_C1_PORT, GPIO_BACKLIGHT_CONTROL_C1_PIN);

    DL_GPIO_initPeripheralOutputFunction(
        GPIO_RS_485_UART_IOMUX_TX, GPIO_RS_485_UART_IOMUX_TX_FUNC);
    DL_GPIO_initPeripheralInputFunction(
        GPIO_RS_485_UART_IOMUX_RX, GPIO_RS_485_UART_IOMUX_RX_FUNC);
    DL_GPIO_initPeripheralOutputFunction(
        GPIO_Putty_uart_IOMUX_TX, GPIO_Putty_uart_IOMUX_TX_FUNC);
    DL_GPIO_initPeripheralInputFunction(
        GPIO_Putty_uart_IOMUX_RX, GPIO_Putty_uart_IOMUX_RX_FUNC);

    DL_GPIO_initPeripheralOutputFunction(
        GPIO_SPI_LCD_IOMUX_SCLK, GPIO_SPI_LCD_IOMUX_SCLK_FUNC);
    DL_GPIO_initPeripheralOutputFunction(
        GPIO_SPI_LCD_IOMUX_PICO, GPIO_SPI_LCD_IOMUX_PICO_FUNC);
    DL_GPIO_initPeripheralOutputFunction(
        GPIO_SPI_TOUCH_IOMUX_SCLK, GPIO_SPI_TOUCH_IOMUX_SCLK_FUNC);
    DL_GPIO_initPeripheralOutputFunction(
        GPIO_SPI_TOUCH_IOMUX_PICO, GPIO_SPI_TOUCH_IOMUX_PICO_FUNC);
    DL_GPIO_initPeripheralInputFunction(
        GPIO_SPI_TOUCH_IOMUX_POCI, GPIO_SPI_TOUCH_IOMUX_POCI_FUNC);

    DL_GPIO_initDigitalInputFeatures(GPIO_Touch_IRQ_PORT_GPIO_Touch_IRQ_PIN_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_HYSTERESIS_DISABLE, DL_GPIO_WAKEUP_DISABLE);

    DL_GPIO_initDigitalOutput(GPIO_RS_485_GRP_DE_RE_IOMUX);

    DL_GPIO_initDigitalOutput(GPIO_test_LEDs_My_Pin1_Blue_IOMUX);

    DL_GPIO_initDigitalOutput(GPIO_test_LEDs_My_pin2_Red_IOMUX);

    DL_GPIO_initDigitalOutput(GPIO_test_LEDs_My_pin2_Green_IOMUX);

    DL_GPIO_initDigitalOutput(GPIO_CONTROL_PORT_LCD_CS_IOMUX);

    DL_GPIO_initDigitalOutput(GPIO_CONTROL_PORT_LCD_RST_IOMUX);

    DL_GPIO_initDigitalOutput(GPIO_CONTROL_PORT_LCD_D_C_IOMUX);

    DL_GPIO_initDigitalOutput(GPIO_CONTROL_PORT_TOUCH_CS_IOMUX);

    DL_GPIO_initDigitalOutput(GPIO_CONTROL_PORT_Reset_pin_IOMUX);

    DL_GPIO_initDigitalOutputFeatures(Control_port_relay_pin_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_NONE,
		 DL_GPIO_DRIVE_STRENGTH_HIGH, DL_GPIO_HIZ_DISABLE);

    DL_GPIO_initDigitalOutput(Control_port_leaveON_IOMUX);

    DL_GPIO_initDigitalInputFeatures(Input_Pin_port_load_state_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_DOWN,
		 DL_GPIO_HYSTERESIS_DISABLE, DL_GPIO_WAKEUP_DISABLE);

    DL_GPIO_initDigitalInputFeatures(Input_Pin_port_utility_state_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_DOWN,
		 DL_GPIO_HYSTERESIS_DISABLE, DL_GPIO_WAKEUP_DISABLE);

    DL_GPIO_initDigitalInputFeatures(Input_Pin_port_Input_test_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_HYSTERESIS_DISABLE, DL_GPIO_WAKEUP_DISABLE);

    DL_GPIO_clearPins(GPIOA, GPIO_RS_485_GRP_DE_RE_PIN |
		GPIO_CONTROL_PORT_LCD_D_C_PIN |
		GPIO_CONTROL_PORT_TOUCH_CS_PIN |
		GPIO_CONTROL_PORT_Reset_pin_PIN |
		Control_port_relay_pin_PIN);
    DL_GPIO_setPins(GPIOA, GPIO_CONTROL_PORT_LCD_CS_PIN |
		GPIO_CONTROL_PORT_LCD_RST_PIN);
    DL_GPIO_enableOutput(GPIOA, GPIO_RS_485_GRP_DE_RE_PIN |
		GPIO_CONTROL_PORT_LCD_CS_PIN |
		GPIO_CONTROL_PORT_LCD_RST_PIN |
		GPIO_CONTROL_PORT_LCD_D_C_PIN |
		GPIO_CONTROL_PORT_TOUCH_CS_PIN |
		GPIO_CONTROL_PORT_Reset_pin_PIN |
		Control_port_relay_pin_PIN);
    DL_GPIO_clearPins(GPIOB, GPIO_test_LEDs_My_Pin1_Blue_PIN |
		GPIO_test_LEDs_My_pin2_Red_PIN |
		GPIO_test_LEDs_My_pin2_Green_PIN |
		Control_port_leaveON_PIN);
    DL_GPIO_enableOutput(GPIOB, GPIO_test_LEDs_My_Pin1_Blue_PIN |
		GPIO_test_LEDs_My_pin2_Red_PIN |
		GPIO_test_LEDs_My_pin2_Green_PIN |
		Control_port_leaveON_PIN);
    DL_GPIO_setLowerPinsPolarity(GPIOB, DL_GPIO_PIN_12_EDGE_FALL);
    DL_GPIO_setUpperPinsPolarity(GPIOB, DL_GPIO_PIN_24_EDGE_RISE_FALL |
		DL_GPIO_PIN_21_EDGE_FALL);
    DL_GPIO_clearInterruptStatus(GPIOB, GPIO_Touch_IRQ_PORT_GPIO_Touch_IRQ_PIN_PIN |
		Input_Pin_port_utility_state_PIN |
		Input_Pin_port_Input_test_PIN);
    DL_GPIO_enableInterrupt(GPIOB, GPIO_Touch_IRQ_PORT_GPIO_Touch_IRQ_PIN_PIN |
		Input_Pin_port_utility_state_PIN |
		Input_Pin_port_Input_test_PIN);

}


static const DL_SYSCTL_SYSPLLConfig gSYSPLLConfig = {
    .inputFreq              = DL_SYSCTL_SYSPLL_INPUT_FREQ_4_8_MHZ,
	.rDivClk2x              = 1,
	.rDivClk1               = 0,
	.rDivClk0               = 0,
	.enableCLK2x            = DL_SYSCTL_SYSPLL_CLK2X_DISABLE,
	.enableCLK1             = DL_SYSCTL_SYSPLL_CLK1_DISABLE,
	.enableCLK0             = DL_SYSCTL_SYSPLL_CLK0_ENABLE,
	.sysPLLMCLK             = DL_SYSCTL_SYSPLL_MCLK_CLK0,
	.sysPLLRef              = DL_SYSCTL_SYSPLL_REF_SYSOSC,
	.qDiv                   = 34,
	.pDiv                   = DL_SYSCTL_SYSPLL_PDIV_1
};
SYSCONFIG_WEAK void SYSCFG_DL_SYSCTL_init(void)
{

	//Low Power Mode is configured to be SLEEP0
    DL_SYSCTL_setBORThreshold(DL_SYSCTL_BOR_THRESHOLD_LEVEL_0);
    DL_SYSCTL_setFlashWaitState(DL_SYSCTL_FLASH_WAIT_STATE_2);

    
	DL_SYSCTL_setSYSOSCFreq(DL_SYSCTL_SYSOSC_FREQ_4M);
    DL_SYSCTL_configSYSPLL((DL_SYSCTL_SYSPLLConfig *) &gSYSPLLConfig);
    DL_SYSCTL_setULPCLKDivider(DL_SYSCTL_ULPCLK_DIV_2);
    DL_SYSCTL_enableMFCLK();
    DL_SYSCTL_setMCLKSource(SYSOSC, HSCLK, DL_SYSCTL_HSCLK_SOURCE_SYSPLL);
    /* INT_GROUP1 Priority */
    NVIC_SetPriority(GPIOB_INT_IRQn, 0);

}


/*
 * Timer clock configuration to be sourced by  / 8 (8750000 Hz)
 * timerClkFreq = (timerClkSrc / (timerClkDivRatio * (timerClkPrescale + 1)))
 *   8750000 Hz = 8750000 Hz / (8 * (0 + 1))
 */
static const DL_TimerA_ClockConfig gBACKLIGHT_CONTROLClockConfig = {
    .clockSel = DL_TIMER_CLOCK_BUSCLK,
    .divideRatio = DL_TIMER_CLOCK_DIVIDE_8,
    .prescale = 0U
};

static const DL_TimerA_PWMConfig gBACKLIGHT_CONTROLConfig = {
    .pwmMode = DL_TIMER_PWM_MODE_EDGE_ALIGN_UP,
    .period = 1000,
    .isTimerWithFourCC = true,
    .startTimer = DL_TIMER_START,
};

SYSCONFIG_WEAK void SYSCFG_DL_BACKLIGHT_CONTROL_init(void) {

    DL_TimerA_setClockConfig(
        BACKLIGHT_CONTROL_INST, (DL_TimerA_ClockConfig *) &gBACKLIGHT_CONTROLClockConfig);

    DL_TimerA_initPWMMode(
        BACKLIGHT_CONTROL_INST, (DL_TimerA_PWMConfig *) &gBACKLIGHT_CONTROLConfig);

    // Set Counter control to the smallest CC index being used
    DL_TimerA_setCounterControl(BACKLIGHT_CONTROL_INST,DL_TIMER_CZC_CCCTL1_ZCOND,DL_TIMER_CAC_CCCTL1_ACOND,DL_TIMER_CLC_CCCTL1_LCOND);

    DL_TimerA_setCaptureCompareOutCtl(BACKLIGHT_CONTROL_INST, DL_TIMER_CC_OCTL_INIT_VAL_LOW,
		DL_TIMER_CC_OCTL_INV_OUT_DISABLED, DL_TIMER_CC_OCTL_SRC_FUNCVAL,
		DL_TIMERA_CAPTURE_COMPARE_1_INDEX);

    DL_TimerA_setCaptCompUpdateMethod(BACKLIGHT_CONTROL_INST, DL_TIMER_CC_UPDATE_METHOD_IMMEDIATE, DL_TIMERA_CAPTURE_COMPARE_1_INDEX);
    DL_TimerA_setCaptureCompareValue(BACKLIGHT_CONTROL_INST, 0, DL_TIMER_CC_1_INDEX);

    DL_TimerA_enableClock(BACKLIGHT_CONTROL_INST);


    DL_TimerA_enableInterrupt(BACKLIGHT_CONTROL_INST , DL_TIMER_INTERRUPT_CC1_UP_EVENT);

    NVIC_SetPriority(BACKLIGHT_CONTROL_INST_INT_IRQN, 1);
    DL_TimerA_setCCPDirection(BACKLIGHT_CONTROL_INST , DL_TIMER_CC1_OUTPUT );


}



/*
 * Timer clock configuration to be sourced by LFCLK /  (8192 Hz)
 * timerClkFreq = (timerClkSrc / (timerClkDivRatio * (timerClkPrescale + 1)))
 *   8192 Hz = 8192 Hz / (4 * (0 + 1))
 */
static const DL_TimerA_ClockConfig gTIMER_testClockConfig = {
    .clockSel    = DL_TIMER_CLOCK_LFCLK,
    .divideRatio = DL_TIMER_CLOCK_DIVIDE_4,
    .prescale    = 0U,
};

/*
 * Timer load value (where the counter starts from) is calculated as (timerPeriod * timerClockFreq) - 1
 * TIMER_test_INST_LOAD_VALUE = (1s * 8192 Hz) - 1
 */
static const DL_TimerA_TimerConfig gTIMER_testTimerConfig = {
    .period     = TIMER_test_INST_LOAD_VALUE,
    .timerMode  = DL_TIMER_TIMER_MODE_PERIODIC_UP,
    .startTimer = DL_TIMER_START,
};

SYSCONFIG_WEAK void SYSCFG_DL_TIMER_test_init(void) {

    DL_TimerA_setClockConfig(TIMER_test_INST,
        (DL_TimerA_ClockConfig *) &gTIMER_testClockConfig);

    DL_TimerA_initTimerMode(TIMER_test_INST,
        (DL_TimerA_TimerConfig *) &gTIMER_testTimerConfig);
    DL_TimerA_enableInterrupt(TIMER_test_INST , DL_TIMERA_INTERRUPT_CC0_UP_EVENT);
	NVIC_SetPriority(TIMER_test_INST_INT_IRQN, 0);
    DL_TimerA_enableClock(TIMER_test_INST);





}

/*
 * Timer clock configuration to be sourced by BUSCLK /  (17500000 Hz)
 * timerClkFreq = (timerClkSrc / (timerClkDivRatio * (timerClkPrescale + 1)))
 *   17500000 Hz = 17500000 Hz / (4 * (0 + 1))
 */
static const DL_TimerG_ClockConfig gREAD_TOUCH_TIMERClockConfig = {
    .clockSel    = DL_TIMER_CLOCK_BUSCLK,
    .divideRatio = DL_TIMER_CLOCK_DIVIDE_4,
    .prescale    = 0U,
};

/*
 * Timer load value (where the counter starts from) is calculated as (timerPeriod * timerClockFreq) - 1
 * READ_TOUCH_TIMER_INST_LOAD_VALUE = (200 us * 17500000 Hz) - 1
 */
static const DL_TimerG_TimerConfig gREAD_TOUCH_TIMERTimerConfig = {
    .period     = READ_TOUCH_TIMER_INST_LOAD_VALUE,
    .timerMode  = DL_TIMER_TIMER_MODE_PERIODIC_UP,
    .startTimer = DL_TIMER_START,
};

SYSCONFIG_WEAK void SYSCFG_DL_READ_TOUCH_TIMER_init(void) {

    DL_TimerG_setClockConfig(READ_TOUCH_TIMER_INST,
        (DL_TimerG_ClockConfig *) &gREAD_TOUCH_TIMERClockConfig);

    DL_TimerG_initTimerMode(READ_TOUCH_TIMER_INST,
        (DL_TimerG_TimerConfig *) &gREAD_TOUCH_TIMERTimerConfig);
    DL_TimerG_enableInterrupt(READ_TOUCH_TIMER_INST , DL_TIMERG_INTERRUPT_CC0_UP_EVENT);
	NVIC_SetPriority(READ_TOUCH_TIMER_INST_INT_IRQN, 1);
    DL_TimerG_enableClock(READ_TOUCH_TIMER_INST);





}


static const DL_UART_Main_ClockConfig gRS_485_UARTClockConfig = {
    .clockSel    = DL_UART_MAIN_CLOCK_LFCLK,
    .divideRatio = DL_UART_MAIN_CLOCK_DIVIDE_RATIO_1
};

static const DL_UART_Main_Config gRS_485_UARTConfig = {
    .mode        = DL_UART_MAIN_MODE_NORMAL,
    .direction   = DL_UART_MAIN_DIRECTION_TX_RX,
    .flowControl = DL_UART_MAIN_FLOW_CONTROL_NONE,
    .parity      = DL_UART_MAIN_PARITY_NONE,
    .wordLength  = DL_UART_MAIN_WORD_LENGTH_8_BITS,
    .stopBits    = DL_UART_MAIN_STOP_BITS_ONE
};

SYSCONFIG_WEAK void SYSCFG_DL_RS_485_UART_init(void)
{
    DL_UART_Main_setClockConfig(RS_485_UART_INST, (DL_UART_Main_ClockConfig *) &gRS_485_UARTClockConfig);

    DL_UART_Main_init(RS_485_UART_INST, (DL_UART_Main_Config *) &gRS_485_UARTConfig);
    /*
     * Configure baud rate by setting oversampling and baud rate divisors.
     *  Target baud rate: 9600
     *  Actual baud rate: 9576.04
     */
    DL_UART_Main_setOversampling(RS_485_UART_INST, DL_UART_OVERSAMPLING_RATE_3X);
    DL_UART_Main_setBaudRateDivisor(RS_485_UART_INST, RS_485_UART_IBRD_33_kHZ_9600_BAUD, RS_485_UART_FBRD_33_kHZ_9600_BAUD);


    /* Configure FIFOs */
    DL_UART_Main_enableFIFOs(RS_485_UART_INST);
    DL_UART_Main_setRXFIFOThreshold(RS_485_UART_INST, DL_UART_RX_FIFO_LEVEL_ONE_ENTRY);
    DL_UART_Main_setTXFIFOThreshold(RS_485_UART_INST, DL_UART_TX_FIFO_LEVEL_1_2_EMPTY);

    DL_UART_Main_enable(RS_485_UART_INST);
}
static const DL_UART_Main_ClockConfig gPutty_uartClockConfig = {
    .clockSel    = DL_UART_MAIN_CLOCK_BUSCLK,
    .divideRatio = DL_UART_MAIN_CLOCK_DIVIDE_RATIO_1
};

static const DL_UART_Main_Config gPutty_uartConfig = {
    .mode        = DL_UART_MAIN_MODE_NORMAL,
    .direction   = DL_UART_MAIN_DIRECTION_TX_RX,
    .flowControl = DL_UART_MAIN_FLOW_CONTROL_NONE,
    .parity      = DL_UART_MAIN_PARITY_NONE,
    .wordLength  = DL_UART_MAIN_WORD_LENGTH_8_BITS,
    .stopBits    = DL_UART_MAIN_STOP_BITS_ONE
};

SYSCONFIG_WEAK void SYSCFG_DL_Putty_uart_init(void)
{
    DL_UART_Main_setClockConfig(Putty_uart_INST, (DL_UART_Main_ClockConfig *) &gPutty_uartClockConfig);

    DL_UART_Main_init(Putty_uart_INST, (DL_UART_Main_Config *) &gPutty_uartConfig);
    /*
     * Configure baud rate by setting oversampling and baud rate divisors.
     *  Target baud rate: 230400
     *  Actual baud rate: 230263.16
     */
    DL_UART_Main_setOversampling(Putty_uart_INST, DL_UART_OVERSAMPLING_RATE_16X);
    DL_UART_Main_setBaudRateDivisor(Putty_uart_INST, Putty_uart_IBRD_35_MHZ_230400_BAUD, Putty_uart_FBRD_35_MHZ_230400_BAUD);


    /* Configure Interrupts */
    DL_UART_Main_enableInterrupt(Putty_uart_INST,
                                 DL_UART_MAIN_INTERRUPT_DMA_DONE_TX |
                                 DL_UART_MAIN_INTERRUPT_EOT_DONE);

    /* Configure DMA Transmit Event */
    DL_UART_Main_enableDMATransmitEvent(Putty_uart_INST);
    /* Configure FIFOs */
    DL_UART_Main_enableFIFOs(Putty_uart_INST);
    DL_UART_Main_setRXFIFOThreshold(Putty_uart_INST, DL_UART_RX_FIFO_LEVEL_ONE_ENTRY);
    DL_UART_Main_setTXFIFOThreshold(Putty_uart_INST, DL_UART_TX_FIFO_LEVEL_ONE_ENTRY);

    DL_UART_Main_enable(Putty_uart_INST);
}

static const DL_SPI_Config gSPI_LCD_config = {
    .mode        = DL_SPI_MODE_CONTROLLER,
    .frameFormat = DL_SPI_FRAME_FORMAT_MOTO3_POL0_PHA0,
    .parity      = DL_SPI_PARITY_NONE,
    .dataSize    = DL_SPI_DATA_SIZE_8,
    .bitOrder    = DL_SPI_BIT_ORDER_MSB_FIRST,
};

static const DL_SPI_ClockConfig gSPI_LCD_clockConfig = {
    .clockSel    = DL_SPI_CLOCK_BUSCLK,
    .divideRatio = DL_SPI_CLOCK_DIVIDE_RATIO_1
};

SYSCONFIG_WEAK void SYSCFG_DL_SPI_LCD_init(void) {
    DL_SPI_setClockConfig(SPI_LCD_INST, (DL_SPI_ClockConfig *) &gSPI_LCD_clockConfig);

    DL_SPI_init(SPI_LCD_INST, (DL_SPI_Config *) &gSPI_LCD_config);

    /* Configure Controller mode */
    /*
     * Set the bit rate clock divider to generate the serial output clock
     *     outputBitRate = (spiInputClock) / ((1 + SCR) * 2)
     *     500000 = (70000000)/((1 + 69) * 2)
     */
    DL_SPI_setBitRateSerialClockDivider(SPI_LCD_INST, 69);
    /* Set RX and TX FIFO threshold levels */
    DL_SPI_setFIFOThreshold(SPI_LCD_INST, DL_SPI_RX_FIFO_LEVEL_1_2_FULL, DL_SPI_TX_FIFO_LEVEL_1_2_EMPTY);
    DL_SPI_enableInterrupt(SPI_LCD_INST, (DL_SPI_INTERRUPT_PARITY_ERROR |
		DL_SPI_INTERRUPT_RX_FULL |
		DL_SPI_INTERRUPT_RX_OVERFLOW |
		DL_SPI_INTERRUPT_RX_TIMEOUT |
		DL_SPI_INTERRUPT_TX_EMPTY));

    /* Enable module */
    DL_SPI_enable(SPI_LCD_INST);
}
static const DL_SPI_Config gSPI_TOUCH_config = {
    .mode        = DL_SPI_MODE_CONTROLLER,
    .frameFormat = DL_SPI_FRAME_FORMAT_MOTO3_POL0_PHA0,
    .parity      = DL_SPI_PARITY_NONE,
    .dataSize    = DL_SPI_DATA_SIZE_8,
    .bitOrder    = DL_SPI_BIT_ORDER_MSB_FIRST,
};

static const DL_SPI_ClockConfig gSPI_TOUCH_clockConfig = {
    .clockSel    = DL_SPI_CLOCK_BUSCLK,
    .divideRatio = DL_SPI_CLOCK_DIVIDE_RATIO_1
};

SYSCONFIG_WEAK void SYSCFG_DL_SPI_TOUCH_init(void) {
    DL_SPI_setClockConfig(SPI_TOUCH_INST, (DL_SPI_ClockConfig *) &gSPI_TOUCH_clockConfig);

    DL_SPI_init(SPI_TOUCH_INST, (DL_SPI_Config *) &gSPI_TOUCH_config);

    /* Configure Controller mode */
    /*
     * Set the bit rate clock divider to generate the serial output clock
     *     outputBitRate = (spiInputClock) / ((1 + SCR) * 2)
     *     50000 = (70000000)/((1 + 699) * 2)
     */
    DL_SPI_setBitRateSerialClockDivider(SPI_TOUCH_INST, 699);
    /* Set RX and TX FIFO threshold levels */
    DL_SPI_setFIFOThreshold(SPI_TOUCH_INST, DL_SPI_RX_FIFO_LEVEL_1_2_FULL, DL_SPI_TX_FIFO_LEVEL_1_2_EMPTY);
    DL_SPI_enableInterrupt(SPI_TOUCH_INST, (DL_SPI_INTERRUPT_PARITY_ERROR |
		DL_SPI_INTERRUPT_RX_FULL |
		DL_SPI_INTERRUPT_RX_OVERFLOW |
		DL_SPI_INTERRUPT_RX_TIMEOUT |
		DL_SPI_INTERRUPT_TX_EMPTY));
    NVIC_SetPriority(SPI_TOUCH_INST_INT_IRQN, 0);

    /* Enable module */
    DL_SPI_enable(SPI_TOUCH_INST);
}

static const DL_DMA_Config gDMA_CH0Config = {
    .transferMode   = DL_DMA_SINGLE_TRANSFER_MODE,
    .extendedMode   = DL_DMA_NORMAL_MODE,
    .destIncrement  = DL_DMA_ADDR_UNCHANGED,
    .srcIncrement   = DL_DMA_ADDR_INCREMENT,
    .destWidth      = DL_DMA_WIDTH_BYTE,
    .srcWidth       = DL_DMA_WIDTH_BYTE,
    .trigger        = Putty_uart_INST_DMA_TRIGGER,
    .triggerType    = DL_DMA_TRIGGER_TYPE_EXTERNAL,
};

SYSCONFIG_WEAK void SYSCFG_DL_DMA_CH0_init(void)
{
    DL_DMA_initChannel(DMA, DMA_CH0_CHAN_ID , (DL_DMA_Config *) &gDMA_CH0Config);
}
SYSCONFIG_WEAK void SYSCFG_DL_DMA_init(void){
    SYSCFG_DL_DMA_CH0_init();
}


