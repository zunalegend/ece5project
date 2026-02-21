#include <LiquidCrystal.h>
#include <Wire.h>

// Initialize the library with the interface pins
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const int mpu = 0x68;
int16_t accX, accY, accZ;

// Current position of the dot
int posX = 0; 
int posY = 0;

// Timing for movement speed
unsigned long lastMoveTime = 0;
int moveDelay = 300; // Adjust this to change game difficulty

// Custom "Dot" character bitmap
byte dotChar[8] = {
  B00000,
  B00000,
  B01110,
  B01110,
  B01110,
  B00000,
  B00000,
  B00000
};

void setup() {
  lcd.begin(16, 2);
  
  // Create the custom character at slot 0
  lcd.createChar(0, dotChar);
  
  lcd.setCursor(posX, posY);
  lcd.write(byte(0)); // Draw initial dot

  // 1. Initialize MPU-6050 (Wake it up)
  // The MPU-6050 starts in sleep mode. We must write 0 to 
  // the PWR_MGMT_1 register (0x6B) to wake it up.
  Wire.beginTransmission(mpu);
  Wire.write(0x6B); 
  Wire.write(0);    
  Wire.endTransmission(true);

}

void loop() 
{
  Wire.beginTransmission(mpu);
  Wire.write(0x3B); 
  Wire.endTransmission(false); // Restart to keep connection active
  Wire.requestFrom(mpu, 6, true);

  // Combine high and low bytes for each axis
  accX = Wire.read() << 8 | Wire.read(); 
  accY = Wire.read() << 8 | Wire.read(); 
  accZ = Wire.read() << 8 | Wire.read(); 

  // 3. Print values as a 3-column table
  Serial.print(accX);
  Serial.print("\t");
  Serial.print(accY);
  Serial.print("\t");
  Serial.println(accZ);

  // Check if it's time to move (non-blocking delay)
  if (millis() - lastMoveTime > moveDelay) {
    updateMovement();
    lastMoveTime = millis();
  }
}

void updateMovement() {
  int oldX = posX;
  int oldY = posY;

  // Horizontal Movement
  if (accY >= 1500 && accY < 10000) { posX += 1; }
  else if (accY >= 10000) { posX += 2; }
  else if (accY >= -10000 && accY < -1500) { posX -= 1; }
  else if (accY < -10000) { posX -= 2; }

  // Vertical Movement
  if (accX >= 1500) { posY = 0; }
  else if (accX < 0) { posY = 1; }

  // Constrain the dot to the screen boundaries
  posX = constrain(posX, 0, 15);
  posY = constrain(posY, 0, 1);

  // Only redraw if the position actually changed
  if (posX != oldX || posY != oldY) {
    lcd.clear(); // Clear the screen for the new frame
    // Note: In a real maze, you'd redraw the walls here
    lcd.setCursor(posX, posY);
    lcd.write(byte(0));
  }
}

