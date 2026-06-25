
#include "ti_msp_dl_config.h"
#include "string.h"
#include <stdio.h>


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
 
/* ================= CONFIG ================= */
#define LOAD_BUFFER_SIZE 180

/* ================= GLOBAL STATES ================= */

uint8_t loadState = 0;
uint8_t stableLoadState = 0;
uint8_t prevStableLoadState = 0;

uint8_t displayState = 0;
uint8_t desiredState = 0;

uint8_t relay_coil_state = 0;

uint8_t utilityPresent = 1;
uint8_t prevUtility = 1;

volatile bool evt_utility_rising = false;
volatile bool evt_utility_falling = false;

volatile uint8_t restoreIgnore = 0;
uint8_t util, raw_load_state;

// array for load state to contain load state

uint8_t loadBuffer[LOAD_BUFFER_SIZE];
uint8_t loadIndex = 0;

// defines for touch

volatile bool touch_busy = false;
volatile bool touch_waiting = false;
volatile bool touch_event = false;

volatile uint16_t touch_timer_ticks = 0;
volatile uint16_t x = 0, y = 0;

// ui functions for main, others are in added_files

void writeOffState(void){
//    lcd_drawStringDIR(155, 90, "ON",  all_bg, all_bg, 2);
//    lcd_drawStringDIR(155, 90, "OFF", text_color, all_bg, 2);
}

void writeOnState(void){
//    lcd_drawStringDIR(155, 90, "OFF", all_bg, all_bg, 2);
//    lcd_drawStringDIR(155, 90, "ON",  text_color, all_bg, 2);
}

bool pointInBox(uint16_t x, uint16_t y, uint16_t x1, uint16_t x2, uint16_t y1, uint16_t y2)
{
    return ((x >= x1 && x <= x2) && (y >= y1 && y <= y2));
}

// get the best state the load has been before utility was taken

uint8_t getMajorityState(void)
{
    uint8_t ones = 0;

    for (int i = 0; i < LOAD_BUFFER_SIZE; i++)
        if (loadBuffer[i]) ones++;

    return (ones > (LOAD_BUFFER_SIZE / 2)) ? 1 : 0;
}

/* ================= ADD THIS FUNCTION ================= */
uint8_t readUtility(void)
{
    uint8_t raw =
        (DL_GPIO_readPins(Input_Pin_port_PORT,
                          Input_Pin_port_utility_state_PIN) != 0);

    return !raw;   // invert here (ACTIVE LOW ---- ACTIVE HIGH)
}

uint8_t readLoad(void)
{
    uint8_t new_load =
        (DL_GPIO_readPins(Input_Pin_port_PORT,
                          Input_Pin_port_load_state_PIN) != 0);

    return !new_load;   // invert (ACTIVE LOW ---- ACTIVE HIGH)
}

