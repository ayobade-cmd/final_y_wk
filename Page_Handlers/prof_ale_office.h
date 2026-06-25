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
 * |         Light Point Logo            |
 * |        Lighting point widget        |
 * |         |SWITCH| STATE:\\\          |
 * |_______________________-setting_logo-|
 *
 */
void draw_prof_ale_office_page(void)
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
    lcd_drawRect(1, 132, 318, 107, text_color);

    // lighting logo
    drawBitmap2Buffer(128, 148, 2, 2);

    // text
    drawString2Buffer(88, 188, "LIGHT POINT", 2);

    // switch
//    lcd_drawRect(95, 212, 60, 18, text_color);
    lcd_drawTopRoundRect(80, 212, 142, 25, text_color);
    drawString2Buffer(86, 219, "STATE: ", 2.5);

    // state
    drawString2Buffer(176, 219, "OFF", 2.5);

    // settings logo bottom-right
    drawGUIlogo2buffer(285, 218, 5, 2);

    flushBuffer2Disp();
}


#endif /* PAGE_HANDLERS_PROF_ALE_OFFICE_H_ */
