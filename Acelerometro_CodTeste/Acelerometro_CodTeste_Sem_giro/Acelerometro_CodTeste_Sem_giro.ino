#include <Wire.h>
#include <SD.h>
#include <SPI.h>


//SD
File myFile;


float sigX, sigY, sigZ; //outputs
float gForceX, gForceY, gForceZ; //processed acceleration data
int ADXL345 = 0x53; //ADXL345 I2C address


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
  setupADXL();
}


void loop () 
{
  recordAccelRegisters();
  printData();
  saveData();
  delay(100);

}


void setupADXL ()
{
  Serial.begin(9600); // Initiate serial communication for printing the results on the Serial monitor
  Wire.begin(); // Initiate the Wire library
  // Set ADXL345 in measuring mode
  Wire.beginTransmission(ADXL345); // Start communicating with the device 
  Wire.write(0x2D); // Access/ talk to POWER_CTL Register - 0x2D
  // Enable measurement
  Wire.write(8); // (8dec -> 0000 1000 binary) Bit D3 High for measuring enable 
  Wire.endTransmission();
  delay(10);
}


void recordAccelRegisters ()
{
  // === Read acceleromter data === //
  Wire.beginTransmission(ADXL345);
  Wire.write(0x32); // Start with register 0x32 (ACCEL_XOUT_H)
  Wire.endTransmission(false);
  Wire.requestFrom(ADXL345, 6, true); // Read 6 registers total, each axis value is stored in 2 registers
 
  sigX = ( Wire.read()| Wire.read() << 8); // X-axis value
  sigY = ( Wire.read()| Wire.read() << 8); // Y-axis value
  sigZ = ( Wire.read()| Wire.read() << 8); // Z-axis value
  processAccelData();
}


void processAccelData ()
{
  //For a range of +-2g, we need to divide the raw values by 256, according to the datasheet
  gForceX = sigX / 256;
  gForceY = sigY / 256; 
  gForceZ = sigZ / 256;
}


void printData ()
{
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
  {
    myFile.print("Tempo(ms) = ");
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



