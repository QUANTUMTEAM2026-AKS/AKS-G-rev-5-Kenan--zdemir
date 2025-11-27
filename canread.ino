/* Bu kod kenan özdemir tarafından hazırlanmıştır */

#include <SPI.h>
#include <mcp2515.h>

struct can_frame canMsg;
MCP2515 mcp2515(10);  // CS pini 10

void setup() {
  Serial.begin(115200);
  while (!Serial);

  // MCP2515 başlat
  mcp2515.reset();
  mcp2515.setBitrate(CAN_125KBPS);
  mcp2515.setNormalMode();
  Serial.println("CAN alici basladi");
}

void loop() {
  // Mesaj geldi mi kontrol et
  if (mcp2515.readMessage(&canMsg) == MCP2515::ERROR_OK) {
    Serial.print("Gelen mesaj ID: 0x");
    Serial.println(canMsg.can_id, HEX);

    // İlk 4 byte'ı rastgele sayılar olarak al
    Serial.print("Gelen rastgele sayilar: ");
    for (int i = 0; i < 4; i++) {x
      Serial.print(canMsg.data[i]);
      Serial.print(";");
    }
    Serial.println();
  }
  delay(100);
}
