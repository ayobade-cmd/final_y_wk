/*
 * state_control.h
 *
 *  Created on: Feb 2, 2026
 *      Author: Joshua
 */

#ifndef PAGE_HANDLERS_STATE_CONTROL_H_
#define PAGE_HANDLERS_STATE_CONTROL_H_


void page_state_control(void){
    lcd_setAddrWindow(0, 0, 319, 239);
    fill_bufferWithBlack();
    drawString2Buffer(45, 35, "Light Point", 3);
    drawString2Buffer(80, 90, "State: ", 2);
    drawGUIlogo2buffer(50, 50, 6, 4);

//    drawString2Buffer(10, 190,  "Connecting to ProCI", 1.5);

    lcd_drawRect(10, 185, 84, 50, 0xFFFF);
    drawString2Buffer(15, 205, "SWITCH", 2);

    flushColorBuffer2Disp();
//    lcd_fillRectGradual(11, 221, 298, 10, 0xA145, 10);
//
//    lcd_drawStringDIR(10, 190, "Connecting to ProCI", all_bg, all_bg, 1.5);
//
//    lcd_drawStringDIR(10, 190, "Connected to ProCI", 0xA145, 0x87E0, 1.5);
//
//    delay_ms(8);
//
//    lcd_drawStringDIR(20, 150, "Touch anywhere to start!!", 0xA145, 0x87E0, 2);


}


#endif /* PAGE_HANDLERS_STATE_CONTROL_H_ */
