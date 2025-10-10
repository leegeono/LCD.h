
/*
 * LCD.c
 *
 * 함수 : 
 *   - LCD_init(): 초기화 및 기본 설정 수행
 *   - LCD_command(): 명령어 전송
 *   - LCD_data(): 문자 데이터 전송
 *   - LCD_string(): 문자열 출력
 *   - 내부 static 함수로 Enable 펄스 제어 및 커서 이동 구현
 *
 * 하드웨어 :
 *   - 제어핀: RS → PA1, E → PA0
 *   - 데이터핀: D4~D7 → PD4~PD7

 */




#include "LCD.h" 

// 전송을 위한 함수
static inline void Toggle_E(void)
{
	LCD_CTRL_PORT |= (1 << LCD_E); // E-> high 데이터 읽을 준비
	_delay_us(1);
	LCD_CTRL_PORT &= ~((1 << LCD_E)); // E-> LOW 데이터 읽음
	_delay_us(50); // 명령 안정화 시간
}

// 상위 4비트를 전송하는 함수
static inline void initPulse(uint8_t upbits)
{
	LCD_CTRL_PORT &= ~((1 << LCD_RS)); // 명령모드 (Rs -> LOW) 
	LCD_DATA_PORT = (LCD_DATA_PORT & 0x0F) | ((upbits << 4) & 0xF0); // 상위 4비트를 전송
	Toggle_E(); // 전송 
}

// 커서를 원하는 위치로 이동하는 함수
static inline void LCD_movecursor(uint8_t row, uint8_t col)
{
	uint8_t addr;
	
	if (row > 1 || col > 15) // 범위 벗어나면 무시 (LCD 가로 2줄 세로 16줄)
	{
		return; 
	}
	else if (row == 0){
		addr =  col; // 1행을 의미
	}
	else {
		addr = 0x40 + col; // 2행을 의미
	}
	
	LCD_command(0x80 | addr); // 0x80 -> 1행 1열 OR 연산을 통해 커서 위치 맞추기 2행 1열은 0X80 + 0X40 = 0XC0부터
}


void LCD_init(void)
{
	// 데이터 및 제어핀 출력으로 설정
	LCD_CTRL_DDR |= (1 << LCD_RS) | (1 << LCD_E);
	LCD_DATA_DDR |= (1 << LCD_D4_PIN) | (1 << LCD_D5_PIN) | (1 << LCD_D6_PIN) | (1 << LCD_D7_PIN) ;
	
	// 모든 핀 LOW로 초기화
	LCD_CTRL_PORT &= ~((1 << LCD_RS) | (1 << LCD_E));
	LCD_DATA_PORT &= ~((1 << LCD_D4_PIN) | (1 << LCD_D5_PIN) | (1 << LCD_D6_PIN) | (1 << LCD_D7_PIN));
	
	
	_delay_ms(150); // 전원 안정화 대기
	
	// 초기화 시퀀스 (HD44780 데이터시트 기준)
	initPulse(0x03);
	_delay_ms(5);
	initPulse(0x03);
	_delay_us(150);
	initPulse(0x03);
	_delay_us(150);
	initPulse(0x02); 
	_delay_us(150); 
	// 4비트 모드 진입
	
	// LCD 기능 설정 및 초기화
	LCD_command(LCD_FUNCTION_SET);
	LCD_command(LCD_DISPLAY_OFF);
	LCD_command(LCD_CLEAR);
	LCD_command(LCD_ENTRY_MODE);
	LCD_command(LCD_DISPLAY_ON);
	
}

// 문자 LCD화면에 출력
void LCD_data(uint8_t data)
{
	LCD_CTRL_PORT &= ~((1 << LCD_RS) | (1 << LCD_E)); // E,Rs 초기화
	LCD_CTRL_PORT |= (1 << LCD_RS);  // 데이터 모드 (RS=1)
	
	// 상위 4비트 전송
	LCD_DATA_PORT = (LCD_DATA_PORT & 0x0F) | (data & 0xF0);
	Toggle_E();
	
	// 하위 4비트 전송
	LCD_DATA_PORT = (LCD_DATA_PORT & 0x0F) | ((data << 4) & 0xF0);
	Toggle_E();
	
}

// 문자열 LCD화면에 출력
void LCD_string(uint8_t row, uint8_t col, const char *string)
{
	LCD_movecursor(row,col); // 출력 시작 위치 설정
	
	while(*string != '\0')
	{
		LCD_data(*string);
		string++; //문자를 NULL값까지 출력 즉, 문자열 출력
	}
	
}

//  LCD 명령어 전송
void LCD_command(uint8_t command)
{
	LCD_CTRL_PORT &= ~((1 << LCD_RS) | (1 << LCD_E)); // 명령모드(RS=0) 면서 E 초기화
	
	// 상위 4비트 전송
	LCD_DATA_PORT = (LCD_DATA_PORT & 0x0F) | (command & 0xF0);
	Toggle_E();
	
	// 하위 4비트 전송
	LCD_DATA_PORT = (LCD_DATA_PORT & 0x0F) | ((command << 4) & 0xF0);
	Toggle_E();
	
	// 클리어/홈 명령은 요구시간이 길어서 별도 딜레이 필요
	if (command == LCD_CLEAR || command == LCD_HOME)
	{
		_delay_ms(2);
	}
	
}