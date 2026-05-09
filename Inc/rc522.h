#ifndef RC522_H
#define RC522_H

#include "stm32l476xx.h"
#include "stm32l4xx_hal.h"
#include "stm32l4xx_hal_gpio.h"
#include "stm32l4xx_hal_spi.h"

#include <stdint.h>

typedef uint8_t rc522_rw_t;

typedef uint8_t rc522_address_t;


typedef enum
{
    RC522_OK = 0,
    RC522_ERR,
    RC522_ERR_PARAM
} rc522_status_t;


typedef struct
{
    SPI_HandleTypeDef *hspi;
    GPIO_TypeDef *nss_port;
    uint16_t nss_pin;
    
} rc522_t;



typedef struct{

    

} rc522_data_t;

extern void rc522_spi_init(void);
extern rc522_address_t rc522_address(uint8_t address, rc522_rw_t type);
extern rc522_status_t rc522_write_reg(rc522_t *rc, uint8_t address, uint8_t data);
extern rc522_status_t rc522_read_reg(rc522_t *rc, uint8_t reg, uint8_t *value);
extern void rc522_init(rc522_t *rc);



#endif /* RC522_H */