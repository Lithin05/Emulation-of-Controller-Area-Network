#include <SPI.h>
#include <mcp2515.h>

struct can_frame canMsg;
struct can_frame rtrmsg;

MCP2515 mcp2515(10);   // CS pin

void setup() {
  Serial.begin(115200);
  SPI.begin();

  mcp2515.reset();
  mcp2515.setBitrate(CAN_500KBPS, MCP_8MHZ);
  mcp2515.setNormalMode();

  Serial.println("CAN Ready ");
}

// ----- RECEIVE FUNCTION ----
void normal() {
  if (mcp2515.readMessage(&canMsg) == MCP2515::ERROR_OK) {

    // Check RTR frame
    if (canMsg.can_id & CAN_RTR_FLAG) {
      Serial.print("RTR RECEIVED FROM ID: 0x");
      Serial.println(canMsg.can_id & CAN_SFF_MASK, HEX);
      return;
    }

    // Print CAN ID
    Serial.print("CAN ID: 0x");
    Serial.println(canMsg.can_id & CAN_SFF_MASK, HEX);

    // Print DLC
    Serial.print("DLC: ");
    Serial.println(canMsg.can_dlc);

    // Print Data
    Serial.print("DATA: ");
    for (int i = 0; i < canMsg.can_dlc; i++) {
      Serial.print(canMsg.data[i]);
      Serial.print(" ");
    }

    Serial.println();
    Serial.println("------------------");
  }
  return;
}

// -------- SEND RTR FUNCTION --------
void sendRTR(uint16_t id) {
  rtrmsg.can_id = (id & CAN_SFF_MASK) | CAN_RTR_FLAG; // 11-bit ID + RTR
  rtrmsg.can_dlc = 0; // RTR has no data

  if (mcp2515.sendMessage(&rtrmsg) == MCP2515::ERROR_OK) {
    Serial.print("RTR SENT WITH ID: 0x");
    Serial.println(id, HEX);
  } else {
    Serial.println("ERROR SENDING RTR");
  }
  return;
}

// -------- LOOP --------
void loop() {

  // Read HEX ID from Serial
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    uint16_t id = (uint16_t) strtol(input.c_str(), NULL, 16);
    Serial.print("Entered ID: 0x");
    Serial.println(id, HEX);
    sendRTR(id);
  }
  // Always listen for incoming messages
  normal();
  
}