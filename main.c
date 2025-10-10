
#include "LCD.h"


int main(void)
{	
	
	LCD_init();   // 초기화    
	_delay_ms(100); // 안정화

	LCD_string(0, 0,"Hello, World!"); //1행 1열에 문자열 출력
	
	LCD_string(1, 0,"JMOD-128 LCD"); // 2행 1열에 문자열 출력

	while (1) //
	{
		
	}
}