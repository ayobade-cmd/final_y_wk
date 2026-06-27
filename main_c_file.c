//#include "ti_msp_dl_config.h"
//#include "string.h"
//#include <stdio.h>
//#include <math.h>
//
//
//#include <font_handling/font5x7.h>
//#include <font_handling/seven_seg_font.h>
//#include <font_handling/imageArray5x7.h>
//#include <font_handling/GUI_logos.h>
//#include <font_handling/bitmaplogo32x16.h>
//
//#include <added_files/macros.h>
//#include <added_files/special_fnxs.h>
//#include <added_files/master_RS_485.h>
//
//#include <Page_Handlers/GUI_state_interactive_helper.h>
//#include <Page_Handlers/page_zero.h>
//#include <Page_Handlers/state_control.h>
//#include <Page_Handlers/prof_ale_office.h>
//
////define states
//// ac unit state
//uint8_t acUnitState, stableAcState, prevStableAcState = 0;
//
//// ref unit state
//uint8_t refUnitState, stableRefState, prevStableRefState = 0;
//
////light point state
//uint8_t lpUnitState, stableLPState, prevStableLPState = 0;
//
////fan state
//uint8_t fanUnitState, stableFanState, prevStableFanState = 0;
//
//uint8_t loadState = 0;
//uint8_t stableLoadState = 0;
//uint8_t prevStableLoadState = 0;
//
//// display state for loads
//uint8_t acDisplayState, refDisplayState, lpDisplayState, fanDisplayState = 0;
//
////desired states for loads
//uint8_t desiredAcState, desiredRefState, desiredLpState, desiredFanState = 0;
//
////uint8_t displayState = 0;
////uint8_t desiredState = 0;
//
//// relay coil states
//uint8_t acRelayState, refRelayState, lpRelayState, fanRelayState, bat_val = 0;
//
////uint8_t relay_coil_state = 0;
//
//// utility defines
//uint8_t util;
//uint8_t utilityPresent = 1;
//uint8_t prevUtility = 1;
//volatile bool evt_utility_rising = false;
//volatile bool evt_utility_falling = false;
//volatile uint8_t restoreIgnore = 0;
//
//// actual load states
//uint8_t acRaw_load_state, refRaw_load_state, lpRaw_load_state, fanRaw_load_state;
//
//uint8_t raw_load_state;
//
//// array for load states to contain load state
//uint8_t acLoadBuffer[LOAD_BUFFER_SIZE], refLoadBuffer[LOAD_BUFFER_SIZE], lpLoadBuffer[LOAD_BUFFER_SIZE], fanLoadBuffer[LOAD_BUFFER_SIZE];
//
////uint8_t loadBuffer[LOAD_BUFFER_SIZE];
//uint8_t loadIndex = 0;
//
//
//#define CMD_AC     1
//#define CMD_REF    2
//#define CMD_LIGHT  3
//#define CMD_FAN    4
//#define ESP_HEARTBEAT 0x55
//#define ESP_TIMEOUT_SECONDS 3
//
//volatile uint8_t rxCmd = 0;
//volatile bool sendStatusUpdate = false;
//volatile bool espAlive = false;
//volatile uint8_t espTimeoutSeconds = 0;
//volatile bool espUartTxEnabled = true;
//
//// defines for touch
//volatile bool touch_busy = false;
//volatile bool touch_waiting = false;
//volatile bool touch_event = false;
//
//volatile uint16_t touch_timer_ticks = 0;
//volatile uint16_t x = 0, y = 0;
//
//volatile float batteryVoltage = 0.0f;
//
//volatile uint8_t batteryPercent = 0;
//
//volatile float actualBatteryVoltage = 0.0f;
//
//volatile bool gCheckADC;
//volatile uint16_t gAdcResult, batteryADCvalue;
//
//
//uint8_t prevTxStatusByte = 0xFF;   // impossible startup value
//uint8_t prevTxBatteryPercent = 255;
//
//
//char uartBuffer[128];
//uint8_t cmd;
//volatile uint8_t cmdIndex = 0;
//
//volatile bool acToggleRequest = false;
//volatile bool refToggleRequest = false;
//volatile bool lightToggleRequest = false;
//volatile bool fanToggleRequest = false;
//
//void disableEspUartTx(void)
//{
//    if(!espUartTxEnabled)
//        return;
//
//    DL_GPIO_disableOutput(GPIO_Putty_uart_TX_PORT, GPIO_Putty_uart_TX_PIN);
//    DL_GPIO_initDigitalInputFeatures(
//            GPIO_Putty_uart_IOMUX_TX,
//            DL_GPIO_INVERSION_DISABLE,
//            DL_GPIO_RESISTOR_NONE,
//            DL_GPIO_HYSTERESIS_DISABLE,
//            DL_GPIO_WAKEUP_DISABLE);
//
//    espUartTxEnabled = false;
//}
//
//void enableEspUartTx(void)
//{
//    if(espUartTxEnabled)
//        return;
//
//    DL_GPIO_initPeripheralOutputFunction(
//            GPIO_Putty_uart_IOMUX_TX,
//            GPIO_Putty_uart_IOMUX_TX_FUNC);
//    DL_GPIO_enableOutput(GPIO_Putty_uart_TX_PORT, GPIO_Putty_uart_TX_PIN);
//
//    espUartTxEnabled = true;
//}
//
//
//#define delay_t       (3500000)
//// ui functions for main, others are in added_files
//
//void writeOffState(uint16_t x, uint8_t y, float size){
////    delay_cycles(350000);
//    lcd_drawStringDIR(x, y, "1",  all_bg, all_bg, STATE_SCALE);
//    delay_cycles(delay_t);
//    lcd_drawStringDIR(x, y, "0", text_color, all_bg, STATE_SCALE);
//    delay_cycles(delay_t*40);
//}
//
//void writeOnState(uint16_t x, uint8_t y, float size){
////    delay_cycles(350000);
//    lcd_drawStringDIR(x, y, "0", all_bg, all_bg, size);
//    delay_cycles(delay_t);
//    lcd_drawStringDIR(x, y, "1",  text_color, all_bg, size);
//    delay_cycles(delay_t*40);
//}
//
//bool pointInBox(uint16_t x, uint16_t y, uint16_t x1, uint16_t x2, uint16_t y1, uint16_t y2)
//{
//    return ((x >= x1 && x <= x2) && (y >= y1 && y <= y2));
//}
//
//// get the best state the load has been before utility was taken
//
//uint8_t getMajorityState(uint8_t load_name)
//{
//    uint8_t ones = 0;
//    uint8_t state = 0;
//    if (load_name == Air_Conditioner)
//    {
//        for (int i = 0; i < LOAD_BUFFER_SIZE; i++)
//            if (acLoadBuffer[i]) ones++;
//        state = (ones > (LOAD_BUFFER_SIZE / 2)) ? 1 : 0;
//    }
//    else if (load_name == Refrigerator)
//    {
//        for (int i = 0; i < LOAD_BUFFER_SIZE; i++)
//            if (refLoadBuffer[i]) ones++;
//        state = (ones > (LOAD_BUFFER_SIZE / 2)) ? 1 : 0;
//    }
//    else if (load_name == Light_Point)
//    {
//        for (int i = 0; i < LOAD_BUFFER_SIZE; i++)
//            if (lpLoadBuffer[i]) ones++;
//        state = (ones > (LOAD_BUFFER_SIZE / 2)) ? 1 : 0;
//    }
//    else if (load_name == Fan_Point)
//    {
//        for (int i = 0; i < LOAD_BUFFER_SIZE; i++)
//            if (fanLoadBuffer[i]) ones++;
//        state = (ones > (LOAD_BUFFER_SIZE / 2)) ? 1 : 0;
//    }
//    return state;
//}
//
//
//uint16_t readBatteryADC(void)
//{
//    gCheckADC = false;
//
//    DL_ADC12_startConversion(ADC12_0_INST);
//
//    while (!gCheckADC);
//
//    return DL_ADC12_getMemResult(
//            ADC12_0_INST,
//            ADC12_0_ADCMEM_0);
//}
//
//
//float getBatteryVoltage(uint16_t batAdcVal)
//{
//    float adcVoltage = ((float)batAdcVal * 3.3f) / 4095.0f;
//
//    float batteryVoltage = adcVoltage * 2.0f;     // divider ratio
//
//    return batteryVoltage;
//}
//
//void loadControlFromUart(void)
//{
//    if(acToggleRequest)
//    {
//        // AC control
//        acToggleRequest = false;
//
//        desiredAcState = !desiredAcState;
//        acDisplayState = desiredAcState;
//
//        if(acDisplayState)
//            writeOnState(ac_x, ac_y, STATE_SCALE);
//        else
//            writeOffState(ac_x, ac_y, STATE_SCALE);
//
//        acRelayState = !acRelayState;
//
//        if(acRelayState)
//            DL_GPIO_setPins(
//                Control_port_ac_ctrl_relay_PORT,
//                Control_port_ac_ctrl_relay_PIN);
//        else
//            DL_GPIO_clearPins(
//                Control_port_ac_ctrl_relay_PORT,
//                Control_port_ac_ctrl_relay_PIN);
//    }
//
//    if (refToggleRequest)
//    {
//        //REF control
//        refToggleRequest = false;
//
//        desiredRefState = !desiredRefState;
//        refDisplayState = desiredRefState;
//
//        if (refDisplayState)
//            writeOnState(ref_x, ref_y, STATE_SCALE);
//        else
//            writeOffState(ref_x, ref_y, STATE_SCALE);
//
//        refRelayState = !refRelayState;
//
//        if (refRelayState) DL_GPIO_setPins(Control_port_ref_ctrl_relay_PORT, Control_port_ref_ctrl_relay_PIN);
//
//        else DL_GPIO_clearPins(Control_port_ref_ctrl_relay_PORT, Control_port_ref_ctrl_relay_PIN);
//    }
//
//    if (lightToggleRequest)
//    {
//        //light point control
//        lightToggleRequest = false;
//
//        desiredLpState = !desiredLpState;
//        lpDisplayState = desiredLpState;
//
//        if (lpDisplayState)
//            {writeOnState(lp_x, lp_y, STATE_SCALE); delay_cycles(delay_t);}
//        else
//            {writeOffState(lp_x, lp_y, STATE_SCALE); delay_cycles(delay_t);}
//
//        lpRelayState = !lpRelayState;
//
//        if (lpRelayState) { DL_GPIO_setPins(Control_port_lp_ctrl_relay_PORT, Control_port_lp_ctrl_relay_PIN);}
//
//        else { DL_GPIO_clearPins(Control_port_lp_ctrl_relay_PORT, Control_port_lp_ctrl_relay_PIN);}
//    }
//
//    if (fanToggleRequest)
//    {
//        //fan point control
//        fanToggleRequest = false;
//
//        desiredFanState = !desiredFanState;
//        fanDisplayState = desiredFanState;
//
//        if (fanDisplayState)
//            writeOnState(fan_x, fan_y, STATE_SCALE);
//        else
//            writeOffState(fan_x, fan_y, STATE_SCALE);
//
//        fanRelayState = !fanRelayState;
//
//        if (fanRelayState) DL_GPIO_setPins(Control_port_fan_ctrl_relay_PORT, Control_port_fan_ctrl_relay_PIN);
//
//        else DL_GPIO_clearPins(Control_port_fan_ctrl_relay_PORT, Control_port_fan_ctrl_relay_PIN);
//    }
//}
//uint8_t readUtility(void)
//{
//    uint8_t raw = (DL_GPIO_readPins(Input_Pin_port_utility_state_PORT, Input_Pin_port_utility_state_PIN) != 0);
//
//    return !raw;   // invert (ACTIVE LOW ---- ACTIVE HIGH)
//}
//
//uint8_t readLoad(uint8_t load_name)
//{
//    uint8_t load_state = 0;
//    if (load_name == Air_Conditioner)
//    {
//        uint8_t new_ac_load_state = (DL_GPIO_readPins(Input_Pin_port_ac_state_PORT, Input_Pin_port_ac_state_PIN) != 0);
//
//        load_state = !new_ac_load_state;   // invert (ACTIVE LOW ---- ACTIVE HIGH)
//    }
//    if (load_name == Refrigerator)
//    {
//        uint8_t new_ref_load_state = (DL_GPIO_readPins(Input_Pin_port_ref_state_PORT, Input_Pin_port_ref_state_PIN) != 0);
//
//        load_state = !new_ref_load_state;   // invert (ACTIVE LOW ---- ACTIVE HIGH)
//    }
//    if (load_name == Light_Point)
//    {
//        uint8_t new_lp_load_state = (DL_GPIO_readPins(Input_Pin_port_lp_state_PORT, Input_Pin_port_lp_state_PIN) != 0);
//
//        load_state = !new_lp_load_state;   // invert (ACTIVE LOW ---- ACTIVE HIGH)
//    }
//    if (load_name == Fan_Point)
//    {
//        uint8_t new_fan_load_state = (DL_GPIO_readPins(Input_Pin_port_fan_state_PORT, Input_Pin_port_fan_state_PIN) != 0);
//
//        load_state = !new_fan_load_state;   // invert (ACTIVE LOW ---- ACTIVE HIGH)
//    }
//    return load_state;
//}
//
//
//
//uint16_t batteryAdcVal(void)
//{
//    DL_ADC12_startConversion(ADC12_0_INST);
//
//    while (false == gCheckADC) {
//        __WFE();
//    }
//
//    gAdcResult = DL_ADC12_getMemResult(ADC12_0_INST, DL_ADC12_MEM_IDX_0);
//
//
//    gCheckADC = false;
//    DL_ADC12_enableConversions(ADC12_0_INST);
//
//    return gAdcResult;
//}
//
//uint8_t calculateBatteryPercent(float voltage)
//{
//    if(voltage >= 4.20f)
//        return 100;
//
//    if(voltage <= 3.00f)
//        return 0;
//
//    return (uint8_t)(
//        ((voltage - 0.08f -
//                3.00f) * 100.0f) /
//        (4.20f - 3.00f));
//}
//
//
//uint8_t buildStatusByte(void)
//{
//    return
//        (utilityPresent << 0) |
//        (acDisplayState  << 1) |
//        (refDisplayState << 2) |
//        (lpDisplayState  << 3) |
//        (fanDisplayState << 4);
//}
//
//
//volatile uint8_t txData = 0;
//
//void UART_SendString(const char *str)
//{
//    if(!espAlive)
//        return;
//
//    enableEspUartTx();
//
//    while (*str)
//    {
//        DL_UART_Main_transmitDataBlocking(
//                Putty_uart_INST,
//            *str++);
//
//    }
//}
//
//#define UART_TX_DELAY (320000)
//
//
//
//int main(void)
//{
//    SYSCFG_DL_init();
//
//    disableEspUartTx();
//
//    delay_cycles(UART_TX_DELAY);
//
//    util = readUtility();
//
//    utilityPresent = util;
//    prevUtility = util;
//
//    // get state of loads
//    acUnitState = readLoad(Air_Conditioner);
//    refUnitState = readLoad(Refrigerator);
//    lpUnitState = readLoad(Light_Point);
//    fanUnitState = readLoad(Fan_Point);
//
//
////    loadState = readLoad();
//
//    // init buffer
//    for (int i = 0; i < LOAD_BUFFER_SIZE; i++)
//    {
//        acLoadBuffer  [i]  = acUnitState;
//        refLoadBuffer [i]  = refUnitState;
//        lpLoadBuffer  [i]  = lpUnitState;
//        fanLoadBuffer [i]  = fanUnitState;
////        loadBuffer[i] = loadState;
//    }
//    desiredAcState = acDisplayState = prevStableAcState = stableAcState  = acUnitState;
//    desiredRefState = refDisplayState = prevStableRefState = stableRefState = refUnitState;
//    desiredLpState = lpDisplayState = prevStableLPState = stableLPState  = lpUnitState;
//    desiredFanState = fanDisplayState = prevStableFanState = stableFanState = fanUnitState;
//
//    // enable needed interrupts
//    NVIC_EnableIRQ(GPIOA_INT_IRQn);
//    NVIC_EnableIRQ(GPIOB_INT_IRQn);
//    NVIC_EnableIRQ(SPI0_INT_IRQn);
//    NVIC_EnableIRQ(SPI1_INT_IRQn);
//    NVIC_EnableIRQ(TIMG7_INT_IRQn);
//    NVIC_EnableIRQ(TIMA0_INT_IRQn);
//    NVIC_EnableIRQ(ADC12_0_INST_INT_IRQN);
//    NVIC_EnableIRQ(UART0_INT_IRQn);
//
//    gCheckADC = false;
//
//    // methods to start lcd
//    start_lcd();
//    delay_cycles(300);
//
//    // draw page for office use
//    draw_prof_ale_office_page();
//
//    // turn on backlight
//    DL_TimerG_setCaptureCompareValue(BACKLIGHT_CONTROL_INST, 900, DL_TIMER_CC_1_INDEX);
//
//
//    // initialize LoadStates on the display
//    if (acDisplayState) writeOnState(ac_x, ac_y,STATE_SCALE);
//    else                writeOffState(ac_x, ac_y, STATE_SCALE);
//
//    if (refDisplayState) writeOnState(ref_x, ref_y, STATE_SCALE);
//    else                writeOffState(ref_x, ref_y, STATE_SCALE);
//
//    if (lpDisplayState) writeOnState(lp_x, lp_y, STATE_SCALE);
//    else                writeOffState(lp_x, lp_y, STATE_SCALE);
//
//    if (fanDisplayState) writeOnState(fan_x, fan_y, STATE_SCALE);
//    else                writeOffState(fan_x, fan_y, STATE_SCALE);
//
//    DL_ADC12_startConversion(ADC12_0_INST);
//
//
//    while (1)
//    {
//        batteryADCvalue = batteryAdcVal();
//        actualBatteryVoltage = getBatteryVoltage(batteryADCvalue);
//        batteryPercent = calculateBatteryPercent(actualBatteryVoltage);
//
//        loadControlFromUart();
//
//        if(sendStatusUpdate)
//        {
//            sendStatusUpdate = false;
//
//            if(espAlive)
//            {
//                uint8_t statusByte = 0;
//
//                statusByte |= utilityPresent << 0;
//                statusByte |= acDisplayState << 1;
//                statusByte |= refDisplayState << 2;
//                statusByte |= lpDisplayState << 3;
//                statusByte |= fanDisplayState << 4;
//
//                snprintf(uartBuffer,
//                         sizeof(uartBuffer),
//                         "%u,%u\r\n",
//                         statusByte,
//                         batteryPercent);
//
//                UART_SendString(uartBuffer);
//            }
//        }
//
//        // sample data points wile utility is present
//        if (utilityPresent)
//        {
//            acRaw_load_state = readLoad(Air_Conditioner);
//            refRaw_load_state = readLoad(Refrigerator);
//            lpRaw_load_state = readLoad(Light_Point);
//            fanRaw_load_state = readLoad(Fan_Point);
//
////            raw_load_state = readLoad();
//
//
//            acLoadBuffer[loadIndex] = acRaw_load_state;
//            refLoadBuffer[loadIndex] = refRaw_load_state;
//            lpLoadBuffer[loadIndex] = lpRaw_load_state;
//            fanLoadBuffer[loadIndex] = fanRaw_load_state;
//
////            loadBuffer[loadIndex] = raw_load_state;
//            loadIndex = (loadIndex + 1) % LOAD_BUFFER_SIZE;
//
//            stableAcState = getMajorityState(Air_Conditioner);
//            stableRefState = getMajorityState(Refrigerator);
//            stableLPState = getMajorityState(Light_Point);
//            stableFanState = getMajorityState(Fan_Point);
////            stableLoadState = getMajorityState();
//
//            // detect mechanical switch change
//            if (stableAcState != prevStableAcState)
//            {
//                prevStableAcState = stableAcState;
//
//                //update displayState and desiredState with stableLoadState
//                acDisplayState = stableAcState;
//                desiredAcState = stableAcState;
////                displayState = stableLoadState;
////                desiredState = stableLoadState;
//
//                if (acDisplayState) writeOnState(ac_x, ac_y, STATE_SCALE);
//                else                writeOffState(ac_x, ac_y, STATE_SCALE);
//            }
//            if (stableRefState != prevStableRefState)
//            {
//                prevStableRefState = stableRefState;
//
//                //update displayState and desiredState with stableLoadState
//                refDisplayState = stableRefState;
//                desiredRefState = stableRefState;
////                displayState = stableLoadState;
////                desiredState = stableLoadState;
//
//                if (refDisplayState) writeOnState(ref_x, ref_y, STATE_SCALE);
//                else                writeOffState(ref_x, ref_y, STATE_SCALE);
//            }
//            if (stableLPState != prevStableLPState)
//            {
//                prevStableLPState = stableLPState;
//
//                //update displayState and desiredState with stableLoadState
//                lpDisplayState = stableLPState;
//                desiredLpState = stableLPState;
////                displayState = stableLadState;
////                desiredState = stableLoadState;
//
//                if (lpDisplayState) writeOnState(lp_x, lp_y, STATE_SCALE);
//                else                writeOffState(lp_x, lp_y, STATE_SCALE);
//            }
//            if (stableFanState != prevStableFanState)
//            {
//                prevStableFanState = stableFanState;
//
//                //update displayState and desiredState with stableLoadState
//                fanDisplayState = stableFanState;
//                desiredFanState = stableFanState;
////                displayState = stableLadState;
////                desiredState = stableLoadState;
//
//                if (fanDisplayState) writeOnState(fan_x, fan_y, STATE_SCALE);
//                else                writeOffState(fan_x, fan_y, STATE_SCALE);
//            }
//
//
//        }
//
//        // handle utility events, (going and restoration events)
//
//        if (evt_utility_falling)
//        {
//            evt_utility_falling = false;
//            utilityPresent = 0;
//
//            // hold on to the last correct state and use to update staleLoadState
//            stableAcState = getMajorityState(Air_Conditioner);
//            stableRefState = getMajorityState(Refrigerator);
//            stableLPState = getMajorityState(Light_Point);
//            stableFanState = getMajorityState(Fan_Point);
//
////            displayState = stableLoadState;
//
//            if (acDisplayState) writeOnState(ac_x, ac_y, STATE_SCALE);
//            else                writeOffState(ac_x, ac_y, STATE_SCALE);
//
//            if (refDisplayState) writeOnState(ref_x, ref_y, STATE_SCALE);
//            else                 writeOffState(ref_x, ref_y, STATE_SCALE);
//
//            if (lpDisplayState) writeOnState(lp_x, lp_y, STATE_SCALE);
//            else                writeOffState(lp_x, lp_y, STATE_SCALE);
//
//            if (fanDisplayState) writeOnState(fan_x, fan_y, STATE_SCALE);
//            else                writeOffState(fan_x, fan_y, STATE_SCALE);
//
////            if (displayState) writeOnState(ac_x, ac_y, STATE_SCALE);
////            else writeOffState(ac_x, ac_y, STATE_SCALE);
//        }
//        // utility restoration event
//        if (evt_utility_rising)
//        {
//            evt_utility_rising = false;
//            utilityPresent = 1;
//
//            uint8_t tries = 0;
//
//            // check displayState available upon utility restoration and use to update loadState
//            while (tries < 8)
//            {
//                uint8_t actualAC_state = readLoad(Air_Conditioner);
//                uint8_t actualREF_state = readLoad(Refrigerator);
//                uint8_t actualLP_state = readLoad(Light_Point);
//                uint8_t actualFAN_state = readLoad(Fan_Point);
////                uint8_t actual = readLoad();
//
//                if (actualAC_state == acDisplayState && actualREF_state == refDisplayState && actualLP_state == lpDisplayState && actualFAN_state == fanDisplayState)
//                    break;    // success
//
////                if (actual == displayState)
////                    break;  // success
//
//                // toggle relay
//                acRelayState  = !acRelayState;
//                refRelayState = !refRelayState;
//                lpRelayState  = !lpRelayState;
//                fanRelayState  = !fanRelayState;
//
////                relay_coil_state = !relay_coil_state;
//
//                if (acRelayState)     DL_GPIO_setPins(Control_port_ac_ctrl_relay_PORT, Control_port_ac_ctrl_relay_PIN);
//                else                  DL_GPIO_clearPins(Control_port_ac_ctrl_relay_PORT, Control_port_ac_ctrl_relay_PIN);
//
//                if (refRelayState)    DL_GPIO_setPins(Control_port_ref_ctrl_relay_PORT, Control_port_ref_ctrl_relay_PIN);
//                else                  DL_GPIO_clearPins(Control_port_ref_ctrl_relay_PORT, Control_port_ref_ctrl_relay_PIN);
//
//                if (lpRelayState)     {DL_GPIO_setPins(Control_port_lp_ctrl_relay_PORT, Control_port_lp_ctrl_relay_PIN); delay_cycles(delay_t);}
//                else                  {DL_GPIO_clearPins(Control_port_lp_ctrl_relay_PORT, Control_port_lp_ctrl_relay_PIN); delay_cycles(delay_t);}
//
//                if (fanRelayState)    DL_GPIO_setPins  (Control_port_fan_ctrl_relay_PORT, Control_port_fan_ctrl_relay_PIN);
//                else                  DL_GPIO_clearPins(Control_port_fan_ctrl_relay_PORT, Control_port_fan_ctrl_relay_PIN);
//
//
//                delay_cycles(250000);  // slightly longer for stability
//                tries++;
//            }
//
//            // force all states to allign to display, during normal operation for air conditioner
//            prevStableAcState = stableAcState = acUnitState = desiredAcState = acDisplayState;
////            desiredState = displayState;
////            loadState = displayState;
////            stableLoadState = displayState;
////            prevStableLoadState = displayState;
//            if (acDisplayState) writeOnState(ac_x, ac_y, STATE_SCALE);
//            else                writeOffState(ac_x, ac_y, STATE_SCALE);
//
//            // force all states to allign to display, during normal operation for refrigerator
//            prevStableRefState = stableRefState = refUnitState = desiredRefState = refDisplayState;
//            if (refDisplayState) writeOnState(ref_x, ref_y, STATE_SCALE);
//            else                writeOffState(ref_x, ref_y, STATE_SCALE);
//
//            // force all states to allign to display, during normal operation for light point
//            prevStableLPState = stableLPState = lpUnitState = desiredLpState = lpDisplayState;
//            if (lpDisplayState) {writeOnState(lp_x, lp_y, STATE_SCALE); delay_cycles(delay_t);}
//            else               {writeOffState(lp_x, lp_y, STATE_SCALE); delay_cycles(delay_t);}
//
//            // force all states to allign to display, during normal operation for fan point
//            prevStableFanState = stableFanState = fanUnitState = desiredFanState = fanDisplayState;
//            if (fanDisplayState) writeOnState(fan_x, fan_y, STATE_SCALE);
//            else               writeOffState(fan_x,fan_y, STATE_SCALE);
//
//            restoreIgnore = 24;   // give time before resuming feedback
//        }
//
//        // touch handlers
//
//        if (touch_event)
//        {
//            touch_event = false;
//
//            if ((x != 0) && (y != 4095))
//            {
//                if (pointInBox(x, y, ac_x1, ac_x2, ac_y1, ac_y2))     // AC TOUCH CONTROL
//                {
//                    delay_ms(500);
//                    desiredAcState = !desiredAcState;
//                    acDisplayState = desiredAcState;
//
//                    if (acDisplayState) writeOnState(ac_x, ac_y, STATE_SCALE);
//                    else             writeOffState(ac_x, ac_y, STATE_SCALE);
//
//                    // toggle relay statw
//                    acRelayState = !acRelayState;
//
//                    if (acRelayState) DL_GPIO_setPins(Control_port_ac_ctrl_relay_PORT, Control_port_ac_ctrl_relay_PIN);
//                    else                  DL_GPIO_clearPins(Control_port_ac_ctrl_relay_PORT, Control_port_ac_ctrl_relay_PIN);
//                }
//                if (pointInBox(x, y, ref_x1, ref_x2, ref_y1, ref_y2))       // REFRIGERATOR TOUCH CONTROL
//                {
//                    delay_ms(500);
//                    desiredRefState = !desiredRefState;
//                    refDisplayState = desiredRefState;
//
//                    if (refDisplayState) writeOnState(ref_x, ref_y, STATE_SCALE);
//                    else              writeOffState(ref_x, ref_y, STATE_SCALE);
//
//                    // toggle relay statw
//                    refRelayState = !refRelayState;
//
//                    if (refRelayState) DL_GPIO_setPins(Control_port_ref_ctrl_relay_PORT, Control_port_ref_ctrl_relay_PIN);
//                    else             DL_GPIO_clearPins(Control_port_ref_ctrl_relay_PORT, Control_port_ref_ctrl_relay_PIN);
//                }
//                if (pointInBox(x, y, lp_x1, lp_x2, lp_y1, lp_y2))          // LIGHT POINT TOUCH CONTROL
//                {
//                    delay_ms(500);
////                    desiredState = !desiredState;
////                    displayState = desiredState;
//                    desiredLpState = !desiredLpState;
//                    lpDisplayState = desiredLpState;
//
//                    if (lpDisplayState) writeOnState(lp_x, lp_y, STATE_SCALE);
//                    else               writeOffState(lp_x, lp_y, STATE_SCALE);
//
//                    // toggle relay statw
////                    relay_coil_state = !relay_coil_state;
//                    lpRelayState = !lpRelayState;
//
//                    if (lpRelayState) DL_GPIO_setPins(Control_port_lp_ctrl_relay_PORT, Control_port_lp_ctrl_relay_PIN);
//                    else            DL_GPIO_clearPins(Control_port_lp_ctrl_relay_PORT, Control_port_lp_ctrl_relay_PIN);
//                }
//                if (pointInBox(x, y, fp_x1, fp_x2, fp_y1, fp_y2))          // FAN POINT TOUCH CONTROL
//                {
//                    delay_ms(500);
////                    desiredState = !desiredState;
////                    displayState = desiredState;
//                    desiredFanState = !desiredFanState;
//                    fanDisplayState = desiredFanState;
//
//                    if (fanDisplayState) writeOnState(fan_x, fan_y, STATE_SCALE);
//                    else                 writeOffState(fan_x, fan_y, STATE_SCALE);
//
//                    // toggle relay statw
////                    relay_coil_state = !relay_coil_state;
//                    fanRelayState = !fanRelayState;
//
//                    if (fanRelayState) DL_GPIO_setPins(Control_port_fan_ctrl_relay_PORT, Control_port_fan_ctrl_relay_PIN);
//                    else               DL_GPIO_clearPins(Control_port_fan_ctrl_relay_PORT, Control_port_fan_ctrl_relay_PIN);
//                }
//            }
//        }
//
//        // sync with display
//
//        if (restoreIgnore > 0)
//        {
//            restoreIgnore--;
//        }
//        if (utilityPresent && restoreIgnore == 0) // ******
//        {
//            // sync air conditioner state to display
//            if (acDisplayState != stableAcState)
//            {
//                acDisplayState = stableAcState;
//
//                if (acDisplayState) writeOnState(ac_x, ac_y, STATE_SCALE);
//                else               writeOffState(ac_x, ac_y, STATE_SCALE);
//            }
//            //sync refrigerator state to display
//            if (refDisplayState != stableRefState)
//            {
//                refDisplayState = stableRefState;
//
//                if (refDisplayState) writeOnState(ref_x, ref_y, STATE_SCALE);
//                else                writeOffState(ref_x, ref_y, STATE_SCALE);
//            }
//            // sync light point state to display
//            if (lpDisplayState != stableLPState)
//            {
//                lpDisplayState = stableLPState;
//
//                if (lpDisplayState) writeOnState(lp_x, lp_y, STATE_SCALE);
//                else                writeOffState(lp_x, lp_y, STATE_SCALE);
//            }
//            // sync fan point state to display
//            if (fanDisplayState != stableFanState)
//            {
//                fanDisplayState = stableFanState;
//
//                if (fanDisplayState) writeOnState(fan_x, fan_y, STATE_SCALE);
//                else                 writeOffState(fan_x, fan_y, STATE_SCALE);
//            }
//        }
//
//        // handle touch release
//
//        bool still_pressed =
//            (DL_GPIO_readPins(GPIO_Touch_IRQ_PORT_PORT, GPIO_Touch_IRQ_PORT_GPIO_Touch_IRQ_PIN_PIN) == 0);
//
//        if (!still_pressed)
//            touch_busy = false;
//    }
//}
//
//// ISRs below
//
//void GROUP1_IRQHandler(void)
//{
//    DL_Interrupt_getPendingGroup(DL_INTERRUPT_GROUP_1);
//
//    uint8_t util = readUtility();
//
//    if ((prevUtility == 1) && (util == 0))
//        evt_utility_falling = true;
//
//    if ((prevUtility == 0) && (util == 1))
//        evt_utility_rising = true;
//
//    prevUtility = util;
//
//    // touch irq pin for TFT display's touch
//    uint32_t status = DL_GPIO_getEnabledInterruptStatus(GPIO_Touch_IRQ_PORT_PORT, GPIO_Touch_IRQ_PORT_GPIO_Touch_IRQ_PIN_PIN);
//
//    DL_GPIO_clearInterruptStatus(GPIO_Touch_IRQ_PORT_PORT, status);
//
//    bool pressed = (DL_GPIO_readPins(GPIO_Touch_IRQ_PORT_PORT, GPIO_Touch_IRQ_PORT_GPIO_Touch_IRQ_PIN_PIN) == 0);
//
//    if (pressed && !touch_busy)
//    {
//        touch_busy = true;
//        touch_waiting = true;
//        touch_timer_ticks = 0;
//
//        DL_TimerG_startCounter(READ_TOUCH_TIMER_INST);
//    }
//}
//
///*timer ISR for touch, handles reading x, y coordinates after touch has been detected
//    by the IRQ pin of the display module in the Group1_INST interrupt handler
//*/
//
//void READ_TOUCH_TIMER_INST_IRQHandler(void)
//{
//    DL_TimerG_clearInterruptStatus(READ_TOUCH_TIMER_INST,
//                                   DL_TIMERG_INTERRUPT_CC0_UP_EVENT);
//
//    if (touch_waiting)
//    {
//        touch_timer_ticks++;
//
//        if (touch_timer_ticks >= 10)
//        {
//            x = readTouchCoord(0xD0);   // get x position
//            y = readTouchCoord(0x90);   // get y position
//
//            touch_event = true;
//
//            touch_waiting = false;
//            DL_TimerG_stopCounter(READ_TOUCH_TIMER_INST);
//        }
//    }
//}
//// handle backlight interrupts
//void BACKLIGHT_CONTROL_INST_IRQHandler(void){
//    DL_TimerG_clearInterruptStatus(BACKLIGHT_CONTROL_INST, DL_TIMER_INTERRUPT_CC1_UP_EVENT);
//}
//
//// handle any SPI pending interrupt for touch
//void SPI_TOUCH_INST_IRQHandler(void)
//{
//    uint32_t pending = DL_SPI_getPendingInterrupt(SPI_TOUCH_INST);
//    DL_SPI_clearInterruptStatus(SPI_TOUCH_INST, pending);
//}
//
//// handle any SPI pending interrupt for display
//void SPI_LCD_INST_IRQHandler(void)
//{
//    uint32_t pending = DL_SPI_getPendingInterrupt(SPI_LCD_INST);
//
//    DL_SPI_clearInterruptStatus(SPI_LCD_INST,
//        pending | (DL_SPI_INTERRUPT_PARITY_ERROR |
//                   DL_SPI_INTERRUPT_RX_OVERFLOW |
//                   DL_SPI_INTERRUPT_RX_TIMEOUT |
//                   DL_SPI_INTERRUPT_RX_FULL |
//                   DL_SPI_INTERRUPT_TX_EMPTY));
//
//}
//
//void ADC12_0_INST_IRQHandler(void)
//{
//    switch (DL_ADC12_getPendingInterrupt(ADC12_0_INST)) {
//        case DL_ADC12_IIDX_MEM0_RESULT_LOADED:
//            gCheckADC = true;
//            break;
//        default:
//            break;
//    }
//}
//
//void Putty_uart_INST_IRQHandler(void)
//{
//    switch(DL_UART_Main_getPendingInterrupt(Putty_uart_INST))
//    {
//        case DL_UART_IIDX_RX:
//        {
//            cmd =
//                DL_UART_Main_receiveData(Putty_uart_INST);
//
//            if(cmd == ESP_HEARTBEAT)
//            {
//                espAlive = true;
//                espTimeoutSeconds = ESP_TIMEOUT_SECONDS;
//                enableEspUartTx();
//                break;
//            }
//
//            if(!espAlive)
//                break;
//
//            switch(cmd)
//            {
//                case 1:
//                    acToggleRequest = true;
//                    break;
//
//                case 2:
//                    refToggleRequest = true;
//                    break;
//
//                case 3:
//                    lightToggleRequest = true;
//                    break;
//
//                case 4:
//                    fanToggleRequest = true;
//                    break;
//            }
//
//            break;
//        }
//
//        default:
//            break;
//    }
//}
//void one_sec_timer_INST_IRQHandler(void)
//{
//    DL_TimerA_clearInterruptStatus(one_sec_timer_INST, DL_TIMERA_INTERRUPT_CC0_UP_EVENT);
//
//    DL_GPIO_togglePins(GPIO_test_LEDs_PORT, GPIO_test_LEDs_My_Pin1_Blue_PIN);
//
//    if(espTimeoutSeconds > 0)
//    {
//        espTimeoutSeconds--;
//    }
//    else
//    {
//        espAlive = false;
//        disableEspUartTx();
//    }
//
//    sendStatusUpdate = true;
//}


