//Patient Emergency Call Unit

#define RCC_AHB1ENR  *((volatile int *)(0x40023830))
#define GPIOB_MODER  *((volatile int *)(0x40020400))
#define GPIOB_ODR    *((volatile int *)(0x40020414))
#define GPIOC_PUPDR  *((volatile int *)(0x4002080C))
#define GPIOC_IDR    *((volatile int *)(0x40020810))

void delay(int n)
{
    int i;
    for(i=0;i<=n*1600;i++);
}

int main(void)
{
    int state = 0; //0 is the normal state 
   

    //initialization 
    RCC_AHB1ENR |= (0x3<<1);   //set 3 bits to enable gpio port b and port c

    //configuration 

    GPIOB_MODER &= 0xC0FFFFFF;   //clear the bit fields of PB12 PB13 PB14
    GPIOB_MODER |= 0x15000000;   // PB12,PB13,PB14 as output
	  GPIOC_PUPDR &= 0xFFC0FFFF;    //clear the 16th to 21st positions
    GPIOC_PUPDR |= 0x00155000;   //load "01" into the bit fields 21&20 19&18 17&16

    // initially all are off
    GPIOB_ODR |= (1<<13);
    GPIOB_ODR |= (1<<14);
    GPIOB_ODR |= (1<<12);

    //operation 

    while(1)
    {
        //normal state
        if(state == 0)
        {
            GPIOB_ODR |= (1<<13);
            GPIOB_ODR |= (1<<14);
            GPIOB_ODR |= (1<<12);

            if(!(GPIOC_IDR & (1<<8)))   
            {
                state = 1;
            }
        }

        // emergency state
        else if(state == 1)
        {
            GPIOB_ODR &= ~(1<<13);  // RED ON
            GPIOB_ODR |=  (1<<14);  // GREEN OFF
            GPIOB_ODR &= ~(1<<12);  // BUZZER ON

            if(!(GPIOC_IDR & (1<<9)))   
            {
                state = 2;
            }
        }

        //assist mode
        else if(state == 2)
        {
            GPIOB_ODR |=  (1<<13);  // RED OFF
            GPIOB_ODR &= ~(1<<14);  // GREEN ON

            // buzzer
            GPIOB_ODR &= ~(1<<12);  // on
            delay(200);

            GPIOB_ODR |= (1<<12);   //off
            delay(300);

            if(!(GPIOC_IDR & (1<<10)))  // enter
            {
                GPIOB_ODR |= (1<<13);
                GPIOB_ODR |= (1<<14);
                GPIOB_ODR |= (1<<12);

                state = 0;
            }
        }
    }
}