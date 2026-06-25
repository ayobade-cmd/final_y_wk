

void CS_LOW(void)             {DL_GPIO_clearPins(GPIO_CONTROL_PORT_PORT, GPIO_CONTROL_PORT_LCD_CS_PIN);}
void CS_HIGH(void)            {DL_GPIO_setPins(GPIO_CONTROL_PORT_PORT, GPIO_CONTROL_PORT_LCD_CS_PIN);}
void DC_COMMAND(void)         {DL_GPIO_clearPins(GPIO_CONTROL_PORT_PORT, GPIO_CONTROL_PORT_LCD_D_C_PIN);}
void DC_DATA(void)            {DL_GPIO_setPins(GPIO_CONTROL_PORT_PORT, GPIO_CONTROL_PORT_LCD_D_C_PIN);}
void RST_LOW(void)            {DL_GPIO_clearPins(GPIO_CONTROL_PORT_PORT, GPIO_CONTROL_PORT_LCD_RST_PIN);}
void RST_HIGH(void)           {DL_GPIO_setPins(GPIO_CONTROL_PORT_PORT, GPIO_CONTROL_PORT_LCD_RST_PIN);}
//void BKL_ON(void)             {DL_GPIO_setPins(GPIO_CONTROL_PORT_PORT, GPIO_CONTROL_PORT_LCD_BKL_PIN);}
//void BKL_OFF(void)            {DL_GPIO_clearPins(GPIO_CONTROL_PORT_PORT, GPIO_CONTROL_PORT_LCD_BKL_PIN);}

//void SYS_START(void)          {DL_GPIO_setPins(GPIO_CONTROL_PORT_PORT, GPIO_CONTROL_PORT_NRST_PIN);}
//
void TOUCH_CS_LOW(void)       {DL_GPIO_clearPins(GPIO_CONTROL_PORT_PORT, GPIO_CONTROL_PORT_TOUCH_CS_PIN);}
void TOUCH_CS_HIGH(void)      {DL_GPIO_setPins(GPIO_CONTROL_PORT_PORT, GPIO_CONTROL_PORT_TOUCH_CS_PIN);}
//
//void delay_ms(uint32_t ms){
//    delay_counter = ms;
//    while (delay_counter >= 0){
//        __NOP();
//        if (delay_counter <= 1){
//            break;
//        }
////        continue;
//    }
//}
void delay_ms(unsigned int ms) {
    while (ms--) delay_cycles(8000); // 8MHz MCLK
}
void SPI_resetFIFOs(SPI_Regs *spi_module) {
    DL_SPI_disable(spi_module);
//    delay_cycles(200);
//    delay_ms(120);
    DL_SPI_enable(spi_module);
//    delay_cycles(100);
//    delay_ms(120);
}

