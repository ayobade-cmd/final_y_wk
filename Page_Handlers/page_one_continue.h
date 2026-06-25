/*
 * page_one_continue.h
 *
 *  Created on: Oct 8, 2025
 *      Author: Joshua
 */
#ifndef PAGE_HANDLERS_PAGE_ONE_CONTINUE_H_
#define PAGE_HANDLERS_PAGE_ONE_CONTINUE_H_


//#include <added_files/special_fnxs.h>


void page_one_continue_helper(void){
    lcd_fillRect(0, 26, 319, 162, 0x0000);
    lcd_fillRect(159, 25, 1, 165, 0xFFFF);

    delay_cycles(1400000);

    for (int i = 0; i < 1; i ++){
      int y_pos = 107;
      lcd_fillRect(0, y_pos, 319, 1, 0xFFFF);
      y_pos += 82;
    }

    lcd_drawRect(190, 199, 57, 36, 0xFFFF);
    lcd_drawImage(214, 205, 2, 0xFFFF, 0x0000, 3);

    drawString2Buffer(8, 55, "Sys_Amp:", 2);
    drawString2Buffer(135, 55, "A", 2);

    drawString2Buffer(8, 143, "Sys_Pwr:", 2);
    drawString2Buffer(144, 143, "W", 2);

    drawString2Buffer(167, 55, "Dummy:", 2);
    drawString2Buffer(304, 55, "X", 2);

    drawString2Buffer(167, 143, "Dummy-", 2);
    drawString2Buffer(248, 143, "50 Y", 2);

    flushBuffer2Disp();
}


void update_page_1_continue(void){

    updateVal2Draw(108, 55, sys_amp, 2, sys_amp, sys_amp);
    updateVal2Draw(262, 55, dummy1, 2, dummy1, dummy1);
    updateVal2Draw(116, 143, sys_pwr, 2, sys_pwr, sys_pwr);

}


#endif /* PAGE_HANDLERS_PAGE_ONE_CONTINUE_H_ */