#include "ti_msp_dl_config.h"
#include "string.h"
#include <stdio.h>
#include <math.h>


#include <font_handling/font5x7.h>
#include <font_handling/seven_seg_font.h>
#include <font_handling/imageArray5x7.h>
#include <font_handling/GUI_logos.h>
#include <font_handling/bitmaplogo32x16.h>

#include <added_files/macros.h>
#include <added_files/special_fnxs.h>
#include <added_files/master_RS_485.h>

#include <Page_Handlers/GUI_state_interactive_helper.h>
#include <Page_Handlers/page_zero.h>
#include <Page_Handlers/state_control.h>
#include <Page_Handlers/prof_ale_office.h>

//define states
// ac unit state
uint8_t acUnitState, stableAcState, prevStableAcState = 0;

// ref unit state
uint8_t refUnitState, stableRefState, prevStableRefState = 0;

//light point state
uint8_t lpUnitState, stableLPState, prevStableLPState = 0;

//fan state
uint8_t fanUnitState, stableFanState, prevStableFanState = 0;

uint8_t loadState = 0;
uint8_t stableLoadState = 0;
uint8_t prevStableLoadState = 0;

// display state for loads
uint8_t acDisplayState, refDisplayState, lpDisplayState, fanDisplayState = 0;

//desired states for loads
uint8_t desiredAcState, desiredRefState, desiredLpState, desiredFanState = 0;