void spi_transfer_lcd(uint8_t d){
    while (DL_SPI_isTXFIFOFull(SPI_LCD_INST));  // Wait until TX FIFO has space
//    while (!DL_SPI_getRawInterruptStatus(SPI_LCD_INST, DL_SPI_INTERRUPT_TX));
    DL_SPI_transmitData8(SPI_LCD_INST, d);
//    while (!DL_SPI_isRXFIFOEmpty(SPI_LCD_INST)) {
//           (void)DL_SPI_receiveData8(SPI_LCD_INST); // Clear any residual RX data
//       }
    while (DL_SPI_isBusy(SPI_LCD_INST));
//    SPI_resetFIFOs(SPI_LCD_INST);


}
//
////////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////////////
uint8_t spi_transfer_touch(uint8_t data) {
//     Wait for TX FIFO space
//    SPI_resetFIFOs(SPI_TOUCH_INST);
    while (DL_SPI_isTXFIFOFull(SPI_TOUCH_INST));

//    transmit data
    DL_SPI_transmitData8(SPI_TOUCH_INST, data);

//     Wait until transfer completes
    while (DL_SPI_isBusy(SPI_TOUCH_INST));

//     Return received data from Touch
    return DL_SPI_receiveData8(SPI_TOUCH_INST);
}
//
//
//
uint16_t readTouchCoord(uint8_t command)
{
    uint8_t hi, lo;
    uint16_t result;

    TOUCH_CS_LOW();
    delay_cycles(40);
//    delay_ms(120);

    SPI_resetFIFOs(SPI_TOUCH_INST);
    (void)spi_transfer_touch(command);  // send command
    hi = spi_transfer_touch(0x00);      // read high byte

    lo = spi_transfer_touch(0x00);      // read low byte


    TOUCH_CS_HIGH();
    delay_cycles(40);


    result = ((hi << 8) | lo) >> 3;
    return (result & 0x0FFF);
}
//
//
void lcd_writeCmd(uint8_t cmd){
    DC_COMMAND();
//    delay_cycles(800);
//    delay_ms(80);
    CS_LOW();
//    delay_cycles(8000);
//    delay_ms(120);
    spi_transfer_lcd(cmd);
    CS_HIGH();
//    delay_cycles(8000);
//    delay_ms(50);
}
//
void lcd_writeData(uint8_t data){
    DC_DATA();
//    delay_cycles(800);
//    delay_ms(80);
    CS_LOW();
//    delay_cycles(1000);
//    delay_ms(120);
    spi_transfer_lcd(data);
//    delay_cycles(1000);
    CS_HIGH();
//    delay_cycles(1000);
//    delay_ms(50);
}
//
//
//
void spi_writeBytes(SPI_Regs *spi_module, const uint8_t *data, uint16_t len) {
    uint16_t iter;
    for (iter = 0; iter < len; iter++) {
        while (!DL_SPI_getRawInterruptStatus(spi_module, DL_SPI_INTERRUPT_TX));

        DL_SPI_transmitData8(spi_module, data[iter]);

        while (DL_SPI_isRXFIFOEmpty(spi_module) == false){
            DL_SPI_clearInterruptStatus(spi_module, DL_SPI_INTERRUPT_RX_OVERFLOW);
            (void)DL_SPI_receiveData8(spi_module);
        }
        while(DL_SPI_isBusy(spi_module));

    }
}
//
//
//
void lcd_setAddrWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1){
    lcd_writeCmd(0x2A);             //column address set
    lcd_writeData(x0 >> 8);   lcd_writeData(x0 & 0xFF);
    lcd_writeData(x1 >> 8);   lcd_writeData(x1 & 0xFF);

    lcd_writeCmd(0x2B);             // Page address set (modifies the row
    lcd_writeData(y0 >> 8);   lcd_writeData(y0 & 0xFF);
    lcd_writeData(y1 >> 8);   lcd_writeData(y1 & 0xFF);

    lcd_writeCmd(0x2C);             // write to memory (GRAM)
}
void fill_bufferWithBlack(void) {
    int y, xByte;
    for (y = 0; y < LCD_HEIGHT; y++) {
        for (xByte = 0; xByte < (LCD_WIDTH / 8); xByte++) {
            DisplayBuffer[y][xByte] = 0x00;

        }
//        delay_cycles(100);
    }
//    DL_GPIO_setPins(GPIO_test_LEDs_PORT, GPIO_test_LEDs_My_pin2_Green_PIN);

}

void drawChar2Buffer(int x, int y, char c, uint8_t size) {
    if (c < 32 || c > 127) return;
    const uint8_t *glyph = font5x7[c - 32];
//    const uint8_t *glyph = font7seg5x7[c - 32];
    int col, row, dx, dy, px, py;
    for (col = 0; col < 5; col++) {
        uint8_t line = glyph[col];
        for (row = 0; row < 7; row++) {
            bool pixelOn = line & (1 << row);

            if (pixelOn){
                // scale pixel into size by(x) size block
                for (dx = 0; dx < size; dx++) {
                    for (dy = 0; dy < size; dy++) {
                        px = x + col * size + dx;
                        py = y + row * size + dy;

                        if (((px >= 0) && (px < LCD_WIDTH)) && ((py >= 0) && (py < LCD_HEIGHT))) {
                            DisplayBuffer[py][px >> 3] |= (1 << (7 - (px & 7)));
                        }
                    }
                }
            }
        }
    }

    // Add spacing column (blank) scaled by size
    x += 5 * size;
    for (dx = 0; dx < size; dx++) {
        for (row = 0; row < 7 * size; row++) {
            px = x + dx;
            py = y + row;
            if (((px >= 0) && (px < LCD_WIDTH)) && ((py >= 0) && (py < LCD_HEIGHT))) {
                DisplayBuffer[py][px >> 3] &= ~(1 << (7 - (px & 7)));  // keep black
            }
        }
    }
}

