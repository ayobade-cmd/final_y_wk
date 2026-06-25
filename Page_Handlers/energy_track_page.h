/*
 * energy_track_page.h
 *
 *  Created on: Oct 26, 2025
 *      Author: Joshua
 */

#ifndef PAGE_HANDLERS_ENERGY_TRACK_PAGE_H_
#define PAGE_HANDLERS_ENERGY_TRACK_PAGE_H_


void energy_track_page_helper__(void){
    lcd_fillRect(0, 26, 319, 162, 0x0000);
    lcd_fillRect(159, 39, 1, 151, 0xFFFF);
    lcd_fillRect(0, 39, 319, 1, 0xFFFF);

    for (int i = 0; i < 1; i ++){
      int y_pos = 121;
      lcd_fillRect(0, y_pos, 319, 1, 0xFFFF);
      y_pos += 82;
    }

    drawString2Buffer(115, 30, "Energy Consumed", 1);

    drawString2Buffer(8, 55, "Eng._4:", 2);

    drawString2Buffer(8, 143, "Eng._3:", 2);

    drawString2Buffer(167, 55, "Eng._2:", 2);

    drawString2Buffer(167, 143, "Eng._1:", 2);

    flushBuffer2Disp();
}


#endif /* PAGE_HANDLERS_ENERGY_TRACK_PAGE_H_ */
