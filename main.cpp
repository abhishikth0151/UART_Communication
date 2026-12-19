
#define RCC_AHB1ENR  (*(unsigned int *)0x40023830)
#define RCC_APB1ENR  (*(unsigned int *)0x40023840)

#define GPIOA_MODER  (*(unsigned int *)0x40020000)
#define GPIOA_AFRL   (*(unsigned int *)0x40020020)

#define USART2_SR    (*(unsigned int *)0x40004400)
#define USART2_DR    (*(unsigned int *)0x40004404)
#define USART2_BRR   (*(unsigned int *)0x40004408)
#define USART2_CR1   (*(unsigned int *)0x4000440C)

#define STK_CTRL     (*(unsigned int *)0xE000E010)
#define STK_LOAD     (*(unsigned int *)0xE000E014)
#define STK_VAL      (*(unsigned int *)0xE000E018)
	
#define GPIOB_MODER *((unsigned int *)0x40020400)
#define GPIOC_MODER *((unsigned int *)0x40020800)


#define GPIOB_ODR   *((unsigned int *)0x40020414)
	

#define GPIOC_PUPDR    *((unsigned int *)0x4002080C)
#define GPIOC_IDR      *((unsigned int *)0x40020810)


void KM_mdelay(int n)
{
    STK_LOAD = 15999 * n;
    STK_VAL = 0;
    STK_CTRL = 0x05;

    while (!(STK_CTRL & (1 << 16)));

    STK_CTRL = 0;
}


// USART2 Initialization
void UART2_Init(void)
{
    // Enable GPIOA clock
    RCC_AHB1ENR |= (1 << 0);

    // Enable USART2 clock
    RCC_APB1ENR |= (1 << 17);

    // PA2 and PA3: Alternate Function mode
    GPIOA_MODER |=  ((2 << 4) | (2 << 6));

    // AF7 for USART2
    GPIOA_AFRL |=  ((7 << 8) | (7 << 12));

    // Baud rate: 9600 at PCLK1 = 16 MHz
    USART2_BRR = 0x0683;

    // Enable transmitter and receiver
    USART2_CR1 = (1 << 3) | (1 << 2);

    // Enable USART
    USART2_CR1 |= (1 << 13);
}


// Blocking character output
void outchar(char data)
{
    // Wait until transmit data register is empty
    while (!(USART2_SR & (1 << 7)));

    // Write character to USART data register
    USART2_DR = (unsigned int)data;
}


// Blocking character input
char inchar(void)
{
    // Wait until receive data register is not empty
    while (!(USART2_SR & (1 << 5)));

    // Read and return received character
    return (USART2_DR & 0xFF);
}

    char received_data;

int main(void)
{

	
	  RCC_AHB1ENR |= (0x01 << 1);
	  RCC_AHB1ENR |= (0x01 << 2);
	
	
 	  GPIOB_MODER |= (0x01 << 26);
	  GPIOB_MODER |= (0x01 << 28);
	
	  GPIOC_PUPDR |= (0x01 << 16);
	  GPIOC_PUPDR |= (0x01 << 18);
		GPIOC_PUPDR |= (0x01 << 20);


	
	  GPIOB_ODR |=(0x01 << 13);   // RED LED ON
	  GPIOB_ODR |=(0x01 << 14);   // RED LED ON


    UART2_Init();

    while (1)
    {
//			 if(!(GPIOC_IDR &(0x01<<8)))
//				{
//        // Set PB13 LOW
//        outchar('R');
//				}
//				if(!(GPIOC_IDR &(0x01<<9)))
//				{
//        // Set PB13 LOW
//          outchar('G');
//				}

//        KM_mdelay(100);
				
				
				
    if (USART2_SR & (1 << 5))
		{
				received_data = inchar();
		
				//received_data = inchar();
				
				
				if(received_data=='R')
  			{
				
        // Set PB13 LOW
          GPIOB_ODR ^=(0x01 << 13);   // RED LED ON
				}
				KM_mdelay(100);
			if(received_data=='G')
			{
				
        // Set PB13 LOW
          GPIOB_ODR ^=(0x01 << 14);   // RED LED ON
				}
				KM_mdelay(100);
			}
		
		}		
}