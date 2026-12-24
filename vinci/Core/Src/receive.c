#include "receive.h"
#include "stm32f1xx_hal_uart.h"
#include <stdint.h>
#include <string.h>
uint8_t g_rx_buffer[1];

typedef enum{
start,
receive,
end
} type;

float measure_speed_l;
float measure_speed_r;

uint8_t speed_buf[8];
type speed_type;
static uint8_t counter;
static void speed_feed(uint8_t bit)
{

switch(speed_type)
{
    case start:
    if(bit==0x5A)
    {
speed_type=receive;
counter=0;
    }
    break;
    case receive:
    speed_buf[counter++]=bit;
    if(counter==sizeof(speed_buf))
    {
        speed_type=end;
    }
    break;
    case end:
    speed_type=start;
    if(bit==0x5A)
    {
        speed_type=receive;
        counter=0;
    }
    if(bit==0xFF)
    {
        float speeds[2];
        memcpy(speeds,speed_buf,sizeof(speed_buf));
        measure_speed_l=speeds[0];
        measure_speed_r=speeds[1];
    }


}

}


static uint8_t byte_2;



extern UART_HandleTypeDef huart2;
void uart_receive_start()
{
HAL_UART_Receive_IT (&huart2 , &byte_2,1);
 
}




extern UART_HandleTypeDef huart1;

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{

if(huart->Instance ==USART1 )
{

bt_feed(g_rx_buffer[0]);     

        HAL_UART_Receive_IT(&huart1 , g_rx_buffer, 1);
}

if(huart->Instance==USART2)
{
    HAL_UART_Receive_IT(&huart2, &byte_2, 1);
    uint8_t bit=byte_2;

speed_feed(bit);
}


}





void bt_start(void)
{
    HAL_UART_Receive_IT(&huart1, g_rx_buffer, 1);
}

