/*
 * page_zero.h
 *
 *  Created on: Oct 8, 2025
 *      Author: Joshua
 */

#ifndef PAGE_HANDLERS_PAGE_ZERO_H_
#define PAGE_HANDLERS_PAGE_ZERO_H_



/*
 * provides a welcome page feel for the GUI,
 * users can select the device to connect to in cases where several devices are connected to GUI
 * provides a progress bar to show the state of connection to system
 * system goes to sleep by coming to this page also
 *  ____________________________________
 * |   PREMAUDA   (lg font)             |
 * |        Designs & Systems(moderate) |
 * |                                    |
 * | Connecting to __product__          |
 * |                                    |
 * | |_connection_progress bar_|        |
 * |                                    |
 * |____________________________________|
 */
void page_zero_helper(void){
    lcd_setAddrWindow(0, 0, 319, 239);
    fill_bufferWithBlack();
    drawString2Buffer(45, 35, "PREMAUDA", 5);
    drawString2Buffer(80, 90, "Designs & Systems", 2);

    drawString2Buffer(10, 190,  "Connecting to ProCI", 1.5);

    lcd_drawRect(10, 220, 300, 10, 0xFFFF);

    flushColorBuffer2Disp();
    lcd_fillRectGradual(11, 221, 298, 10, 0xA145, 10);

    lcd_drawStringDIR(10, 190, "Connecting to ProCI", all_bg, all_bg, 1.5);

    lcd_drawStringDIR(10, 190, "Connected to ProCI", 0xA145, 0x87E0, 1.5);

    delay_ms(8);

    lcd_drawStringDIR(20, 150, "Touch anywhere to start!!", 0xA145, 0x87E0, 2);


}

#endif /* PAGE_HANDLERS_PAGE_ZERO_H_ */
