#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

#define MA0 2
#define MA1 3
#define MA2 4
#define MA3 5
#define MA4 6
#define MA5 7

#define MB0 8
#define MB1 9
#define MB2 10
#define MB3 11
#define MB4 12
#define MB5 13

#define RELOJ 23
#define WR 25

#define ERROR 27
#define S0 29
#define S1 31
#define S2 33
#define S3 35
#define S4 37
#define S5 39
#define S6 41
#define S7 43
#define PARIDADOUT 45
#define PIN_LATCH 47
#define PIN_OE 49

bool ERRORPARIDAD = 0, reloj, relojanterior = LOW;
volatile uint8_t RAM[45][45];
uint8_t MUL1, MUL2, MODO, paso_ram = 0;

uint8_t ENTRADAS[] = { MA0, MA1, MA2, MA3, MA4, MA5, MB0, MB1, MB2, MB3, MB4, MB5, RELOJ, WR };
uint8_t SALIDAS[] = { S0, S1, S2, S3, S4, S5, S6, S7, ERROR, PIN_LATCH };

void setup() {
  for (uint8_t j = 0; j < sizeof(ENTRADAS); j++) {
    // 1. CAMBIO: Entradas puras, sin Pull-up interno
    pinMode(ENTRADAS[j], INPUT_PULLUP); 
  }
  for (uint8_t j = 0; j < sizeof(SALIDAS); j++) {
    pinMode(SALIDAS[j], OUTPUT);
  }
  pinMode(PIN_OE, OUTPUT);
  digitalWrite(PIN_OE, HIGH); // HIGH = LEDs apagados (Alta impedancia)
  
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("RAM INICIADA");
}

void loop() {
  reloj = digitalRead(RELOJ);
  
  if (reloj == LOW && relojanterior == HIGH) {
    paso_ram++;
    if (paso_ram > 3) paso_ram = 0; 
    
    lcd.clear(); 
    
    switch (paso_ram) {
      case 1:
        ERRORPARIDAD = 0;         
        digitalWrite(ERROR, LOW); 
        digitalWrite(PIN_OE, HIGH);
        LIMPIAR_LEDS();
        break;
        
      case 2:
        lcd.print("2: LEYENDO MODO");
        MODO = digitalRead(WR);
        lcd.setCursor(0, 1);
        if(MODO) lcd.print("-> ESCRITURA");
        else lcd.print("-> LECTURA");
        break;
        
      case 3:
        lcd.print("3: EJECUTANDO..");
        if(ESCRITURA_LECTURA(MUL1, MUL2, MODO) == 0) {
          digitalWrite(ERROR, HIGH); 
        } else {
          if (ERRORPARIDAD == 1) {
            digitalWrite(ERROR, HIGH); 
          } else {
            digitalWrite(ERROR, LOW);  
          }
        }
        break;
        
      default:
        paso_ram = 0; 
        ERRORPARIDAD = 0;         
        digitalWrite(ERROR, LOW); 
        digitalWrite(PIN_OE, HIGH);
        LIMPIAR_LEDS();           
        lcd.setCursor(0, 0);
        lcd.print("RAM INICIADA"); 
        break;
    }
  }

  if (paso_ram == 1) {
    LEER_DIREC(&MUL1, &MUL2); 
    uint16_t dir_lineal = (MUL1 * 45) + MUL2;

    lcd.setCursor(0, 0);
    lcd.print("DIR: ["); 
    if(MUL1 < 10) lcd.print("0"); 
    lcd.print(MUL1); 
    lcd.print("]["); 
    if(MUL2 < 10) lcd.print("0");
    lcd.print(MUL2); 
    lcd.print("]   "); 

    lcd.setCursor(0, 1);
    if (MUL1 >= 45 || MUL2 >= 45) {
      lcd.print("FUERA DE RANGO!!"); 
    } else {
      lcd.print("Lineal: "); 
      lcd.print(dir_lineal);
      lcd.print("    "); 
    }
  }

  relojanterior = reloj;
}
  