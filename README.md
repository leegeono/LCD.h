# ATmega128 LCD 제어 라이브러리 (4비트 모드)

이 프로젝트는 JMOD-128 보드에서 HD44780 LCD를 4비트 모드로 제어하기 위한 라이브러리입니다.  
Atmel Studio 환경에서 C언어로 작성되었으며, 최소한의 I/O 핀만 사용하도록 설계되었습니다.

## 주요 기능
- 4비트 통신 방식 (D4~D7 사용)
- `LCD_init()` : LCD 초기화  
- `LCD_command()` : 명령어 전송  
- `LCD_data()` : 데이터 전송  
- `LCD_string()` : 문자열 출력 (행/열 지정 가능)

## 하드웨어 연결

 RS -> PA1 
 E -> PA0 
 D4 -> PD4 
 D5 -> PD5 
 D6 ->PD6 
 D7 -> PD7 