//void drawCharColor(int x, int y, char c, float scale, uint16_t color)
//{
//    const uint8_t *glyph = font5x7[c - 32];
//
//    for (int row = 0; row < 7; row++) {
//        for (int col = 0; col < 5; col++) {
//
//            if (glyph[row] & (1 << col)) {
//
//                for (int dy = 0; dy < scale; dy++) {
//                    for (int dx = 0; dx < scale; dx++) {
//
//                        int px = x + col*scale + dx;
//                        int py = y + row*scale + dy;
//
//                        if (px < LCD_WIDTH && py < LCD_HEIGHT) {
//                            DisplayBuffer[py][px>>3] |= (1 << (7-(px&7)));
////                            ColorBuffer[py][px] = color;   //  store individual pixel color
//                        }
//                    }
//                }
//            }
//        }
//    }
//}

void drawGUIlogo2buffer(int x, int y, uint8_t index, uint8_t size){
        if (index > sizeof(gui_logo)) return;
        const uint8_t *glyph = gui_logo[index];
        int col, row, dx, dy, px, py;
        for (col = 0; col < 8; col++) {
            uint8_t line = glyph[col];
            for (row = 0; row < 8; row++) {
                bool pixelOn = line & (1 << row);

                if (pixelOn){
                    // scale pixel into size by(x) size block
                    for (dx = 0; dx < size; dx++) {
                        for (dy = 0; dy < size; dy++) {
                            px = x + col * size + dx;
                            py = y + row * size + dy;

                            if (((px >= 0) && (px < LCD_WIDTH)) && ((py >= 0) && (py < LCD_HEIGHT))) {
                                DisplayBuffer[py][px >> 3] |= (1 << (7 - (px & 7)));
                            }
                        }
                    }
                }
            }
        }

//        // Add spacing column (blank) scaled by size
//        x += 5 * size;
//        for (dx = 0; dx < size; dx++) {
//            for (row = 0; row < 7 * size; row++) {
//                px = x + dx;
//                py = y + row;
//                if (((px >= 0) && (px < LCD_WIDTH)) && ((py >= 0) && (py < LCD_HEIGHT))) {
//                    DisplayBuffer[py][px >> 3] &= ~(1 << (7 - (px & 7)));  // keep black
//                }
//            }
//        }
}

//void drawBitmap2Buffer(int x,
//                     int y,
//                     uint8_t index,
//                     uint8_t scale)
//{
//    const uint16_t *bmp = bitmaps[index];
//
//    int row, col, dx, dy;
//    int px, py;
//
//    for(row = 0; row < 16; row++)
//    {
//        // each row contains 2 uint16_t values
//        uint16_t left  = bmp[row * 2];
//        uint16_t right = bmp[row * 2 + 1];
//
//        // ===== LEFT 16 BITS =====
//        for(col = 0; col < 16; col++)
//        {
//            if(left & (1 << (15 - col)))
//            {
//                // scale pixel
//                for(dx = 0; dx < scale; dx++)
//                {
//                    for(dy = 0; dy < scale; dy++)
//                    {
//                        px = x + (col * scale) + dx;
//                        py = y + (row * scale) + dy;
//
//                        if((px >= 0 && px < LCD_WIDTH) &&
//                           (py >= 0 && py < LCD_HEIGHT))
//                        {
//                            DisplayBuffer[py][px >> 3] |=
//                                    (1 << (7 - (px & 7)));
//                        }
//                    }
//                }
//            }
//        }
//
//        // ===== RIGHT 16 BITS =====
//        for(col = 0; col < 16; col++)
//        {
//            if(right & (1 << (15 - col)))
//            {
//                // scale pixel
//                for(dx = 0; dx < scale; dx++)
//                {
//                    for(dy = 0; dy < scale; dy++)
//                    {
//                        px = x + ((col + 16) * scale) + dx;
//                        py = y + (row * scale) + dy;
//
//                        if((px >= 0 && px < LCD_WIDTH) &&
//                           (py >= 0 && py < LCD_HEIGHT))
//                        {
//                            DisplayBuffer[py][px >> 3] |=
//                                    (1 << (7 - (px & 7)));
//                        }
//                    }
//                }
//            }
//        }
//    }
//}


