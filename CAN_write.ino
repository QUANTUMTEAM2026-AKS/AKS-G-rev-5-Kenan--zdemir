/* Bu kod kenan özdemir tarafından hazırlanmıştır */

#include <SPI.h>
#include <mcp2515.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#define ONE_WIRE_BUS A1  // DS18B20 bağlı pin

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

struct can_frame canMsg;
MCP2515 mcp2515(10);  // CS pini 10

void setup() {
  Serial.begin(115200);
  while (!Serial);

  // MCP2515 başlat
  mcp2515.reset();
  mcp2515.setBitrate(CAN_125KBPS);
  mcp2515.setNormalMode();
  Serial.println("CAN rastgele ve DS18B20 sicaklik gonderici basladi");

  // Dallas sensörü başlat
  sensors.begin();

  // Rastgelelik için seed
  randomSeed(analogRead(0));
}

void loop() {
  // DS18B20 sıcaklık oku
  sensors.requestTemperatures();
  float temperatureC = sensors.getTempCByIndex(0); // Sensörün 0. indeksini oku

  // Mesaj verilerini ayarla
  canMsg.data[0] = random(0, 100);                // Rastgele sayı
  canMsg.data[1] = random(0, 256);                // Rastgele sayı
  canMsg.data[2] = (byte)temperatureC;            // Sıcaklık sensörü sonucu (tam sayı °C)
  canMsg.data[3] = random(0, 256);                // Rastgele sayı

  // Mesaj ID ve uzunluğu
  canMsg.can_id  = 0x100; // Örnek ID
  canMsg.can_dlc = 8;     // 8 baytlık mesaj
  canMsg.data[4] = 0;
  canMsg.data[5] = 0;
  canMsg.data[6] = 0;
  canMsg.data[7] = 0;

  // Mesajı gönder
  mcp2515.sendMessage(&canMsg);

  // Seri portta göster
  Serial.print("Soc: "); Serial.print(canMsg.data[0]); Serial.print(" ");
  Serial.print("MinVoltaj: "); Serial.print(canMsg.data[1]); Serial.print(" ");
  Serial.print("Sıcaklık: "); Serial.print(canMsg.data[2]); Serial.print(" ");
  Serial.print("MaxVoltaj: "); Serial.println(canMsg.data[3]);

  delay(1000); // 1 saniye bekle
}
