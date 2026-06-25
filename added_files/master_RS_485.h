/*
 * master_RS_485.h
 *
 *  Created on: Nov 13, 2025
 *      Author: Joshua
 */

#ifndef ADDED_FILES_MASTER_RS_485_H_
#define ADDED_FILES_MASTER_RS_485_H_


int btnState1_get, get_counter, i;


#include "ti_msp_dl_config.h"


void enable_driver(void){
    /* transmit mode
     * GPIO_pin must go high for RS-485 DE pin to be enabled
     * at which point the /RE pin is disabled, since the pins are inverted (with a NOT gate)
     */

    DL_GPIO_setPins(GPIO_RS_485_GRP_PORT, GPIO_RS_485_GRP_DE_RE_PIN);

}

void receiver_enable(void){
    /*receiver mode
     * GPIO_must go low for RS-485 RE pin to be enabled since it is active low
     * at which point the DE pin is disabled, since the pins are inverted (with a NOT gate)
     */
    DL_GPIO_clearPins(GPIO_RS_485_GRP_PORT, GPIO_RS_485_GRP_DE_RE_PIN);

}


#endif /* ADDED_FILES_MASTER_RS_485_H_ */