//void drawBitmap2Buffer(int x,
//                       int y,
//                       uint8_t index,
//                       uint8_t scale)
//{
//    const uint16_t *bmp = bitmaps[index];
//
//    int row, col, dx, dy;
//    int px, py;
//
//    for(row = 0; row < 16; row++)
//    {
//        uint16_t left  = bmp[row * 2];
//        uint16_t right = bmp[row * 2 + 1];
//
//        // LEFT HALF
//        for(col = 0; col < 16; col++)
//        {
//            if(left & (1 << (15 - col)))
//            {
//                for(dx = 0; dx < scale; dx++)
//                {
//                    for(dy = 0; dy < scale; dy++)
//                    {
//                        px = x + (col * scale) + dx;
//                        py = y + (row * scale) + dy;
//
//                        if(px >= 0 && px < LCD_WIDTH &&
//                           py >= 0 && py < LCD_HEIGHT)
//                        {
//                            DisplayBuffer[py][px >> 3] |=
//                                (1 << (7 - (px & 7)));
//                        }
//                    }
//                }
//            }
//        }
//
//        // RIGHT HALF
//        for(col = 0; col < 16; col++)
//        {
//            if(right & (1 << (15 - col)))
//            {
//                for(dx = 0; dx < scale; dx++)
//                {
//                    for(dy = 0; dy < scale; dy++)
//                    {
//                        px = x + ((col + 16) * scale) + dx;
//                        py = y + (row * scale) + dy;
//
//                        if(px >= 0 && px < LCD_WIDTH &&
//                           py >= 0 && py < LCD_HEIGHT)
//                        {
//                            DisplayBuffer[py][px >> 3] |=
//                                (1 << (7 - (px & 7)));
//                        }
//                    }
//                }
//            }
//        }
//    }
//}


void drawBitmap2Buffer(int x, int y, uint8_t index, uint8_t size) {
    if (index >= sizeof(bitmaps) / sizeof(bitmaps[0])) return;

    const uint16_t *entry = bitmaps[index];

    // First byte encodes the actual pixel width of this bitmap
    uint8_t width = (uint8_t)(entry[0] & 0xFF);
    // Height is fixed at 16 rows
    const uint8_t height = 16;

    // Bitmap data starts at index 1, stored as little-endian column words:
    // entry[1] = low byte of col 0, entry[2] = high byte of col 0, etc.
    // Reconstruct each column's 16-bit mask from consecutive byte-wide uint16_t values.

    int col, row, dx, dy, px, py;

    for (col = 0; col < width; col++) {
        // Each column is stored as two consecutive bytes (little-endian 16-bit)
        uint8_t lo = (uint8_t)(entry[1 + col * 2]     & 0xFF);
        uint8_t hi = (uint8_t)(entry[1 + col * 2 + 1] & 0xFF);
        uint16_t line = (uint16_t)(lo | ((uint16_t)hi << 8));

        for (row = 0; row < height; row++) {
            bool pixelOn = (line >> row) & 1;

            if (pixelOn) {
                for (dx = 0; dx < size; dx++) {
                    for (dy = 0; dy < size; dy++) {
                        px = x + col * size + dx;
                        py = y + row * size + dy;

                        if ((px >= 0) && (px < LCD_WIDTH) &&
                            (py >= 0) && (py < LCD_HEIGHT)) {
                            DisplayBuffer[py][px >> 3] |= (1 << (7 - (px & 7)));
                        }
                    }
                }
            }
        }
    }
}
void flushBuffer2Disp(void){
    lcd_setAddrWindow(0, 0, LCD_WIDTH - 1, LCD_HEIGHT - 1);
    DC_DATA();
//    delay_cycles(10);
//    delay_ms(100);
    CS_LOW();
//    delay_cycles(90);
//    delay_ms(1200);
    uint8_t y, xByte, bit;

    for (y = 0; y < LCD_HEIGHT; y++) {
        int arr_buf_idx = 0;

        for (xByte = 0; xByte < (LCD_WIDTH / 8); xByte++) {
            uint8_t cur_pix_val = DisplayBuffer[y][xByte];

            //expanding each 8 pixels (8 bits) obtained from display buffer to 16 bit TFT color
            for (bit = 8; bit > 0; bit--) {
//                uint16_t fill_col = (cur_pix_val & (1 << (bit-1))) ? 0xFFFF : 0x0000;
//                uint16_t fill_col = (cur_pix_val & (1 << (bit-1))) ? 0xA145 : 0x87E0; lemon green
                uint16_t fill_col = (cur_pix_val & (1 << (bit-1))) ? 0xA145 : all_bg;
                arr_buf[arr_buf_idx++] = fill_col >> 8;
                arr_buf[arr_buf_idx++] = fill_col & 0xFF;
//                delay_cycles(10);

                //flush or send buffer to display when full (with 256 pixels (512 data)), and reset
                if (arr_buf_idx >= (int)sizeof(arr_buf)) {
                    spi_writeBytes(SPI_LCD_INST, arr_buf, arr_buf_idx);
//                    SPI_resetFIFOs(SPI_LCD_INST);
//                    delay_cycles(100);
//                    delay_ms(10);
//                    dma_send_to_spi(arr_buf, arr_buf_idx);
                    arr_buf_idx = 0;
                }
            }
            SPI_resetFIFOs(SPI_LCD_INST);
        }

        // send leftovers in case where lcd_width % 8 != 0 for screen of uneven width at end of line
        if (arr_buf_idx > 0) {
            spi_writeBytes(SPI_LCD_INST, arr_buf, arr_buf_idx);
//            dma_send_to_spi(arr_buf, arr_buf_idx);
//            delay_cycles(100);
        }
//        delay_cycles(100);
//        delay_ms(150);
    }
    CS_HIGH();
//    delay_cycles(30);
//    delay_ms(100);
}

