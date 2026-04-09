
void LEER_DIREC(uint8_t *v1, uint8_t *v2) {
  uint8_t retA = 0, retB = 0;
  uint8_t pinsA[] = {MA0, MA1, MA2, MA3, MA4, MA5};
  uint8_t pinsB[] = {MB0, MB1, MB2, MB3, MB4, MB5};

  for (uint8_t i = 0; i < 6; i++) {
    if (digitalRead(pinsA[i])) retA |= (1 << i);
    if (digitalRead(pinsB[i])) retB |= (1 << i);
  }
  *v1 = retA;
  *v2 = retB;
}

uint8_t LECTURA_BUS() {
  uint8_t pinesDato[] = {S0, S1, S2, S3, S4, S5, S6, S7};
  uint8_t dato = 0;
  uint8_t conteo = 0; 
  
  // 2. CAMBIO: Quitamos PULLUP del bus de datos
  for(uint8_t i = 0; i < 8; i++) pinMode(pinesDato[i], INPUT);
  pinMode(PARIDADOUT, INPUT); 

  for (uint8_t i = 0; i < 8; i++) {
    if (digitalRead(pinesDato[i])) { // Asumimos que físico = 1
      dato |= (1 << i);
      conteo++; 
    }
  }

  uint8_t paridadLeida = digitalRead(PARIDADOUT); 
  uint8_t paridadCalculada = conteo % 2;          
  
  if (paridadLeida != paridadCalculada) {
    ERRORPARIDAD = 1;
    digitalWrite(ERROR, HIGH); 
    dato = 0;
    lcd.setCursor(0, 1);
    lcd.print("error           "); // Espacios para limpiar
  } else {
    ERRORPARIDAD = 0;
    digitalWrite(ERROR, LOW); 
    lcd.setCursor(0, 1);
    lcd.print("Guardando: ");
    lcd.print(dato); 
    lcd.print("   "); // Espacios para limpiar
  }
  
  return dato; 
}

void ESCRITURA_BUS(uint8_t dato) {
  uint8_t conteo = 0;
  uint8_t pinesDato[] = {S0, S1, S2, S3, S4, S5, S6, S7};
  
  // 3. CAMBIO: Secuencia anti-cortocircuito para que enciendan los LEDs
  digitalWrite(PIN_OE, HIGH); // Bloqueamos al chip externo primero
  
  for(uint8_t i = 0; i < 8; i++) pinMode(pinesDato[i], OUTPUT);
  pinMode(PARIDADOUT, OUTPUT); 
  
  for (uint8_t i = 0; i < 8; i++) {
    uint8_t bitActual = (dato >> i) & 0x01;
    if (bitActual) conteo++;
    digitalWrite(pinesDato[i], bitActual); 
  }
  digitalWrite(PARIDADOUT, conteo % 2);

  digitalWrite(PIN_LATCH, LOW);  
  delay(1);                      
  digitalWrite(PIN_LATCH, HIGH); 
  delay(1);                      
  digitalWrite(PIN_LATCH, LOW);  
  
  // ¡CLAVE! Liberamos el bus pasando a INPUT
  for(uint8_t i = 0; i < 8; i++) pinMode(pinesDato[i], INPUT); 
  pinMode(PARIDADOUT, INPUT); 

  // Activamos el chip externo para que maneje los LEDs
  digitalWrite(PIN_OE, LOW);

  lcd.setCursor(0, 1);
  lcd.print("Leyendo: ");
  lcd.print(dato);
  lcd.print("    "); // Espacios para limpiar
}

uint8_t ESCRITURA_LECTURA(uint8_t filas, uint8_t columnas, uint8_t modo) {
  if (filas >= 45 || columnas >= 45) return 0;

  if (modo) { 
    RAM[filas][columnas] = LECTURA_BUS();
  } else { 
    ESCRITURA_BUS(RAM[filas][columnas]); 
  }
  return 1;
}

void LIMPIAR_LEDS() {
  uint8_t pinesDato[] = {S0, S1, S2, S3, S4, S5, S6, S7};
  
  digitalWrite(PIN_OE, HIGH); // Apagar OE antes de usar OUTPUT
  
  for(uint8_t i = 0; i < 8; i++) {
    pinMode(pinesDato[i], OUTPUT);
    digitalWrite(pinesDato[i], LOW); 
  }
  pinMode(PARIDADOUT, OUTPUT);
  digitalWrite(PARIDADOUT, LOW);    
  
  digitalWrite(PIN_LATCH, LOW);  
  delay(1);                      
  digitalWrite(PIN_LATCH, HIGH); 
  delay(1);                      
  digitalWrite(PIN_LATCH, LOW);  

  for(uint8_t i = 0; i < 8; i++) pinMode(pinesDato[i], INPUT);
  pinMode(PARIDADOUT, INPUT);
}