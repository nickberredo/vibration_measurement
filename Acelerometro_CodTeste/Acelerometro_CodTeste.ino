
#include <Wire.h>
#include <SD.h>
#include <SPI.h>


//SD
File myFile;


long accelX, accelY, accelZ;
float gForceX, gForceY, gForceZ;

long gyroX, gyroY, gyroZ;
float rotX, rotY, rotZ;


void setup () 
{
  Serial.begin(9600);
  Wire.begin();
  
  //SD
  while (!Serial) 
  {
    ; // wait for serial port to connect. Needed for native USB port only
  }
  
  if(!SD.begin(4))
  {
    Serial.println("Não iniciou SD");
  } 
  
  else
  {
    Serial.println("\n\nIniciou SD\n\n");
  }

  myFile = SD.open("acel.txt", FILE_WRITE);
  if (myFile)
  {
    
    myFile.println("\n\n\nTESTE NOVO ----------------------------------------------------------------------------------------------");
    myFile.close();
  }
  
  //ACELEROMETRO
  setupMPU();
}


void loop () 
{
  recordAccelRegisters();
  recordGyroRegisters();
  printData();
  saveData();
  delay(100);

}


void setupMPU ()
{
  Wire.beginTransmission(0b1101000); //This is the I2C adress of the MPU (b1101000/b1101001 when the ACO pin is low/high
  Wire.write(0x6B); //Acessing the registers 6B - Power Managemente
  Wire.write(0b00000000); //Setting SLEEP register to 0. 
  Wire.endTransmission();
  
  Wire.beginTransmission(0b1101000);
  Wire.write(0x1B); //Acessign the register 1B - Gyroscope Configuration
  Wire.write(0x00000000); //Setting the gyro to full scale +/- 250 degrees/sec
  Wire.endTransmission();
  
  Wire.beginTransmission(0b1101000);
  Wire.write(0x1C); //Acessign the register 1C - Accelerometer Configuration
  Wire.write(0b00000000); //Setting the accel to +/- 2g
  Wire.endTransmission();
}


void recordAccelRegisters ()
{
  Wire.beginTransmission(0b1101000); //I2C adress of the MPU
  Wire.write(0x3B); //Starting register for Accel Readings
  Wire.endTransmission();
  
  Wire.requestFrom(0b1101000,6); //Request 6 bytes from Accel Registers (3B-40)
  while(Wire.available() < 6); //Wire.avaiable returns the number of bytes available
  accelX = Wire.read()<<8 | Wire.read(); //Store first two bytes
  accelY = Wire.read()<<8 | Wire.read(); //Store middle two bytes
  accelZ = Wire.read()<<8 | Wire.read(); //Store last two bytes
  
  processAccelData();
}


void processAccelData ()
{
  gForceX = accelX / 16384.0; //LSB Sensitivity
  gForceY = accelY / 16384.0; 
  gForceZ = accelZ / 16384.0;
}


void recordGyroRegisters ()
{
  Wire.beginTransmission(0b1101000); //I2C adress of the MPU
  Wire.write(0x43); //Starting register for Gyro Readings
  Wire.endTransmission();
  
  Wire.requestFrom(0b1101000,6); //Request 6 bytes from Accel Registers (3B-40)
  while(Wire.available() < 6); //Wire.avaiable returns the number of bytes available
  gyroX = Wire.read()<<8 | Wire.read(); //Store first two bytes
  gyroY = Wire.read()<<8 | Wire.read(); //Store middle two bytes
  gyroZ = Wire.read()<<8 | Wire.read(); //Store last two bytes
  
  processGyroData();
}


void processGyroData()
{
  rotX = gyroX / 131.0; //LSB Sensitivity
  rotY = gyroY / 131.0; 
  rotZ = gyroZ / 131.0;
}


void printData ()
{
  Serial.print("Gyro (deg)   ");
  Serial.print("X = ");
  Serial.print(rotX);
  Serial.print(" | Y = ");
  Serial.print(rotY);
  Serial.print(" | Z = ");
  Serial.print(rotZ);

  Serial.print("  |  Accel (g)   ");
  Serial.print("X = ");
  Serial.print(gForceX);
  Serial.print(" | Y = ");
  Serial.print(gForceY);
  Serial.print(" | Z = ");
  Serial.println(gForceZ);
}


void saveData ()
{
  myFile = SD.open("acel.txt",FILE_WRITE);
  if(myFile)
  {/*
    myFile.print("Gyro (deg)  | ");
    myFile.print("X = ");
    myFile.print(rotX);
    myFile.print(" | Y = ");
    myFile.print(rotY);
    myFile.print(" | Z = ");
    myFile.print(rotZ);
    */
    myFile.print("Tempo (ms) | ");
    myFile.print(millis());
    myFile.print("  |  Accel (g)  | ");
    myFile.print("X = ");
    myFile.print(gForceX);
    myFile.print(" | Y = ");
    myFile.print(gForceY);
    myFile.print(" | Z = ");
    myFile.println(gForceZ);          
    myFile.close();
  }
}



