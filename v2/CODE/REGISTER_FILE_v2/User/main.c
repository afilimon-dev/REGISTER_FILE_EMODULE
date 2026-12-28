#include "debug.h"
#include "MEMORY_ALLOC_H.h"

#define INPUTS (GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_6)
#define VALS (GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4 | GPIO_Pin_5 )

void gpio_setup_in(void){

    GPIO_InitTypeDef gpio = {0};
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,ENABLE);
    gpio.GPIO_Pin = INPUTS;
    gpio.GPIO_Mode = GPIO_Mode_IPD;
    GPIO_Init(GPIOC,&gpio);

};
void gpio_setup_VALS(uint8_t write){

    GPIO_InitTypeDef gpio = {0};
    gpio.GPIO_Pin = VALS;
    gpio.GPIO_Mode = write ? GPIO_Mode_IPD : GPIO_Mode_Out_PP;
    // frontul de trecere din 1 in 0
    gpio.GPIO_Speed = GPIO_Speed_10MHz;
    GPIO_Init(GPIOC, &gpio);

};

uint8_t read_data(void){
   return (uint8_t)(GPIO_ReadInputData(GPIOC) & 0x7F);
};

int main(void)
{       
        Delay_Init();
        gpio_setup_in();

        uint8_t values_in = 0;
        uint8_t wr = 0;
        uint8_t adr = 0;
        uint8_t data = 0;
        uint8_t wr_ant=0;
        uint16_t regs = flash_citire(); // imi creez spatiu pentru mem

    while(1){
         values_in = read_data();
         wr  = (values_in >> 6) & 0x01;
         adr =  values_in       & 0x03;
        if(wr ==  1){
            gpio_setup_VALS(1);
            data = (read_data() >> 2) & 0x0F;
        } else {
            //wr a trecut din 1 in 0
            if(wr_ant == 1 && reg_citeste(regs,adr) != data){
                regs = reg_scrie(regs, adr , data ); //scrie in RAM
                flash_scriere(regs); // scrie in ROM
            }

            gpio_setup_VALS(0);
            GPIO_ResetBits(GPIOC, VALS); // vals e masca
            GPIO_SetBits(GPIOC, (uint16_t)(reg_citeste(regs,adr)<<2));  // shiftam cu 2 ca incepe de la
                                                                        // pinul 2 iesirea
            
        }
        wr_ant = wr;
        Delay_Ms(20);
    }  
}