//uint8_t displayState = 0;
//uint8_t desiredState = 0;

// relay coil states
uint8_t acRelayState, refRelayState, lpRelayState, fanRelayState, bat_val = 0;

// wifi ctrl
uint8_t wifiState, desiredWifiState, WifiRelayState = 0;


//uint8_t relay_coil_state = 0;

// utility defines
uint8_t util;
uint8_t utilityPresent = 1;
uint8_t prevUtility = 1;
volatile bool evt_utility_rising = false;
volatile bool evt_utility_falling = false;
volatile uint8_t restoreIgnore = 0;

// actual load states
uint8_t acRaw_load_state, refRaw_load_state, lpRaw_load_state, fanRaw_load_state;

uint8_t raw_load_state;

// array for load states to contain load state
uint8_t acLoadBuffer[LOAD_BUFFER_SIZE], refLoadBuffer[LOAD_BUFFER_SIZE], lpLoadBuffer[LOAD_BUFFER_SIZE], fanLoadBuffer[LOAD_BUFFER_SIZE];

//uint8_t loadBuffer[LOAD_BUFFER_SIZE];
uint8_t loadIndex = 0;


#define CMD_AC     1
#define CMD_REF    2
#define CMD_LIGHT  3
#define CMD_FAN    4
#define ESP_HEARTBEAT 0x55
#define ESP_TIMEOUT_SECONDS 3

