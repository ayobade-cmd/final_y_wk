/*
 * prof_ale_office.h
 *
 *  Created on: May 19, 2026
 *      Author: Joshua
 */

#ifndef PAGE_HANDLERS_PROF_ALE_OFFICE_H_
#define PAGE_HANDLERS_PROF_ALE_OFFICE_H_


/*
 * provide a page to represent office where system is tested in SESE, FUTA
 * ______________________________________
 * | -uti_log-  |  -wless-  | -charging  |
 *  _____________________________________
 * |     AC Logo      |   Ref. Logo      |
 * | AC text widget   | Ref text widget  |
 * ||SWITCH| STATE:\\\||SWITCH| STATE:\\\|                                   |
 * |_____________________________________|
 * |    Light Point Logo|  fan  |        |
 * |  Lighting widget   |  wid. |        |
 * | |SWITCH| STATE:\\\ |  sta  |        |
 * |____________________|_____-wifi_logo-|
 *
 */
void draw_prof_ale_office_page(bool wifi_state)
{
    fill_bufferWithBlack();

    // ================= TOP STATUS BAR =================
    lcd_fillRect(1, 1, 318, 19, text_color);

//    drawGUIlogo2buffer(10, 2, 4, 2);     // utility
//    drawGUIlogo2buffer(120, 2, 3, 2);    // wireless
//    drawGUIlogo2buffer(250, 2, 2, 2);    // charging

    lcd_fillRect(1, 22, 319, 1, 0xFFFF);

    // ================= MAIN TOP CONTAINER =================
    lcd_drawRect(1, 24, 318, 105, 0xFFFF);

    // center divider
    lcd_fillRect(159, 24, 1, 105, 0xFFFF);

    // ================= AC SECTION =================
//    drawGUIlogo2buffer(45, 40, 6, 4);
    drawBitmap2Buffer(48, 30, 0, 2);

    drawString2Buffer(39, 82, "AC UNIT", 2);

    lcd_drawTopRoundRect(10, 103, 142, 25, text_color);
    drawString2Buffer(15, 109, "STATE: ", 2.5);

    drawString2Buffer(108, 109, "OFF", 2.5);

    // ================= REFRIGERATOR SECTION =================
    drawBitmap2Buffer(200, 30, 1, 2);

    drawString2Buffer(168, 82, "REFRIGERATOR", 2);

//    lcd_drawRect(180, 105, 55, 18, text_color);
    lcd_drawTopRoundRect(167, 103, 142, 25, text_color);
    drawString2Buffer(172, 109, "STATE: ", 2.5);

    drawString2Buffer(262, 109, "OFF", 2.5);

    // ================= LOWER CONTAINER =================
//    lcd_drawRect(1, 132, 318, 107, text_color);
//    lcd_drawRect(208, 132, 1, 105, text_color);
//
//    // lighting logo
//    drawBitmap2Buffer(100, 148, 4, 2);
//    drawBitmap2Buffer(72, 148, 2, 2);
//    // text
//    drawString2Buffer(32, 188, "LIGHT POINT", 2);
//
//    // switch
////    lcd_drawRect(95, 212, 60, 18, text_color);
//    lcd_drawTopRoundRect(24, 212, 142, 25, text_color);
//    drawString2Buffer(30, 219, "STATE: ", 2.5);
//
//    // state
//    drawString2Buffer(120, 219, "OFF", 2.5);

    lcd_drawRect(1, 132, 318, 107, text_color);
    lcd_drawRect(158, 132, 1, 105, text_color);
    lcd_drawRect(245, 132, 1, 105, text_color);

    // lighting logo
    drawBitmap2Buffer(168, 148, 4, 2); // fan
    drawBitmap2Buffer(56, 148, 2, 2); // wifi
    // text
    drawString2Buffer(12, 188, "LIGHT POINT", 2);
    drawString2Buffer(165, 188, "FAN IS", 2);
    // switch
//    lcd_drawRect(95, 212, 60, 18, text_color);
    lcd_drawTopRoundRect(4, 212, 142, 25, text_color);
    drawString2Buffer(10, 219, "STATE: ", 2.5);

    // state
    drawString2Buffer(100, 219, "OFF", 2.5); //LP
    drawString2Buffer(180, 210, "OFF", 2.5); //fan

    // wifi logo bottom-right
    if (wifi_state) drawBitmap2Buffer(250, 184, 3, 2);

    //wifi
    drawString2Buffer(255, 153, "WI-FI", 2);



    flushBuffer2Disp();
}


#endif /* PAGE_HANDLERS_PROF_ALE_OFFICE_H_ */
