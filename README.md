## Smart Solar Panel - 8051, ESP8266

- A solar panel prototype that detects light and will turn to angles with the largest amount of recorded photovoltaics


## Features

- 4 LDRs record external light and convert to digital voltaic values
- Use of "Find-Max" algorithm to determine the best angle
- 2 Servo Motors (verticle and horizontal axes) that turn the solar panel accordingly
- Solar panel records photovoltaics values
- Values recorded by LDRs and the solar panel will be displayed on LCD
- Use of feedback-loop technique to keep updating the previous best angle


## Hardware Requirements

- 8051 board
- ESP12 chip
- 8051 LCD
- Regular solar panel
- 4 LDRs (Light Dependent Resistor)
- 2 servo motors
- Supporting mechanical plastic frame


## Usage

1. Initiate by scanning the prototype with either sunlight or artificial light source (e.g. phone apps)
2. LDRs will record & store photovoltaic values when first turned on 
3. Algorithms are deployed to calculate & compare which angle provides the most energy
4. 2 servo motors will spin consecutively to the determined angle
5. Feedback-loop algorithm will keep updating the current angle as the previous best angle
6. The whole process starts again


## Video Reel

https://drive.google.com/file/d/1x-YxP_w6jsr8jt5iIYRc67tFMTzUkNRW/view?usp=drive_link


## Author

Khuong Le and teammates