volatile uint8_t rxCmd = 0;
volatile bool sendStatusUpdate = false;
volatile bool espAlive = false;
volatile uint8_t espTimeoutSeconds = 0;
volatile bool espUartTxEnabled = true;

// defines for touch
volatile bool touch_busy = false;
volatile bool touch_waiting = false;
volatile bool touch_event = false;

volatile uint16_t touch_timer_ticks = 0;
volatile uint16_t x = 0, y = 0;

volatile float batteryVoltage = 0.0f;

volatile uint8_t batteryPercent = 0;

volatile float actualBatteryVoltage = 0.0f;

volatile bool gCheckADC;
volatile uint16_t gAdcResult, batteryADCvalue;


uint8_t prevTxStatusByte = 0xFF;   // impossible startup value
uint8_t prevTxBatteryPercent = 255;


char uartBuffer[128];
uint8_t cmd;
volatile uint8_t cmdIndex = 0;

volatile bool acToggleRequest = false;
volatile bool refToggleRequest = false;
volatile bool lightToggleRequest = false;
volatile bool fanToggleRequest = false;

#define DISPLAY_SETTLE_LOOPS 80
#define PENDING_AC     (1U << 0)
#define PENDING_REF    (1U << 1)
#define PENDING_LIGHT  (1U << 2)
#define PENDING_FAN    (1U << 3)

