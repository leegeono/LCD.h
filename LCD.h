/*
 * LCD.h
 *
 * Created: 2025-09-06 오후 6:19:57
 *  Author: 건오
 * Description:
 *   HD44780 LCD를 4비트 모드로 제어하기 위한 헤더 파일.
 *   - 데이터 라인: D4~D7 (PORTD)
 *   - 제어 라인: RS, E (PORTA)
 *   - 주요 기능: 명령어 전송, 문자 출력, 문자열 출력
 */ 


#ifndef LCD_H_
#define LCD_H_

#define F_CPU 16000000UL // CPU 클록 주파수 (16MHz)
#include <avr/io.h>
#include <util/delay.h>

//  핀 매핑 (Pin Mapping) //

// 데이터 라인 (D4~D7) : PORTD 사용
#define LCD_DATA_PORT  PORTD
#define LCD_DATA_DDR   DDRD

// 제어 라인 (Rs, E) : PORTA 사용
#define LCD_CTRL_PORT  PORTA
#define LCD_CTRL_DDR   DDRA

#define LCD_RS     PA1  // 0 = 명령어 , 1 = 데이터
#define LCD_E      PA0  // Enable 신호 -> 타이밍 제어

// LCD 데이터 비트 핀 (4비트 모드)
#define LCD_D4_PIN PD4 
#define LCD_D5_PIN PD5
#define LCD_D6_PIN PD6 
#define LCD_D7_PIN PD7

// LCD 명령어 코드 정의 
#define LCD_CLEAR 0x01 // 화면 클리어
#define LCD_HOME  0x02 // 커서 홈 위치로 이동
#define LCD_ENTRY_MODE 0x06 // 커서 자동 증가 설정 
#define LCD_DISPLAY_ON 0x0C // 디스플레이 ON , 커서 OFF
#define LCD_DISPLAY_OFF  0x08 // 디스플레이 OFF
#define LCD_FUNCTION_SET 0x28 // 4비트 모드, 2라인, 5x8 도트


void LCD_init(void); // LCD 초기화 함수 -> 4비트 모드 진입 , 초기 시퀀스
void LCD_command(uint8_t command); // 명령어 동작 함수
void LCD_data(uint8_t data); // 문자열 출력 함수
void LCD_string(uint8_t row, uint8_t col, const char *string); // 문자 출력과 위치 지정 함수



#endif /* LCD_H_ */