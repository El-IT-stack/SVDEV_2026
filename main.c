#include "stm32f10x.h"
#include "stm32f10x_usart.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_rcc.h"


/*
 * USB TTL ----- STM32F103
 *   RX            PA9
 *   TX            PA10
 */
void Usart_Int(uint32_t BaudRatePrescaler)
{
	GPIO_InitTypeDef GPIO_usartx;
	USART_InitTypeDef Usart_X;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	  //USART1_TX   PA.9
  GPIO_usartx.GPIO_Pin = GPIO_Pin_9;
  GPIO_usartx.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_usartx.GPIO_Mode = GPIO_Mode_AF_PP;
  GPIO_Init(GPIOA, &GPIO_usartx);
  //USART1_RX	  PA.10
  GPIO_usartx.GPIO_Pin = GPIO_Pin_10;
  GPIO_usartx.GPIO_Mode = GPIO_Mode_IN_FLOATING;
  GPIO_Init(GPIOA, &GPIO_usartx);

	Usart_X.USART_BaudRate=BaudRatePrescaler;
	Usart_X.USART_WordLength=USART_WordLength_8b;
	Usart_X.USART_StopBits=USART_StopBits_1;
	Usart_X.USART_Parity=USART_Parity_No;
	Usart_X.USART_HardwareFlowControl=USART_HardwareFlowControl_None;
	Usart_X.USART_Mode= USART_Mode_Rx | USART_Mode_Tx;
	USART_Init(USART1, &Usart_X);
  USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
  USART_Cmd(USART1, ENABLE);

}

void USART1_send_byte(uint8_t byte)
{
	while(USART_GetFlagStatus(USART1,USART_SR_TXE)==RESET);
	USART1->DR=byte;
}

void USART_Send_bytes(uint8_t *Buffer, uint8_t Length)
{
	uint8_t i=0;
	while(i<Length)
	{
		USART1_send_byte(Buffer[i++]);
	}
}

void init_PA(){
	/* 1. Enable clock GPIOA */
	    RCC->APB2ENR |= (1 << 2);// IOPAEN
	    /* 2. Cau hinh PA0 output push-pull 2MHz */
	    GPIOA->CRL &= ~(0xF << 0);  // clear CNF0 & MODE0
	    GPIOA->CRL |=  (0x2 << 0);  // MODE13 = 10
	    /* 3. Cau hinh PA1 output push-pull 2MHz */
	    GPIOA->CRL &= ~(0xF << 4);  // clear CNF1 & MODE1
	    GPIOA->CRL |=  (0x2 << 4);  // MODE1 = 10
	    /* 4. Cau hinh PA4 output push-pull 2MHz */
	    GPIOA->CRL &= ~(0xF << 16);  // clear CNF4 & MODE4
	    GPIOA->CRL |=  (0x2 << 16);  // MODE4 = 10
	    /* 5. Cau hinh PA5 output push-pull 2MHz */
	    GPIOA->CRL &= ~(0xF << 20);  // clear CNF5 & MODE5
	    GPIOA->CRL |=  (0x2 << 20);  // MODE5 = 10
	    /* 6. Cau hinh PA6 output push-pull 2MHz */
	    GPIOA->CRL &= ~(0xF << 24);  // clear CNF6 & MODE6
	    GPIOA->CRL |=  (0x2 << 24);  // MODE16 = 10
	    /* 7. Cau hinh PA7 output push-pull 2MHz */
	    GPIOA->CRL &= ~(0xF << 28);  // clear CNF7 & MODE7
	    GPIOA->CRL |=  (0x2 << 28);  // MODE7 = 10
//	    /* 9. Cau hinh PA9 output push-pull 2MHz */
//	    GPIOA->CRH &= ~(0xF << 4);  // clear CNF9 & MODE9
//	    GPIOA->CRH |=  (0xB << 4);  // MODE9 = 10
//	    /* 10. Cau hinh PA10 output push-pull 2MHz */
//	    GPIOA->CRH &= ~(0xF << 8);  // clear CNF10 & MODE10
//	    GPIOA->CRH |=  (0x4 << 8);  // MODE10 = 10
}

//void init_PB(){
//	/* 1. Enable clock GPIOB*/
//	RCC->APB2ENR |= (1 << 3); //GPIOB
//	/* 2. Cau hinh PB6 output push-pull 2MHz*/
//	GPIOB->CRL &= ~(0xF << 24); //clear CNF6 & MODE6
//	GPIOB->CRL |=  (0x2 << 24); //MODE6 = 10
//	/* 3. Cau hinh PB7 output push-pull 2MHz*/
//	GPIOB->CRL &= ~(0xF << 28); //clear CNF7 & MODE7
//	GPIOB->CRL |=  (0x2 << 28); //MODE7 = 10
//}
//Ham dieu khien toc do
void Speed(uint16_t tocdo){
	GPIOA->ODR |= ((1 << 0) | (1 << 1));
	delay(tocdo);
	GPIOA->ODR &= ~((1 << 0) | (1 << 1));
	delay(1000);
}
//Ham dieu khien tien
void Tien(){
	GPIOA->ODR |= (1 << 4) | (1 << 6);
	GPIOA->ODR &= ~((1 << 5) | (1 << 7));
}
//Ham dieu khien lui
void Lui(){
	GPIOA->ODR |= (1 << 5) | (1 << 7);
	GPIOA->ODR &= ~((1 << 4) | (1 << 6));
}
//Ham dieu khien quay trai
void Trai(){
	GPIOA->ODR |= (1 << 4);
	GPIOA->ODR &= ~((1 << 5) | (1 << 7) | (1 << 6));
}
//Ham dieu khien quay phai
void Phai(){
	GPIOA->ODR |= (1 << 6);
	GPIOA->ODR &= ~((1 << 5) | (1 << 7) | (1 << 4));
}
//Ham dieu khien dung
void Dung(){
	GPIOA->ODR &= ~((1 << 5) | (1 << 7) | (1 << 4) | (1 << 6));
}

void delay(uint32_t t){
	int i,j;
	for(i=0;i<t;i++){
		for(j=0;j<t;j++){
		}
	}
}

uint16_t clear, red, green, blue;
int main(void)
{
//	  char st[64];char *st1="Read color from TCS34725 using STM32 \r\n";

		init_PA();
//		Usart_Int(115200);

		while(1)
		{
			Tien();
			Speed(3000);
			Trai();
			Speed(3000);
			Tien();
			Speed(3000);
			Phai();
			Speed(3000);
			Lui();
			Speed(3000);
			Dung();
			Speed(3000);
		}
}