volatile uint8_t pendingDisplayMask = 0;
volatile uint16_t displaySettleCountdown = 0;


//const uint16_t wifiIcon[] = bitmaps[3];


#define delay_t       (3500000)
// ui functions for main, others are in added_files

void SPI_clearBus(SPI_Regs *spi)
{
    while (!DL_SPI_isRXFIFOEmpty(spi))
    {
        (void)DL_SPI_receiveData8(spi);
    }

    DL_SPI_clearInterruptStatus(spi,
        DL_SPI_INTERRUPT_PARITY_ERROR |
        DL_SPI_INTERRUPT_RX_OVERFLOW |
        DL_SPI_INTERRUPT_RX_TIMEOUT |
        DL_SPI_INTERRUPT_RX_FULL |
        DL_SPI_INTERRUPT_TX_EMPTY);
}

void LCD_recoverBeforeStateWrite(uint16_t x, uint8_t y, float size)
{
    uint16_t w = (uint16_t)(6.0f * size);
    uint16_t h = (uint16_t)(7.0f * size);

    if (w == 0) w = 6;
    if (h == 0) h = 7;

    CS_HIGH();
    TOUCH_CS_HIGH();

    while (DL_SPI_isBusy(SPI_LCD_INST));

    SPI_clearBus(SPI_LCD_INST);

    lcd_writeCmd(MEM_ACCESS_ORDER);
    lcd_writeData(0x28);

    lcd_setAddrWindow(0, 0, LCD_WIDTH - 1, LCD_HEIGHT - 1);
    lcd_setAddrWindow(x, y, x + w - 1, y + h - 1);

    SPI_clearBus(SPI_LCD_INST);
}


void writeOffState(uint16_t x, uint8_t y, float size){
//    delay_cycles(350000);
    LCD_recoverBeforeStateWrite(x, y, STATE_SCALE);
    lcd_drawStringDIR(x, y, "ON",  all_bg, all_bg, STATE_SCALE);
    delay_cycles(delay_t);
    lcd_drawStringDIR(x, y, "OFF", text_color, all_bg, STATE_SCALE);
    SPI_clearBus(SPI_LCD_INST);
    delay_cycles(delay_t*4);
}

void writeOnState(uint16_t x, uint8_t y, float size){
//    delay_cycles(350000);
    LCD_recoverBeforeStateWrite(x, y, size);
    lcd_drawStringDIR(x, y, "OFF", all_bg, all_bg, size);
    delay_cycles(delay_t);
    lcd_drawStringDIR(x, y, "ON",  text_color, all_bg, size);
    SPI_clearBus(SPI_LCD_INST);
    delay_cycles(delay_t*4);
}


void writeLoadState(uint8_t load_name, uint8_t state)
{
    if (load_name == Air_Conditioner)
    {
        if (state) writeOnState(ac_x, ac_y, STATE_SCALE);
        else       writeOffState(ac_x, ac_y, STATE_SCALE);
    }
    else if (load_name == Refrigerator)
    {
        if (state) writeOnState(ref_x, ref_y, STATE_SCALE);
        else       writeOffState(ref_x, ref_y, STATE_SCALE);
    }
    else if (load_name == Light_Point)
    {
        if (state) writeOnState(lp_x, lp_y, STATE_SCALE);
        else       writeOffState(lp_x, lp_y, STATE_SCALE);
    }
    else if (load_name == Fan_Point)
    {
        if (state) writeOnState(fan_x, fan_y, STATE_SCALE);
        else       writeOffState(fan_x, fan_y, STATE_SCALE);
    }
}

#define LCD_RELAY_SETTLE_MS 300

void recoverDisplayAfterRelay(void)
{
    CS_HIGH();
    TOUCH_CS_HIGH();

    delay_ms(LCD_RELAY_SETTLE_MS);

    RST_LOW();
    delay_ms(20);
    RST_HIGH();
    delay_ms(120);

    DL_TimerG_setCaptureCompareValue(BACKLIGHT_CONTROL_INST, 0, DL_TIMER_CC_1_INDEX);
    start_lcd();
    delay_ms(50);



    draw_prof_ale_office_page(WifiRelayState);

    DL_TimerG_setCaptureCompareValue(BACKLIGHT_CONTROL_INST, 900, DL_TIMER_CC_1_INDEX);

    writeLoadState(Air_Conditioner, acDisplayState);
    writeLoadState(Refrigerator, refDisplayState);
    writeLoadState(Light_Point, lpDisplayState);
    writeLoadState(Fan_Point, fanDisplayState);
}

void recoverDisplayAfterRelayMech(void)
{
    CS_HIGH();
    TOUCH_CS_HIGH();

    delay_ms(LCD_RELAY_SETTLE_MS);

    RST_LOW();
    delay_ms(20);
    RST_HIGH();
    delay_ms(120);

    DL_TimerG_setCaptureCompareValue(BACKLIGHT_CONTROL_INST, 0, DL_TIMER_CC_1_INDEX);
    start_lcd();
    delay_ms(50);



    draw_prof_ale_office_page(WifiRelayState);

    DL_TimerG_setCaptureCompareValue(BACKLIGHT_CONTROL_INST, 900, DL_TIMER_CC_1_INDEX);

    writeLoadState(Air_Conditioner, acDisplayState);
    writeLoadState(Refrigerator, refDisplayState);
    writeLoadState(Light_Point, lpDisplayState);
    writeLoadState(Fan_Point, fanDisplayState);
}

void disableEspUartTx(void)
{
    if(!espUartTxEnabled)
        return;

    DL_GPIO_disableOutput(GPIO_Putty_uart_TX_PORT, GPIO_Putty_uart_TX_PIN);
    DL_GPIO_initDigitalInputFeatures(
            GPIO_Putty_uart_IOMUX_TX,
            DL_GPIO_INVERSION_DISABLE,
            DL_GPIO_RESISTOR_NONE,
            DL_GPIO_HYSTERESIS_DISABLE,
            DL_GPIO_WAKEUP_DISABLE);

    espUartTxEnabled = false;
}

void enableEspUartTx(void)
{
    if(espUartTxEnabled)
        return;

    DL_GPIO_initPeripheralOutputFunction(
            GPIO_Putty_uart_IOMUX_TX,
            GPIO_Putty_uart_IOMUX_TX_FUNC);
    DL_GPIO_enableOutput(GPIO_Putty_uart_TX_PORT, GPIO_Putty_uart_TX_PIN);

    espUartTxEnabled = true;
}




//void writeLoadState(uint8_t load_name, uint8_t state)
//{
//    if (load_name == Air_Conditioner)
//    {
//        if (state) writeOnState(ac_x, ac_y, STATE_SCALE);
//        else       writeOffState(ac_x, ac_y, STATE_SCALE);
//    }
//    else if (load_name == Refrigerator)
//    {
//        if (state) writeOnState(ref_x, ref_y, STATE_SCALE);
//        else       writeOffState(ref_x, ref_y, STATE_SCALE);
//    }
//    else if (load_name == Light_Point)
//    {
//        if (state) writeOnState(lp_x, lp_y, STATE_SCALE);
//        else       writeOffState(lp_x, lp_y, STATE_SCALE);
//    }
//    else if (load_name == Fan_Point)
//    {
//        if (state) writeOnState(fan_x, fan_y, STATE_SCALE);
//        else       writeOffState(fan_x, fan_y, STATE_SCALE);
//    }
//}

