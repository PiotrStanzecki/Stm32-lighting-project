#include "rc522.h"




#define RC522_READ               1
#define RC522_WRITE              0
#define RC522_MAX_ADR            0x7F
#define RC522_MAX_REG            0x3F


#define RC522_REG_COMMAND      0x01
#define RC522_REG_FIFO_DATA    0x09
#define RC522_REG_FIFO_LEVEL   0x0A
#define RC522_REG_BIT_FRAMING  0x0D
#define RC522_REG_COMM_IRQ     0x04
#define RC522_REG_ERROR        0x06
#define RC522_REG_TX_CONTROL   0x14
#define RC522_REG_MODE         0x11
#define RC522_REG_TX_ASK       0x15
#define RC522_REG_RF_CFG       0x26
#define RC522_REG_VERSION      0x37


/**
 * MSB first
 * Reading - MSB = 1
 * Writing - MSB = 0
 * Address = 6 bits
 * LSB = 0
 */




rc522_address_t rc522_address(uint8_t address, rc522_rw_t type)
{
    rc522_address_t adr = 0;
    
    
    switch(type)
    {
        case RC522_READ:
            
            if(address <= (RC522_MAX_ADR))
            {
                adr = (address << 1);
            }
            else
            {
                adr = 0;
            }

            adr |= (RC522_READ << 7);
            adr &= ~(0x1);

            break;

        case RC522_WRITE:

            if(address <= (RC522_MAX_ADR))
            {
                adr = (address << 1);
            }
            else
            {
                adr = 0;
            }

            adr &= ~(1 << 7);
            adr &= ~(0x1);

            break;
        default:
            break;
        
    }

    return adr;
}


static void rc522_select(rc522_t *rc)
{
    HAL_GPIO_WritePin(rc->nss_port, rc->nss_pin, GPIO_PIN_RESET);
}

static void rc522_unselect(rc522_t *rc)
{
    HAL_GPIO_WritePin(rc->nss_port, rc->nss_pin, GPIO_PIN_SET);
}



rc522_status_t rc522_write_reg(rc522_t *rc, uint8_t reg, uint8_t value)
{
    HAL_StatusTypeDef hal_status;
    uint8_t tx[2];

    if ((rc == NULL) || (rc->hspi == NULL) || (reg > RC522_MAX_REG))
    {
        return RC522_ERR_PARAM;
    }

    tx[0] = rc522_address(reg, RC522_WRITE);
    tx[1] = value;

    rc522_select(rc);
    hal_status = HAL_SPI_Transmit(rc->hspi, tx, 2, HAL_MAX_DELAY);
    rc522_unselect(rc);

    return (hal_status == HAL_OK) ? RC522_OK : RC522_ERR;
}

rc522_status_t rc522_read_reg(rc522_t *rc, uint8_t reg, uint8_t *value)
{
    HAL_StatusTypeDef hal_status;
    uint8_t addr;
    uint8_t rx = 0;
    uint8_t dummy = 0x00;

    if ((rc == NULL) || (rc->hspi == NULL) || (value == NULL) || (reg > RC522_MAX_REG))
    {
        return RC522_ERR_PARAM;
    }

    addr = rc522_address(reg, RC522_READ);

    rc522_select(rc);

    hal_status = HAL_SPI_Transmit(rc->hspi, &addr, 1, HAL_MAX_DELAY);
    if (hal_status != HAL_OK)
    {
        rc522_unselect(rc);
        return RC522_ERR;
    }

    hal_status = HAL_SPI_TransmitReceive(rc->hspi, &dummy, &rx, 1, HAL_MAX_DELAY);

    rc522_unselect(rc);

    if (hal_status != HAL_OK)
    {
        return RC522_ERR;
    }

    *value = rx;
    return RC522_OK;
}


void rc522_init(rc522_t *rc)
{
    
}


