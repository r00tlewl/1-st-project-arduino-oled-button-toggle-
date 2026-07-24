#include <Wire.h>
 #include <Adafruit_GFX.h>
  #include <Adafruit_SSD1306.h>
  #define SCREEN_WIDTH 128
  #define SCREEN_HEIGHT 64
  Adafruit_SSD1306 display(SCREEN_WIDTH,SCREEN_HEIGHT,&Wire,-1);
 bool state = false;
void setup() {
  Wire.begin();
  pinMode(4, OUTPUT);
  pinMode(3, INPUT_PULLUP);
  if(!display.begin(SSD1306_SWITCHCAPVCC,0x3C)){
Serial.println("Display error!");
for(;;);
}
updateDisplay();
}

void loop() {
  // 1. Проверяем: если кнопка была нажата
  if (digitalRead(3) == LOW) {
    delay(50); // Ждем 50 мс, чтобы отсечь случайный дребезг контактов
    
    // 2. БЛОКИРОВКА: пока кнопка зажата, программа просто ждет на этой строчке
    while (digitalRead(3) == LOW) {
      // Ничего не делаем, ждем пока палец отпустят
    }
    
    delay(50); // Ждем еще 50 мс после отпускания кнопки
    
    // 3. Кнопку отпустили! Только теперь переключаем флаг
    state = !state; 
    
    // 4. Обновляем состояние светодиода
    if (state == true) {
      digitalWrite(4, HIGH);
    } else {
      digitalWrite(4, LOW);
    }
    updateDisplay();
  }
}
void updateDisplay(){
  display.clearDisplay();
  display.setTextSize(2);
display.setTextColor(SSD1306_WHITE);
display.setCursor(20,25);
  if(state == true){
    display.print("LED:ON");
  }
else{
  display.print("LED:OFF");
}
display.display();
}