uint8_t getDisplayState(uint8_t load_name)
{
    if (load_name == Air_Conditioner) return acDisplayState;
    if (load_name == Refrigerator)    return refDisplayState;
    if (load_name == Light_Point)     return lpDisplayState;
    if (load_name == Fan_Point)       return fanDisplayState;
    return 0;
}

void setLoadStateOnce(uint8_t load_name, uint8_t newState)
{
    uint8_t oldDisplayState = getDisplayState(load_name);
    uint8_t pendingBit = 0;

    if (load_name == Air_Conditioner)
    {
        pendingBit = PENDING_AC;
        acUnitState = newState;
        stableAcState = newState;
        prevStableAcState = newState;
        desiredAcState = newState;
        acDisplayState = newState;
    }
    else if (load_name == Refrigerator)
    {
        pendingBit = PENDING_REF;
        refUnitState = newState;
        stableRefState = newState;
        prevStableRefState = newState;
        desiredRefState = newState;
        refDisplayState = newState;
    }
    else if (load_name == Light_Point)
    {
        pendingBit = PENDING_LIGHT;
        lpUnitState = newState;
        stableLPState = newState;
        prevStableLPState = newState;
        desiredLpState = newState;
        lpDisplayState = newState;
    }
    else if (load_name == Fan_Point)
    {
        pendingBit = PENDING_FAN;
        fanUnitState = newState;
        stableFanState = newState;
        prevStableFanState = newState;
        desiredFanState = newState;
        fanDisplayState = newState;
    }

    if (oldDisplayState != newState)
    {
        pendingDisplayMask |= pendingBit;
        displaySettleCountdown = DISPLAY_SETTLE_LOOPS;
    }
}

void processPendingDisplayUpdates(void)
{
    if (displaySettleCountdown > 0)
    {
        displaySettleCountdown--;
        return;
    }

    if (pendingDisplayMask == 0)
        return;

    uint8_t mask = pendingDisplayMask;
    pendingDisplayMask = 0;

    if (mask & PENDING_AC)
        writeLoadState(Air_Conditioner, acDisplayState);

    if (mask & PENDING_REF)
        writeLoadState(Refrigerator, refDisplayState);

    if (mask & PENDING_LIGHT)
        writeLoadState(Light_Point, lpDisplayState);

    if (mask & PENDING_FAN)
        writeLoadState(Fan_Point, fanDisplayState);
}

bool pointInBox(uint16_t x, uint16_t y, uint16_t x1, uint16_t x2, uint16_t y1, uint16_t y2)
{
    return ((x >= x1 && x <= x2) && (y >= y1 && y <= y2));
}

// get the best state the load has been before utility was taken

uint8_t getMajorityState(uint8_t load_name)
{
    uint8_t ones = 0;
    uint8_t state = 0;
    if (load_name == Air_Conditioner)
    {
        for (int i = 0; i < LOAD_BUFFER_SIZE; i++)
            if (acLoadBuffer[i]) ones++;
        state = (ones > (LOAD_BUFFER_SIZE / 2)) ? 1 : 0;
    }
    else if (load_name == Refrigerator)
    {
        for (int i = 0; i < LOAD_BUFFER_SIZE; i++)
            if (refLoadBuffer[i]) ones++;
        state = (ones > (LOAD_BUFFER_SIZE / 2)) ? 1 : 0;
    }
    else if (load_name == Light_Point)
    {
        for (int i = 0; i < LOAD_BUFFER_SIZE; i++)
            if (lpLoadBuffer[i]) ones++;
        state = (ones > (LOAD_BUFFER_SIZE / 2)) ? 1 : 0;
    }
    else if (load_name == Fan_Point)
    {
        for (int i = 0; i < LOAD_BUFFER_SIZE; i++)
            if (fanLoadBuffer[i]) ones++;
        state = (ones > (LOAD_BUFFER_SIZE / 2)) ? 1 : 0;
    }
    return state;
}


uint16_t readBatteryADC(void)
{
    gCheckADC = false;

    DL_ADC12_startConversion(ADC12_0_INST);

    while (!gCheckADC);

    return DL_ADC12_getMemResult(
            ADC12_0_INST,
            ADC12_0_ADCMEM_0);
}


float getBatteryVoltage(uint16_t batAdcVal)
{
    float adcVoltage = ((float)batAdcVal * 3.3f) / 4095.0f;

    float batteryVoltage = adcVoltage * 2.0f;     // divider ratio

    return batteryVoltage;
}

void loadControlFromUart(void)
{
    if(acToggleRequest)
    {
        // AC control
        acToggleRequest = false;

        setLoadStateOnce(Air_Conditioner, !desiredAcState);

        acRelayState = !acRelayState;

        if(acRelayState)
            DL_GPIO_setPins(
                Control_port_ac_ctrl_relay_PORT,
                Control_port_ac_ctrl_relay_PIN);
        else
            DL_GPIO_clearPins(
                Control_port_ac_ctrl_relay_PORT,
                Control_port_ac_ctrl_relay_PIN);
    }

    if (refToggleRequest)
    {
        //REF control
        refToggleRequest = false;

        setLoadStateOnce(Refrigerator, !desiredRefState);

        refRelayState = !refRelayState;

        if (refRelayState) DL_GPIO_setPins(Control_port_ref_ctrl_relay_PORT, Control_port_ref_ctrl_relay_PIN);

        else DL_GPIO_clearPins(Control_port_ref_ctrl_relay_PORT, Control_port_ref_ctrl_relay_PIN);
    }

    if (lightToggleRequest)
    {
        //light point control
        lightToggleRequest = false;

        setLoadStateOnce(Light_Point, !desiredLpState);

        lpRelayState = !lpRelayState;

        if (lpRelayState) { DL_GPIO_setPins(Control_port_lp_ctrl_relay_PORT, Control_port_lp_ctrl_relay_PIN); recoverDisplayAfterRelay();}

        else { DL_GPIO_clearPins(Control_port_lp_ctrl_relay_PORT, Control_port_lp_ctrl_relay_PIN); recoverDisplayAfterRelay();}
    }

    if (fanToggleRequest)
    {
        //fan point control
        fanToggleRequest = false;

        setLoadStateOnce(Fan_Point, !desiredFanState);

        fanRelayState = !fanRelayState;

        if (fanRelayState) DL_GPIO_setPins(Control_port_fan_ctrl_relay_PORT, Control_port_fan_ctrl_relay_PIN);

        else DL_GPIO_clearPins(Control_port_fan_ctrl_relay_PORT, Control_port_fan_ctrl_relay_PIN);
    }
}
uint8_t readUtility(void)
{
    uint8_t raw = (DL_GPIO_readPins(Input_Pin_port_utility_state_PORT, Input_Pin_port_utility_state_PIN) != 0);

    return !raw;   // invert (ACTIVE LOW ---- ACTIVE HIGH)
}

uint8_t readLoad(uint8_t load_name)
{
    uint8_t load_state = 0;
    if (load_name == Air_Conditioner)
    {
        uint8_t new_ac_load_state = (DL_GPIO_readPins(Input_Pin_port_ac_state_PORT, Input_Pin_port_ac_state_PIN) != 0);

        load_state = !new_ac_load_state;   // invert (ACTIVE LOW ---- ACTIVE HIGH)
    }
    if (load_name == Refrigerator)
    {
        uint8_t new_ref_load_state = (DL_GPIO_readPins(Input_Pin_port_ref_state_PORT, Input_Pin_port_ref_state_PIN) != 0);

        load_state = !new_ref_load_state;   // invert (ACTIVE LOW ---- ACTIVE HIGH)
    }
    if (load_name == Light_Point)
    {
        uint8_t new_lp_load_state = (DL_GPIO_readPins(Input_Pin_port_lp_state_PORT, Input_Pin_port_lp_state_PIN) != 0);

        load_state = !new_lp_load_state;   // invert (ACTIVE LOW ---- ACTIVE HIGH)
    }
    if (load_name == Fan_Point)
    {
        uint8_t new_fan_load_state = (DL_GPIO_readPins(Input_Pin_port_fan_state_PORT, Input_Pin_port_fan_state_PIN) != 0);

        load_state = !new_fan_load_state;   // invert (ACTIVE LOW ---- ACTIVE HIGH)
    }
    return load_state;
}



uint16_t batteryAdcVal(void)
{
    DL_ADC12_startConversion(ADC12_0_INST);

    while (false == gCheckADC) {
        __WFE();
    }

    gAdcResult = DL_ADC12_getMemResult(ADC12_0_INST, DL_ADC12_MEM_IDX_0);


    gCheckADC = false;
    DL_ADC12_enableConversions(ADC12_0_INST);

    return gAdcResult;
}

uint8_t calculateBatteryPercent(float voltage)
{
    if(voltage >= 4.20f)
        return 100;

    if(voltage <= 3.00f)
        return 0;

    return (uint8_t)(
        ((voltage - 0.08f -
                3.00f) * 100.0f) /
        (4.20f - 3.00f));
}


uint8_t buildStatusByte(void)
{
    return
        (utilityPresent << 0) |
        (acDisplayState  << 1) |
        (refDisplayState << 2) |
        (lpDisplayState  << 3) |
        (fanDisplayState << 4);
}


volatile uint8_t txData = 0;

void UART_SendString(const char *str)
{
    if(!espAlive)
        return;

    enableEspUartTx();

    while (*str)
    {
        DL_UART_Main_transmitDataBlocking(
                Putty_uart_INST,
            *str++);

    }
}