//////////////////////////////////////////////////////////////////////////////////////////
void flushColorBuffer2Disp(void){
    lcd_setAddrWindow(0, 0, LCD_WIDTH - 1, LCD_HEIGHT - 1);
    DC_DATA();
//    delay_cycles(10);
//    delay_ms(100);
    CS_LOW();
//    delay_cycles(90);
//    delay_ms(1200);
    uint8_t y, xByte, bit;

    for (y = 0; y < LCD_HEIGHT; y++) {
        int arr_buf_idx = 0;

        for (xByte = 0; xByte < (LCD_WIDTH / 8); xByte++) {
            uint8_t cur_pix_val = DisplayBuffer[y][xByte];

            //expanding each 8 pixels (8 bits) obtained from display buffer to 16 bit TFT color
            for (bit = 8; bit > 0; bit--) {
//                uint16_t fill_col = (cur_pix_val & (1 << (bit-1))) ? 0xFFFF : 0x0000;
//                uint16_t fill_col = (cur_pix_val & (1 << (bit-1))) ? 0xA145 : 0x87E0; lemon green
                uint16_t fill_col = (cur_pix_val & (1 << (bit-1))) ? 0xF800 : all_bg;
                arr_buf[arr_buf_idx++] = fill_col >> 8;
                arr_buf[arr_buf_idx++] = fill_col & 0xFF;
//                delay_cycles(10);

                //flush or send buffer to display when full (with 256 pixels (512 data)), and reset
                if (arr_buf_idx >= (int)sizeof(arr_buf)) {
                    spi_writeBytes(SPI_LCD_INST, arr_buf, arr_buf_idx);
//                    SPI_resetFIFOs(SPI_LCD_INST);
//                    delay_cycles(100);
//                    delay_ms(10);
//                    dma_send_to_spi(arr_buf, arr_buf_idx);
                    arr_buf_idx = 0;
                }
            }
            SPI_resetFIFOs(SPI_LCD_INST);
        }

        // send leftovers in case where lcd_width % 8 != 0 for screen of uneven width at end of line
        if (arr_buf_idx > 0) {
            spi_writeBytes(SPI_LCD_INST, arr_buf, arr_buf_idx);
//            dma_send_to_spi(arr_buf, arr_buf_idx);
//            delay_cycles(100);
        }
//        delay_cycles(100);
//        delay_ms(150);
    }
    CS_HIGH();
//    delay_cycles(30);
//    delay_ms(100);
}
/////////////////////////////////////////////////////////////////////////////////////////////////////////

void drawString2Buffer(int x, int y, const char *str, float scaler) {

    while (*str) {
        drawChar2Buffer(x, y, *str, scaler);
        x += 6 * scaler;    // 5 pixels + 1 spacing, and scaled
        str++;
    }
}

//void drawStringColor2Buffer(int x, int y, const char *str, float scale, uint16_t color)
//{
//    while (*str) {
//        drawCharColor(x, y, *str, scale, color);
//        x += (6 * scale);
//        str++;
//    }
//}
//
//
//// touch helpers
void start_lcd(void) {
    RST_LOW();
    delay_cycles(1400000);

    RST_HIGH();
    delay_cycles(8400000); // this delay is important because it ensures that Vcc settles to a level the driver can operate best

    DC_COMMAND();
    CS_LOW();
    // off back-light

    lcd_writeCmd(RESET);
    delay_cycles(8400000);
    lcd_writeCmd(EXIT_SLEEP);
    delay_cycles(1000);
    lcd_writeCmd(MEM_ACCESS_ORDER);
    lcd_writeData(0x28);                 // landscape
    lcd_writeCmd(PIXEL_FORMAT);
    lcd_writeData(0x55);                 // 16bpp
    lcd_writeCmd(ON_DISP);
}

