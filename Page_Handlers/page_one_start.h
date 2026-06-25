/*
 * page_one_start.h
 *
 *  Created on: Oct 8, 2025
 *      Author: Joshua
 */

#ifndef PAGE_HANDLERS_PAGE_ONE_START_H_
#define PAGE_HANDLERS_PAGE_ONE_START_H_


char bat_lvl_[4];

void page_one_start_helper(void){
    fill_bufferWithBlack();
    lcd_setAddrWindow(0, 0, 319, 239);
    lcd_fillRect(0, 25, 319, 1, 0xFFFF);
    lcd_fillRect(159, 25, 1, 165, 0xFFFF);
    lcd_fillRect(0, 189, 319, 1, 0xFFFF);
    lcd_drawRectWithUnfilledBut(24, 199, 57, 36, 0xFFFF);
    lcd_drawImage(47, 200, 0, 0xFFFF, 0x0000, 2);

    for (int i = 0; i < 1; i ++){
      int y_pos = 107;
      lcd_fillRect(0, y_pos, 319, 1, 0xFFFF);
      y_pos += 82;
    }
    drawString2Buffer(35, 8, "Sys_state:", 2.5);

    drawString2Buffer(8, 55, "Bat_lvl:", 2);

    drawString2Buffer(135, 55, "%", 2);

    drawString2Buffer(8, 143, "Load_lvl:", 2);
    drawString2Buffer(144, 143, "%", 2);

    drawString2Buffer(167, 55, "AC_lvl:", 2);
    drawString2Buffer(304, 55, "V", 2);


    drawString2Buffer(167, 143, "Freq:", 2);
    drawString2Buffer(234, 143, "50Hz", 2);


    drawString2Buffer(29, 230, "INVERTER", 1);

    lcd_drawRect(256, 199, 57, 36, 0xFFFF);
    lcd_drawImage(280, 205, 1, 0xFFFF, 0x0000, 3);



    flushBuffer2Disp();
    lcd_drawStringDIR(108, 55, test, 0xA145, all_bg, 2);
//    delay_cycles(100);
    if (sleep_counter % 2 == 0) lcd_drawStringDIR(47, 220, "ON", text_color, all_bg, 1);
    else lcd_drawStringDIR(47, 220, "OFF", text_color, all_bg, 1);

}



void update_page_1(void){

//    while (page_count == 1){

        updateVal2Draw(108, 55, bat_lvl, 2, battery_status, bat_lvl);
        updateVal2Draw(262, 55, ac_lvl, 2, ac_lvl, ac_lvl);
        updateVal2Draw(116, 143, load_lvl, 2, load_lvl, load_lvl);
//    }
}


#endif /* PAGE_HANDLERS_PAGE_ONE_START_H_ */