//void writeBitmapState(uint16_t x,
//                      uint16_t y,
//                      const uint8_t *bitmap,
//                      uint16_t width,
//                      uint16_t height,
//                      uint16_t fgColor,
//                      uint16_t bgColor,
//                      bool state)
//{
//    uint16_t color;
//
//    if(state)
//        color = fgColor;      // draw icon
//    else
//        color = bgColor;      // erase icon
//
//    for(uint16_t row = 0; row < height; row++)
//    {
//        for(uint16_t col = 0; col < width; col++)
//        {
//            uint16_t byteIndex = row * ((width + 7) / 8) + col / 8;
//
//            if(bitmap[byteIndex] & (0x80 >> (col & 7)))
//            {
//                LCD_DrawPixel(x + col,
//                              y + row,
//                              color);
//            }
//        }
//    }
//}

#define UART_TX_DELAY (320000)

int main(void)
{
    SYSCFG_DL_init();

    disableEspUartTx();

    delay_cycles(UART_TX_DELAY);

    util = readUtility();

    utilityPresent = util;
    prevUtility = util;

    WifiRelayState = 0;

    // get state of loads
    acUnitState = readLoad(Air_Conditioner);
    refUnitState = readLoad(Refrigerator);
    lpUnitState = readLoad(Light_Point);
    fanUnitState = readLoad(Fan_Point);


//    loadState = readLoad();

    // init buffer
    for (int i = 0; i < LOAD_BUFFER_SIZE; i++)
    {
        acLoadBuffer  [i]  = acUnitState;
        refLoadBuffer [i]  = refUnitState;
        lpLoadBuffer  [i]  = lpUnitState;
        fanLoadBuffer [i]  = fanUnitState;
//        loadBuffer[i] = loadState;
    }
    desiredAcState = acDisplayState = prevStableAcState = stableAcState  = acUnitState;
    desiredRefState = refDisplayState = prevStableRefState = stableRefState = refUnitState;
    desiredLpState = lpDisplayState = prevStableLPState = stableLPState  = lpUnitState;
    desiredFanState = fanDisplayState = prevStableFanState = stableFanState = fanUnitState;

    // enable needed interrupts
    NVIC_EnableIRQ(GPIOA_INT_IRQn);
    NVIC_EnableIRQ(GPIOB_INT_IRQn);
    NVIC_EnableIRQ(SPI0_INT_IRQn);
    NVIC_EnableIRQ(SPI1_INT_IRQn);
    NVIC_EnableIRQ(TIMG7_INT_IRQn);
    NVIC_EnableIRQ(TIMA0_INT_IRQn);
    NVIC_EnableIRQ(ADC12_0_INST_INT_IRQN);
    NVIC_EnableIRQ(UART0_INT_IRQn);

    gCheckADC = false;

    // methods to start lcd
    start_lcd();
    delay_cycles(300);

    // draw page for office use
    draw_prof_ale_office_page(WifiRelayState);

    // turn on backlight
    DL_TimerG_setCaptureCompareValue(BACKLIGHT_CONTROL_INST, 900, DL_TIMER_CC_1_INDEX);


    // initialize LoadStates on the display
    if (acDisplayState) writeOnState(ac_x, ac_y,STATE_SCALE);
    else                writeOffState(ac_x, ac_y, STATE_SCALE);

    if (refDisplayState) writeOnState(ref_x, ref_y, STATE_SCALE);
    else                writeOffState(ref_x, ref_y, STATE_SCALE);

    if (lpDisplayState) writeOnState(lp_x, lp_y, STATE_SCALE);
    else                writeOffState(lp_x, lp_y, STATE_SCALE);

    if (fanDisplayState) writeOnState(fan_x, fan_y, STATE_SCALE);
    else                writeOffState(fan_x, fan_y, STATE_SCALE);

    DL_ADC12_startConversion(ADC12_0_INST);


    while (1)
    {
        batteryADCvalue = batteryAdcVal();
        actualBatteryVoltage = getBatteryVoltage(batteryADCvalue);
        batteryPercent = calculateBatteryPercent(actualBatteryVoltage);

        loadControlFromUart();

        if(sendStatusUpdate)
        {
            sendStatusUpdate = false;

            if(espAlive)
            {
                uint8_t statusByte = 0;

                statusByte |= utilityPresent << 0;
                statusByte |= acDisplayState << 1;
                statusByte |= refDisplayState << 2;
                statusByte |= lpDisplayState << 3;
                statusByte |= fanDisplayState << 4;

                snprintf(uartBuffer,
                         sizeof(uartBuffer),
                         "%u,%u\r\n",
                         statusByte,
                         batteryPercent);

                UART_SendString(uartBuffer);
            }
        }

        // sample data points wile utility is present
        if (utilityPresent)
        {
            acRaw_load_state = readLoad(Air_Conditioner);
            refRaw_load_state = readLoad(Refrigerator);
            lpRaw_load_state = readLoad(Light_Point);
            fanRaw_load_state = readLoad(Fan_Point);

//            raw_load_state = readLoad();


            acLoadBuffer[loadIndex] = acRaw_load_state;
            refLoadBuffer[loadIndex] = refRaw_load_state;
            lpLoadBuffer[loadIndex] = lpRaw_load_state;
            fanLoadBuffer[loadIndex] = fanRaw_load_state;

//            loadBuffer[loadIndex] = raw_load_state;
            loadIndex = (loadIndex + 1) % LOAD_BUFFER_SIZE;

            stableAcState = getMajorityState(Air_Conditioner);
            stableRefState = getMajorityState(Refrigerator);
            stableLPState = getMajorityState(Light_Point);
            stableFanState = getMajorityState(Fan_Point);
//            stableLoadState = getMajorityState();

            // detect mechanical switch change
            if (stableAcState != prevStableAcState)
            {
                setLoadStateOnce(Air_Conditioner, stableAcState);
            }
            if (stableRefState != prevStableRefState)
            {
                setLoadStateOnce(Refrigerator, stableRefState);
            }
            if (stableLPState != prevStableLPState)
            {
                setLoadStateOnce(Light_Point, stableLPState);
                recoverDisplayAfterRelayMech();
            }
            if (stableFanState != prevStableFanState)
            {
                setLoadStateOnce(Fan_Point, stableFanState);
            }


        }

        // handle utility events, (going and restoration events)

        if (evt_utility_falling)
        {
            evt_utility_falling = false;
            utilityPresent = 0;

            // hold on to the last correct state and use to update staleLoadState
            stableAcState = getMajorityState(Air_Conditioner);
            stableRefState = getMajorityState(Refrigerator);
            stableLPState = getMajorityState(Light_Point);
            stableFanState = getMajorityState(Fan_Point);

            setLoadStateOnce(Air_Conditioner, stableAcState);
            setLoadStateOnce(Refrigerator, stableRefState);
            setLoadStateOnce(Light_Point, stableLPState);
            setLoadStateOnce(Fan_Point, stableFanState);
        }
        // utility restoration event
        if (evt_utility_rising)
        {
            evt_utility_rising = false;
            utilityPresent = 1;

            uint8_t tries = 0;

            // check displayState available upon utility restoration and use to update loadState
            while (tries < 8)
            {
                uint8_t actualAC_state = readLoad(Air_Conditioner);
                uint8_t actualREF_state = readLoad(Refrigerator);
                uint8_t actualLP_state = readLoad(Light_Point);
                uint8_t actualFAN_state = readLoad(Fan_Point);
//                uint8_t actual = readLoad();

                if (actualAC_state == acDisplayState && actualREF_state == refDisplayState && actualLP_state == lpDisplayState && actualFAN_state == fanDisplayState)
                    break;    // success

//                if (actual == displayState)
//                    break;  // success

                // toggle relay
                acRelayState  = !acRelayState;
                refRelayState = !refRelayState;
                lpRelayState  = !lpRelayState;
                fanRelayState  = !fanRelayState;

//                relay_coil_state = !relay_coil_state;

                if (acRelayState)     {DL_GPIO_setPins(Control_port_ac_ctrl_relay_PORT, Control_port_ac_ctrl_relay_PIN); delay_cycles(delay_t); recoverDisplayAfterRelay();}
                else                  {DL_GPIO_clearPins(Control_port_ac_ctrl_relay_PORT, Control_port_ac_ctrl_relay_PIN); delay_cycles(delay_t); recoverDisplayAfterRelay();}

                if (refRelayState)    {DL_GPIO_setPins(Control_port_ref_ctrl_relay_PORT, Control_port_ref_ctrl_relay_PIN); delay_cycles(delay_t); recoverDisplayAfterRelay();}
                else                  {DL_GPIO_clearPins(Control_port_ref_ctrl_relay_PORT, Control_port_ref_ctrl_relay_PIN); delay_cycles(delay_t); recoverDisplayAfterRelay();}

                if (lpRelayState)     {DL_GPIO_setPins(Control_port_lp_ctrl_relay_PORT, Control_port_lp_ctrl_relay_PIN); delay_cycles(delay_t); recoverDisplayAfterRelay();}
                else                  {DL_GPIO_clearPins(Control_port_lp_ctrl_relay_PORT, Control_port_lp_ctrl_relay_PIN); delay_cycles(delay_t); recoverDisplayAfterRelay();}

                if (fanRelayState)    {DL_GPIO_setPins  (Control_port_fan_ctrl_relay_PORT, Control_port_fan_ctrl_relay_PIN); delay_cycles(delay_t); recoverDisplayAfterRelay();}
                else                  {DL_GPIO_clearPins(Control_port_fan_ctrl_relay_PORT, Control_port_fan_ctrl_relay_PIN); delay_cycles(delay_t); recoverDisplayAfterRelay();}


                delay_cycles(250000);  // slightly longer for stability
                tries++;
            }

            setLoadStateOnce(Air_Conditioner, acDisplayState);
            setLoadStateOnce(Refrigerator, refDisplayState);
            setLoadStateOnce(Light_Point, lpDisplayState);
            setLoadStateOnce(Fan_Point, fanDisplayState);

            restoreIgnore = 24;   // give time before resuming feedback
        }

        // touch handlers

        if (touch_event)
        {
            touch_event = false;

            if ((x != 0) && (y != 4095))
            {
                if (pointInBox(x, y, ac_x1, ac_x2, ac_y1, ac_y2))     // AC TOUCH CONTROL
                {
                    delay_ms(500);
                    setLoadStateOnce(Air_Conditioner, !desiredAcState);

                    // toggle relay statw
                    acRelayState = !acRelayState;

                    if (acRelayState) {DL_GPIO_setPins(Control_port_ac_ctrl_relay_PORT, Control_port_ac_ctrl_relay_PIN); delay_cycles(delay_t); recoverDisplayAfterRelay();}
                    else                  {DL_GPIO_clearPins(Control_port_ac_ctrl_relay_PORT, Control_port_ac_ctrl_relay_PIN); delay_cycles(delay_t); recoverDisplayAfterRelay();}
                }
                if (pointInBox(x, y, ref_x1, ref_x2, ref_y1, ref_y2))       // REFRIGERATOR TOUCH CONTROL
                {
                    delay_ms(500);
                    setLoadStateOnce(Refrigerator, !desiredRefState);

                    // toggle relay statw
                    refRelayState = !refRelayState;

                    if (refRelayState) {DL_GPIO_setPins(Control_port_ref_ctrl_relay_PORT, Control_port_ref_ctrl_relay_PIN); delay_cycles(delay_t); recoverDisplayAfterRelay();}
                    else             {DL_GPIO_clearPins(Control_port_ref_ctrl_relay_PORT, Control_port_ref_ctrl_relay_PIN); delay_cycles(delay_t); recoverDisplayAfterRelay();}
                }
                if (pointInBox(x, y, lp_x1, lp_x2, lp_y1, lp_y2))          // LIGHT POINT TOUCH CONTROL
                {
                    delay_ms(500);
                    setLoadStateOnce(Light_Point, !desiredLpState);

                    // toggle relay statw
//                    relay_coil_state = !relay_coil_state;
                    lpRelayState = !lpRelayState;

                    if (lpRelayState) {DL_GPIO_setPins(Control_port_lp_ctrl_relay_PORT, Control_port_lp_ctrl_relay_PIN); delay_cycles(delay_t); recoverDisplayAfterRelay();}
                    else            {DL_GPIO_clearPins(Control_port_lp_ctrl_relay_PORT, Control_port_lp_ctrl_relay_PIN); delay_cycles(delay_t); recoverDisplayAfterRelay();}
                }
                if (pointInBox(x, y, fp_x1, fp_x2, fp_y1, fp_y2))          // FAN POINT TOUCH CONTROL
                {
                    delay_ms(500);
                    setLoadStateOnce(Fan_Point, !desiredFanState);

                    // toggle relay statw
//                    relay_coil_state = !relay_coil_state;
                    fanRelayState = !fanRelayState;

                    if (fanRelayState) {DL_GPIO_setPins(Control_port_fan_ctrl_relay_PORT, Control_port_fan_ctrl_relay_PIN); delay_cycles(delay_t); recoverDisplayAfterRelay();}
                    else               {DL_GPIO_clearPins(Control_port_fan_ctrl_relay_PORT, Control_port_fan_ctrl_relay_PIN); delay_cycles(delay_t); recoverDisplayAfterRelay();}
                }
                if (pointInBox(x, y, wif_x1, wif_x2, wif_y1, wif_y2))          // WIFI CONTROL
                {
                    delay_ms(500);
                    setLoadStateOnce(Wifi_ctrl, !desiredWifiState);

                    // toggle relay statw
//                    relay_coil_state = !relay_coil_state;
                    WifiRelayState = !WifiRelayState;

                    if (WifiRelayState) {DL_GPIO_setPins(Control_port_wifi_ctrl_PORT, Control_port_wifi_ctrl_PIN); delay_cycles(delay_t); recoverDisplayAfterRelay();}
                    else            {DL_GPIO_clearPins(Control_port_wifi_ctrl_PORT, Control_port_wifi_ctrl_PIN); delay_cycles(delay_t); recoverDisplayAfterRelay();}
                }
            }
        }

        // sync with display

        if (restoreIgnore > 0)
        {
            restoreIgnore--;
        }
        if (utilityPresent && restoreIgnore == 0) // ******
        {
            // sync air conditioner state to display
            if (acDisplayState != stableAcState)
            {
                setLoadStateOnce(Air_Conditioner, stableAcState);
            }
            //sync refrigerator state to display
            if (refDisplayState != stableRefState)
            {
                setLoadStateOnce(Refrigerator, stableRefState);
            }
            // sync light point state to display
            if (lpDisplayState != stableLPState)
            {
                setLoadStateOnce(Light_Point, stableLPState);
            }
            // sync fan point state to display
            if (fanDisplayState != stableFanState)
            {
                setLoadStateOnce(Fan_Point, stableFanState);
            }
        }

        // handle touch release

        bool still_pressed =
            (DL_GPIO_readPins(GPIO_Touch_IRQ_PORT_PORT, GPIO_Touch_IRQ_PORT_GPIO_Touch_IRQ_PIN_PIN) == 0);

        processPendingDisplayUpdates();

        if (!still_pressed)
            touch_busy = false;
    }
}