// --- Draw filled rectangle to DisplayBuffer (monochrome style) ---
void lcd_fillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color) {
    // Bounds check
    if (x >= LCD_WIDTH || y >= LCD_HEIGHT) return;
    if ((x + w) > LCD_WIDTH)  w = LCD_WIDTH - x;
    if ((y + h) > LCD_HEIGHT) h = LCD_HEIGHT - y;

    // For simplicity, assume color != 0 means pixel ON
    uint8_t fillBit = (color != 0) ? 1 : 0;

    // Fill rectangle area in DisplayBuffer
    uint16_t row, col;
    for (row = y; row < (y + h); row++) {
        for (col = x; col < (x + w); col++) {
            uint16_t byteIndex = col / 8;
            uint8_t bitMask = 1 << (7 - (col % 8));

            if (fillBit)
                DisplayBuffer[row][byteIndex] |= bitMask;  // Set pixel
            else
                DisplayBuffer[row][byteIndex] &= ~bitMask; // Clear pixel
        }
    }
}


// --- Draw rectangle outline ---
void lcd_drawRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color) {
  // top
  lcd_fillRect(x, y, w, 1, color);
  // bottom
  lcd_fillRect(x, y + h - 1, w, 1, color);
  // left
  lcd_fillRect(x, y, 1, h, color);
  // right
  lcd_fillRect(x + w - 1, y, 1, h, color);
}

void lcd_drawTopRoundRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color) {
    // top
    lcd_fillRect(x + 2, y, w - 4, 1, color);

    // round top corners
    lcd_fillRect(x + 1, y + 1, 1, 1, color);           // top-left curve
    lcd_fillRect(x + w - 2, y + 1, 1, 1, color);       // top-right curve

    // side
    lcd_fillRect(x, y + 2, 1, h - 2, color);           // left
    lcd_fillRect(x + w - 1, y + 2, 1, h - 2, color);   // right

//    // bottom
//    lcd_fillRect(x, y + h - 1, w, 1, color);
}


// --- Draw rectangle outline ---
void lcd_drawRectWithUnfilledBut(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color) {
  // top
  lcd_fillRect(x, y, w, 1, color);
  // bottom
  lcd_fillRect(x, y + h - 1, 3, 1, color);
  lcd_fillRect(x+48, y + h - 1, 3, 1, color);
  // left
  lcd_fillRect(x, y, 1, h, color);
  // right
  lcd_fillRect(x + w - 1, y, 1, h, color);
}


// draw image to buffer
// --- Draw special image into DisplayBuffer
void lcd_drawImage(uint16_t x, uint16_t y, uint8_t index,
                   uint16_t color, uint16_t bg, uint8_t size)
{
    const uint8_t *glyph = imageArray5x7[index];
    int col, row;
    int col_count = ((index == 1) || (index == 2)) ? 6 : 5;
    int row_count = ((index == 1) || (index == 2)) ? 8 : 7;

    for (col = 0; col < col_count; col++) {
        uint8_t bits = glyph[col];

        for (row = 0; row < row_count; row++) {
            uint16_t drawX = x + col * size;
            uint16_t drawY = y + row * size;

            if (bits & (1 << row)) {
                // draw pixel block with 'color' (ON)
                lcd_fillRect(drawX, drawY, size, size, color);
            } else {
                // draw pixel block with 'bg' (OFF)
                lcd_fillRect(drawX, drawY, size, size, bg);
            }
        }
    }

    // spacing column
    lcd_fillRect(x + col_count * size, y, size, row_count * size, bg);
}


void lcd_drawChar(uint16_t x, uint16_t y, char c,
                  uint16_t color, uint16_t bg, uint8_t size) {
  if (c < 32 || c > 127) return;
  const uint8_t *glyph = font5x7[c - 32];

  for (int col = 0; col < 5; col++) {
    uint8_t bits = glyph[col];
    for (int row = 0; row < 7; row++) {
      if (bits & (1 << row)) {
        lcd_fillRect(x + col * size, y + row * size, size, size, color);
      } else {
        lcd_fillRect(x + col * size, y + row * size, size, size, bg);
      }
    }
  }
  // spacing column
  lcd_fillRect(x + 5 * size, y, size, 7 * size, bg);
}


