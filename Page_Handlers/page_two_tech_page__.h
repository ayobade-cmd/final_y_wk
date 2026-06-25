/*
 * page_two(tech_page).h
 *
 *  Created on: Oct 8, 2025
 *      Author: Joshua
 */
#ifndef PAGE_HANDLERS_PAGE_TWO_TECH_PAGE__H_
#define PAGE_HANDLERS_PAGE_TWO_TECH_PAGE__H_


//#include <added_files/special_fnxs.h>


void tech_page_helper(void){
    lcd_fillRect(0, 26, 319, 162, 0x0000);
    lcd_fillRect(159, 39, 1, 151, 0xFFFF);
    lcd_fillRect(114, 38, 92, 1, 0xFFFF);
    drawString2Buffer(115, 30, "Technician Page", 1);
    drawString2Buffer(0, 45, "Bus Volt.:", 1);

    drawString2Buffer(0, 72, "Chg. Cur.:", 1);

    drawString2Buffer(0, 99, "Dis. Cur.:", 1);

    drawString2Buffer(0, 126, "MCU Curr.:", 1);

    drawString2Buffer(0, 153, "PCB Temp.:", 1);

    drawString2Buffer(0, 180, "DA I-Cur.:", 1);

    drawString2Buffer(163, 45, "DA L_Cur.:", 1);

    drawString2Buffer(163, 72, "PFC Curr.:", 1);

    drawString2Buffer(163, 99, "LD_D Cur.:", 1);

    drawString2Buffer(163, 126, "AC Volt.:", 1);

    drawString2Buffer(163, 153, "Ref Vol.:", 1);

    drawString2Buffer(163, 180, "VCC Mon.:", 1);


    flushBuffer2Disp();
}





#endif /* PAGE_HANDLERS_PAGE_TWO_TECH_PAGE__H_ */