// ISRs below

void GROUP1_IRQHandler(void)
{
    DL_Interrupt_getPendingGroup(DL_INTERRUPT_GROUP_1);

    uint8_t util = readUtility();

    if ((prevUtility == 1) && (util == 0))
        evt_utility_falling = true;

    if ((prevUtility == 0) && (util == 1))
        evt_utility_rising = true;

    prevUtility = util;

    // touch irq pin for TFT display's touch
    uint32_t status = DL_GPIO_getEnabledInterruptStatus(GPIO_Touch_IRQ_PORT_PORT, GPIO_Touch_IRQ_PORT_GPIO_Touch_IRQ_PIN_PIN);

    DL_GPIO_clearInterruptStatus(GPIO_Touch_IRQ_PORT_PORT, status);

    bool pressed = (DL_GPIO_readPins(GPIO_Touch_IRQ_PORT_PORT, GPIO_Touch_IRQ_PORT_GPIO_Touch_IRQ_PIN_PIN) == 0);

    if (pressed && !touch_busy)
    {
        touch_busy = true;
        touch_waiting = true;
        touch_timer_ticks = 0;

        DL_TimerG_startCounter(READ_TOUCH_TIMER_INST);
    }
}

/*timer ISR for touch, handles reading x, y coordinates after touch has been detected
    by the IRQ pin of the display module in the Group1_INST interrupt handler
*/

void READ_TOUCH_TIMER_INST_IRQHandler(void)
{
    DL_TimerG_clearInterruptStatus(READ_TOUCH_TIMER_INST,
                                   DL_TIMERG_INTERRUPT_CC0_UP_EVENT);

    if (touch_waiting)
    {
        touch_timer_ticks++;

        if (touch_timer_ticks >= 10)
        {
            x = readTouchCoord(0xD0);   // get x position
            y = readTouchCoord(0x90);   // get y position

            touch_event = true;

            touch_waiting = false;
            DL_TimerG_stopCounter(READ_TOUCH_TIMER_INST);
        }
    }
}
// handle backlight interrupts
void BACKLIGHT_CONTROL_INST_IRQHandler(void){
    DL_TimerG_clearInterruptStatus(BACKLIGHT_CONTROL_INST, DL_TIMER_INTERRUPT_CC1_UP_EVENT);
}

// handle any SPI pending interrupt for touch
void SPI_TOUCH_INST_IRQHandler(void)
{
    uint32_t pending = DL_SPI_getPendingInterrupt(SPI_TOUCH_INST);
    DL_SPI_clearInterruptStatus(SPI_TOUCH_INST, pending);
}

// handle any SPI pending interrupt for display
void SPI_LCD_INST_IRQHandler(void)
{
    uint32_t pending = DL_SPI_getPendingInterrupt(SPI_LCD_INST);

    DL_SPI_clearInterruptStatus(SPI_LCD_INST,
        pending | (DL_SPI_INTERRUPT_PARITY_ERROR |
                   DL_SPI_INTERRUPT_RX_OVERFLOW |
                   DL_SPI_INTERRUPT_RX_TIMEOUT |
                   DL_SPI_INTERRUPT_RX_FULL |
                   DL_SPI_INTERRUPT_TX_EMPTY));

}

void ADC12_0_INST_IRQHandler(void)
{
    switch (DL_ADC12_getPendingInterrupt(ADC12_0_INST)) {
        case DL_ADC12_IIDX_MEM0_RESULT_LOADED:
            gCheckADC = true;
            break;
        default:
            break;
    }
}

void Putty_uart_INST_IRQHandler(void)
{
    switch(DL_UART_Main_getPendingInterrupt(Putty_uart_INST))
    {
        case DL_UART_IIDX_RX:
        {
            cmd =
                DL_UART_Main_receiveData(Putty_uart_INST);

            if(cmd == ESP_HEARTBEAT)
            {
                espAlive = true;
                espTimeoutSeconds = ESP_TIMEOUT_SECONDS;
                enableEspUartTx();
                break;
            }

            if(!espAlive)
                break;

            switch(cmd)
            {
                case 1:
                    acToggleRequest = true;
                    break;

                case 2:
                    refToggleRequest = true;
                    break;

                case 3:
                    lightToggleRequest = true;
                    break;

                case 4:
                    fanToggleRequest = true;
                    break;
            }

            break;
        }

        default:
            break;
    }
}
void one_sec_timer_INST_IRQHandler(void)
{
    DL_TimerA_clearInterruptStatus(one_sec_timer_INST, DL_TIMERA_INTERRUPT_CC0_UP_EVENT);

    DL_GPIO_togglePins(GPIO_test_LEDs_PORT, GPIO_test_LEDs_My_Pin1_Blue_PIN);

    if(espTimeoutSeconds > 0)
    {
        espTimeoutSeconds--;
    }
    else
    {
        espAlive = false;
        disableEspUartTx();
    }

    sendStatusUpdate = true;
}