void lcd_fillRectDIR(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color) {


    if ((x >= 320) || (y >= 240)) return;
    if ((x + w - 1) >= 320) w = 320 - x;
    if ((y + h - 1) >= 240) h = 240 - y;

    uint8_t hi = color >> 8, lo = color & 0xFF;

    // Fill static buffer
    for (int i = 0; i < sizeof(arr_buf); i += 2) {
        arr_buf[i] = hi;
        arr_buf[i + 1] = lo;
    }


    lcd_setAddrWindow(x, y, x + w - 1, y + h - 1);
    DC_DATA();
//    delay_cycles(20);
//    delay_ms(10);
    CS_LOW();
//    delay_cycles(100);
//    delay_ms(120);


    uint32_t pixels = (uint32_t)w * h;
    while (pixels > 0) {
        uint16_t batch = (pixels > 256) ? 256 : pixels;
        spi_writeBytes(SPI_LCD_INST, arr_buf, batch * 2);
        delay_cycles(10);
        pixels -= batch;
    }

    CS_HIGH();
//    delay_cycles(25);
//    delay_ms(100);
}


void lcd_drawCharDIR(uint16_t x, uint16_t y, char c,
                  uint16_t color, uint16_t bg, uint8_t size) {
  if (c < 32 || c > 127) return;
  const uint8_t *glyph = font5x7[c - 32];

  for (int col = 0; col < 5; col++) {
    uint8_t bits = glyph[col];
    for (int row = 0; row < 7; row++) {
      if (bits & (1 << row)) {
        lcd_fillRectDIR(x + col * size, y + row * size, size, size, color);
      } else {
        lcd_fillRectDIR(x + col * size, y + row * size, size, size, all_bg);
      }
    }
  }
  // spacing column
  lcd_fillRectDIR(x + 5 * size, y, size, 7 * size, all_bg);

}

void lcd_drawStringDIR(uint16_t x, uint16_t y, const char *str,
                    uint16_t color, uint16_t bg, float size) {
  while (*str) {
    lcd_drawCharDIR(x, y, *str, color, bg, size);
    x += (6 * size); // 5px font + 1px spacing, scaled
    str++;
  }
}


// load_drawing
#define PI 3.14159265f



void drawLoadGauge(int cx, int cy, int radius, int loadLevel)
{
    int maxAngle = (loadLevel * 360) / 100; // convert 0–100% to 0–360° circle

    for (int angle = 0; angle < 360; angle += 8)
    {
        // Start gauge at top instead of right
        float rad = ((float)angle - 90.0f) * (PI / 180.0f);
//        float rad = ((float)angle) * (PI / 180.0f);

        int x = cx + (int)(radius * cosf(rad));
        int y = cy + (int)(radius * sinf(rad));

        if (angle < maxAngle)
            lcd_fillRect(x, y, 4, 4, text_color);  // active load markers
    }
}



// --- Fill gradually inside rectangle ---
void lcd_fillRectGradual(uint16_t x, uint16_t y, uint16_t w, uint16_t h,
                         uint16_t color, uint16_t delay_ms) {
  for (uint16_t i = 0; i < w; i+=5) {
      lcd_fillRectDIR(x + i, y-1, 5, h, color); // fill 1 column at a time
      delay_cycles(delay_ms*100000);
  }
}

void sleep_handler(void){
    fill_bufferWithBlack();
//    flushBuffer2Disp();
    lcd_fillRect(0, 25, 319, 215, 0x0000);
    drawString2Buffer(30, 133, "TAP TO WAKE!!", 3.8);
    flushBuffer2Disp();
}

