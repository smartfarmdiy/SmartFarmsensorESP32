/* 
  Sketch Created by SMARTFARMDIY"
   

  Arduino IoT Cloud smartfarm description

*/





#include "arduino_secrets.h"

#include "thingProperties.h"

#include <DHT.h>

// Define DHT sensor pin and type
#define DHTPIN 2   // GPIO2 for DHT11 data pin
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// Define the pin for the soil moisture sensor (resistive type)
const int soilMoisturePin = 34;  
const int dryValue = 1023;   // Adjust after testing in dry soil
const int wetValue = 0;      // Adjust after testing in water

void setup() {
  // Initialize serial and wait for port to open:
  Serial.begin(9600);
  // This delay gives the chance to wait for a Serial Monitor without blocking if none is found
  delay(1000); 

    dht.begin();
  // Defined in thingProperties.h
  initProperties();

  // Connect to Arduino IoT Cloud
  ArduinoCloud.begin(ArduinoIoTPreferredConnection);
  
  /*
     ฟังก์ชันต่อไปนี้ช่วยให้คุณได้รับข้อมูลเพิ่มเติม
	ที่เกี่ยวข้องกับสถานะการเชื่อมต่อเครือข่ายและ IoT Cloud รวมถึงข้อผิดพลาด
	ยิ่งตัวเลขสูง คุณจะได้รับข้อมูลที่ละเอียดมากขึ้น
	ค่าเริ่มต้นคือ 0 (เฉพาะข้อผิดพลาด)
	ค่าสูงสุดคือ 4
 */
  setDebugMessageLevel(2);
  ArduinoCloud.printDebugInfo();
}

void loop() {
  ArduinoCloud.update();
  // Your code here 
   // Read data from the soil moisture sensor (resistive)
 // Read raw soil sensor value
  int rawValue = analogRead(soilMoisturePin);  // 0..4095
  Serial.print("Raw Soil Value: ");
  Serial.println(rawValue);

  // Map to percentage (adjust calibration after testing in dry & wet)
  soilMoisture = map(rawValue, 3500, 1000, 0, 100);  
  soilMoisture = constrain(soilMoisture, 0, 100);
  // Read data from DHT11
  temperature = dht.readTemperature();
  humidity = dht.readHumidity();

  // Debugging output
  Serial.print("Soil Moisture: ");
  Serial.print(soilMoisture);
  Serial.println("%");

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println("°C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println("%");

  delay(2500);
  
}

/*
  เนื่องจากตัวแปร Temperature เป็นตัวแปรแบบ READ_WRITE ดังนั้น onTemperatureChange() จะถูกเรียกใช้ทุกครั้งที่ได้รับค่าใหม่จาก IoT Cloud
*/
void onTemperatureChange()  {
  // Add your code here to act upon Temperature change
}

/*
 เนื่องจากค่าความชื้นเป็นตัวแปรแบบอ่านเขียนได้ ดังนั้นฟังก์ชัน onHumidityChange() จะถูกเรียกใช้ทุกครั้งที่ได้รับค่าใหม่จาก IoT Cloud
*/
void onHumidityChange()  {
  // Add your code here to act upon Humidity change
}

/*
  เนื่องจาก SoilMoisture เป็นตัวแปรแบบ READ_WRITE ดังนั้น onSoilMoistureChange() จะถูกเรียกใช้ทุกครั้งที่ได้รับค่าใหม่จาก IoT Cloud
*/
void onSoilMoistureChange()  {
  // Add your code here to act upon SoilMoisture change
}
