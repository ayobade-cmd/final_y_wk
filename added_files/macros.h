
// ILI9341 used commands
#define RESET  0x01                 // reset display
#define EXIT_SLEEP 0x11             // sleep out
#define MEM_ACCESS_ORDER 0x36       //memory access order
#define PIXEL_FORMAT 0x3A           // set the pixel format
#define ON_DISP 0x29                //turn display on

/**
 * main.c
 */
// --- LCD Parameters ---
#define LCD_WIDTH   320
#define LCD_HEIGHT  240

// display buffer
static volatile uint8_t DisplayBuffer[LCD_HEIGHT][LCD_WIDTH/8] = {0x00};


//
//__attribute__((section(".fram")))
//static uint16_t ColorBuffer[LCD_HEIGHT][LCD_WIDTH] = {0x00};



uint16_t page_count;
volatile uint32_t delay_counter, pending, irq_number;
volatile uint32_t delay_ticks = 0;
volatile bool delay_done = false;
static uint8_t arr_buf[512]; // array to hold static screen pixels in RAM

uint8_t battery_status, battery_status_req;

uint8_t idx_count, button_press;
int sleep_counter;
int load_percent = 87;
char load_str[5];

#define LAPSE_TIME 1000
//#define all_bg 0xFEA0 // gold
//#define all_bg 0x07E0   // green
//#define all_bg 0x7BE0    // olive
//#define all_bg 0x0A14
//#define all_bg 0x7D7C    // sky_blue
//#define all_bg 0x7EDC  // light_blue
#define all_bg 0x07FF      // cyan

#define text_color 0xA145    // brown

uint8_t bat_lvl, ac_lvl, load_lvl, freq, sys_amp, dummy1, sys_pwr, dummy2;
char *page_1_data[4] = {(char*) &bat_lvl, (char*) &ac_lvl, (char*) &load_lvl, (char*) &freq};
char *page_2_data[4] = {(char*) &sys_amp, (char*) &dummy1, (char*) &sys_pwr, (char*) &dummy2};
char *tech_page_data[10] = {0x00};


#define SPI_TIMEOUT     1000000  // safety timeout cycles

volatile bool spi_tx_done = false;
volatile bool spi_rx_done = false;
volatile uint8_t spi_rx_data = 0;
volatile bool spi_error_flag = false;

char test[10];
#define STATE_SCALE 2.5



// buffer length for state of load
#define LOAD_BUFFER_SIZE 180


// define load numbers
#define Air_Conditioner  0
#define Refrigerator     1
#define Light_Point      2
#define Fan_Point        3
#define Wifi_ctrl        4

// define boundaries for touch
#define ac_x1 850
#define ac_x2 2257
#define ac_y1 581
#define ac_y2 2016

#define ref_x1 551
#define ref_x2 2103
#define ref_y1 2137
#define ref_y2 3544

#define lp_x1 2477
#define lp_x2 3479
#define lp_y1 463
#define lp_y2 1822

#define fp_x1 2387
#define fp_x2 3356
#define fp_y1 2297
#define fp_y2 2504

#define wif_x1 2511
#define wif_x2 3839
#define wif_y1 2983
#define wif_y2 3657

// define state points
#define ac_x 108
#define ac_y 109

#define ref_x 262
#define ref_y 109

#define lp_x 100
#define lp_y 219

#define fan_x 180
#define fan_y 210