void handleGUIsleep(void){
    fill_bufferWithBlack();
    lcd_fillRect(0, 25, 319, 215, 0x0000);
    lcd_fillRect(0, 25, 319, 1, 0xFFFF);

    // if charging
    drawGUIlogo2buffer(10, 4, 2, 2);
    drawGUIlogo2buffer(100, 4, 3, 2);
    drawGUIlogo2buffer(190, 4, 4, 2);
    drawGUIlogo2buffer(280, 4, 3, 2);

    drawGUIlogo2buffer(140, 100, 4, 5);  //system
    drawGUIlogo2buffer(230, 30, 0, 5);   // static battery
    drawGUIlogo2buffer(270, 30, 5, 5);  // real bat status

    lcd_fillRect(180, 130, 70, 1, 0xFFFF);
    drawString2Buffer(180, 127, "<", 1);
    lcd_fillRect(250, 70, 1, 60, 0xFFFF);

    drawGUIlogo2buffer(132, 190, 1, 6);  //home
    drawString2Buffer(152, 180, "\\", 1);
    drawString2Buffer(155, 180, "/", 1);
    lcd_fillRect(156, 142, 1, 40, 0xFFFF);

    lcd_drawRect(20, 68, 90, 20, 0xFFFF);
    drawString2Buffer(22, 72, "Prod. 1", 2);

    lcd_drawRect(20, 160, 90, 20, 0xFFFF);
    drawString2Buffer(22, 164, "Prod. 2", 2);

    lcd_fillRect(65, 130, 70, 1, 0xFFFF);
    lcd_fillRect(65, 90, 1, 40, 0xFFFF);
    drawString2Buffer(131, 127, ">", 1);


    lcd_drawRect(190, 198, 38, 40, 0xFFFF);
    drawLoadGauge(208, 216, 15, load_percent);
    sprintf(load_str, "%d", load_percent);
    drawString2Buffer(205, 216, load_str, 1);

    flushBuffer2Disp();

}


void wake_screen(void){
    fill_bufferWithBlack();
//    flushBuffer2Disp();
    lcd_setAddrWindow(0, 0, 319, 239);
    drawString2Buffer(45, 35, "PREMAUDA", 5);
    drawString2Buffer(80, 90, "Designs & Systems", 2);

    drawString2Buffer(10, 190, "Connected to ProCI", 1.5);
    flushBuffer2Disp();
//    delay_cycles(160000000);
}


// uart - to - putty
//void _write(char *word, int len)
//{
////    char val_c = val + '0';
//    for (int i = 0; i < len; i++) {
//        DL_UART_transmitDataBlocking(UART_TX_INST, (uint8_t)word[i]);
////        DL_UART_transmitData(UART_TX_INST, (uint8_t)word[i]);
//
//
//    }
////    return len;
//}


void drawVal2Scr(uint16_t x, uint16_t y, uint8_t Val2Draw, float size, uint16_t color){
    char val2draw[5]; sprintf(val2draw, "%u", Val2Draw);
    lcd_drawStringDIR(x, y, val2draw, color, all_bg, size);
}

void updateVal2Draw(uint16_t x, uint16_t y, uint8_t Val2Draw, float size, uint8_t new_val, uint8_t neededVal){
    drawVal2Scr(x, y, Val2Draw, size, all_bg);

    Val2Draw = neededVal;

    neededVal = new_val;

    drawVal2Scr(x, y, neededVal, size, text_color);
}



///////////////////////////////////////////////////////////////////
//// creating transmit packet
//uint8_t tx_packet[32];
//uint8_t idx = 0;
//
//uint8_t device_id = 0x02;     // Example device ID
//uint16_t voltage = 1234;
//uint16_t current = 456;
//uint16_t power   = 789;
//
//// Fill packet
//tx_packet[idx++] = 0xAA;          // start of frame SOF
//tx_packet[idx++] = device_id;     // DEVICE_ID
//tx_packet[idx++] = 6;             // LENGTH: sending three 2-byte values = 6
//
//// DATA
//tx_packet[idx++] = voltage >> 8;
//tx_packet[idx++] = voltage & 0xFF;
//tx_packet[idx++] = current >> 8;
//tx_packet[idx++] = current & 0xFF;
//tx_packet[idx++] = power >> 8;
//tx_packet[idx++] = power & 0xFF;
//
//
//uint16_t crc = crc16_compute(&tx_packet[1], 1 + 1 + 6);
//
//// Append CRC
//tx_packet[idx++] = crc & 0xFF;     // CRC LOW
//tx_packet[idx++] = crc >> 8;       // CRC HIGH
//
//UART_sendBuffer(tx_packet, idx);   // pseudocode for UART TX function


uint16_t crc16_compute(const uint8_t *data, uint32_t len)
{
    for(uint32_t i = 0; i < len; i++)
    {
        DL_CRC_feedData16(CRC, data[i]);
    }

    return (uint16_t)DL_CRC_getResult16(CRC);
}