int main(void)
{
    SYSCFG_DL_init();

    util = readUtility();

    utilityPresent = util;
    prevUtility = util;

    loadState = readLoad();

    // init buffer
    for (int i = 0; i < LOAD_BUFFER_SIZE; i++)
    {
        loadBuffer[i] = loadState;
    }

    stableLoadState = loadState;
    prevStableLoadState = loadState;

    displayState = loadState;
    desiredState = loadState;

    // enable needed interrupts
    NVIC_EnableIRQ(GPIOA_INT_IRQn);
    NVIC_EnableIRQ(GPIOB_INT_IRQn);
    NVIC_EnableIRQ(SPI0_INT_IRQn);
    NVIC_EnableIRQ(SPI1_INT_IRQn);
    NVIC_EnableIRQ(TIMG7_INT_IRQn);

    // methods to start lcd
    start_lcd();
    delay_cycles(300);

//    fill_bufferWithBlack();
//    flushBuffer2Disp();

    // increase back-light
    DL_TimerG_setCaptureCompareValue(BACKLIGHT_CONTROL_INST, 900, DL_TIMER_CC_1_INDEX);

//    page_state_control();
    draw_prof_ale_office_page();

    // initialize loadState on the display
    if (displayState) writeOnState();
    else writeOffState();

//    DL_SPI_setBitRateSerialClockDivider(SPI_LCD_INST, 139);

    while (1)
    {
        // sample data points wile utility is present
        if (utilityPresent)
        {
            raw_load_state = readLoad();


            loadBuffer[loadIndex] = raw_load_state;
            loadIndex = (loadIndex + 1) % LOAD_BUFFER_SIZE;

            stableLoadState = getMajorityState();

            // detect mechanical switch change
            if (stableLoadState != prevStableLoadState)
            {
                prevStableLoadState = stableLoadState;

                //update displayState and desiredState with stableLoadState
                displayState = stableLoadState;
                desiredState = stableLoadState;

                if (displayState) writeOnState();
                else writeOffState();
            }
        }

        // handle utility events, (going and restoration events)

        if (evt_utility_falling)
        {
            evt_utility_falling = false;
            utilityPresent = 0;

            // hold on to the last correct state and use to update staleLoadState
            stableLoadState = getMajorityState();

            displayState = stableLoadState;

            if (displayState) writeOnState();
            else writeOffState();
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
                uint8_t actual = readLoad();

                if (actual == displayState)
                    break;  // success

                // toggle relay
                relay_coil_state = !relay_coil_state;

                if (relay_coil_state) DL_GPIO_setPins(GPIO_CONTROL_PORT_PORT, Control_port_relay_pin_PIN);
                else                  DL_GPIO_clearPins(GPIO_CONTROL_PORT_PORT, Control_port_relay_pin_PIN);

                delay_cycles(250000);  // slightly longer for stability
                tries++;
            }

            // force all states to allign to display, during normal operatiuon
            desiredState = displayState;
            loadState = displayState;
            stableLoadState = displayState;
            prevStableLoadState = displayState;

            if (displayState) writeOnState();
            else writeOffState();

            restoreIgnore = 24;   // give time before resuming feedback
        }

        // touch handlers

        if (touch_event)
        {
            touch_event = false;

            if ((x != 0) && (y != 4095))
            {
                if (pointInBox(x, y, 2895, 3293, 686, 925))
                {
                    desiredState = !desiredState;
                    displayState = desiredState;

                    if (displayState) writeOnState();
                    else writeOffState();

                    // toggle relay statw
                    relay_coil_state = !relay_coil_state;

                    if (relay_coil_state) DL_GPIO_setPins(GPIO_CONTROL_PORT_PORT, Control_port_relay_pin_PIN);

                    else                  DL_GPIO_clearPins(GPIO_CONTROL_PORT_PORT, Control_port_relay_pin_PIN);
                }
            }
        }

        // sync with display

        if (restoreIgnore > 0)
        {
            restoreIgnore--;
        }
        else if (utilityPresent && restoreIgnore == 0)
        {
            if (displayState != stableLoadState)
            {
                displayState = stableLoadState;

                if (displayState) writeOnState();
                else writeOffState();
            }
        }

        // handle touch release

        bool still_pressed =
            (DL_GPIO_readPins(GPIO_Touch_IRQ_PORT_PORT, GPIO_Touch_IRQ_PORT_GPIO_Touch_IRQ_PIN_PIN) == 0);

        if (!still_pressed)
            touch_busy = false;
    }
}
//#include "lvgl.h"
//
//static lv_obj_t * btn;
//static lv_obj_t * label;
//
///* =========================
//   LVGL DISPLAY FLUSH
//   ========================= */
//void my_disp_flush(lv_display_t * disp,
//                   const lv_area_t * area,
//                   uint8_t * px_map)
//{
//    uint16_t w = area->x2 - area->x1 + 1;
//    uint16_t h = area->y2 - area->y1 + 1;
//
//    uint16_t * color_p = (uint16_t *)px_map;
//
//    lcd_setAddrWindow(area->x1, area->y1,
//                      area->x2, area->y2);
//
//    DC_DATA();
//    CS_LOW();
//
//    for(uint32_t i = 0; i < (w * h); i++)
//    {
//        uint16_t c = color_p[i];
//
//        uint8_t hi = c >> 8;
//        uint8_t lo = c & 0xFF;
//
//        spi_transfer_lcd(hi);
//        spi_transfer_lcd(lo);
//    }
//
//    CS_HIGH();
//
//    lv_display_flush_ready(disp);
//}
//
///* =========================
//   TOUCH INPUT
//   ========================= */
//void my_touch_read(lv_indev_t * indev, lv_indev_data_t * data)
//{
//    uint16_t x = readTouchCoord(0xD0);
//    uint16_t y = readTouchCoord(0x90);
//
//    /* crude touch detect */
//    if(x > 100 && y > 100)
//    {
//        data->state = LV_INDEV_STATE_PRESSED;
//
//        data->point.x = x / 12;
//        data->point.y = y / 16;
//    }
//    else
//    {
//        data->state = LV_INDEV_STATE_RELEASED;
//    }
//}
//
///* =========================
//   BUTTON EVENT
//   ========================= */
//static void btn_event_cb(lv_event_t * e)
//{
//    lv_label_set_text(label, "Button Pressed!");
//}
//
///* =========================
//   LVGL UI
//   ========================= */
//void lvgl_create_ui(void)
//{
//    btn = lv_button_create(lv_screen_active());
//
//    lv_obj_set_size(btn, 140, 60);
//
//    lv_obj_center(btn);
//
//    lv_obj_add_event_cb(btn,
//                        btn_event_cb,
//                        LV_EVENT_CLICKED,
//                        NULL);
//
//    label = lv_label_create(btn);
//
//    lv_label_set_text(label, "Press Me");
//
//    lv_obj_center(label);
//}
//
//
//int main(void)
//{
//    SYSCFG_DL_init();
//
//    start_lcd();
//
//
//
//    static lv_display_t * disp;
//
//    disp = lv_display_create(320, 240);
//
//    lv_display_set_flush_cb(disp, my_disp_flush);
//
//    lv_display_set_buffers(disp,
//                           buf1,
//                           NULL,
//                           sizeof(buf1),
//                           LV_DISPLAY_RENDER_MODE_PARTIAL);
//
//    /* touch input */
//    lv_indev_t * indev;
//
//    indev = lv_indev_create();
//
//    lv_indev_set_type(indev,
//                      LV_INDEV_TYPE_POINTER);
//
//    lv_indev_set_read_cb(indev,
//                         my_touch_read);
//
//    /* create widgets */
//    lvgl_create_ui();
//
//    while(1)
//    {
//        lv_timer_handler();
//
//        delay_ms(5);
//    }
//}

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
