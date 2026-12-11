#include <SPI.h>
#include <mcp2515.h>

// ─── DEFINES & PIN CONFIGURATION ───────────────────────────────────────────
#define DTC_OVERHEAT 0xFA
#define DTC_DISCONNECTED 0xFB
#define DTC_DISTINVALID 0xFB
#define RTR_ERROR 0xFF

#define trigg 6
#define echo 5
#define gas A0

// ─── GLOBAL VARIABLES & CAN FRAME OBJECTS ──────────────────────────────────
int dist=0;
int gasd=0;
int time=0;
struct can_frame canMsg1;
struct can_frame canMsg2;
struct can_frame txFrame;
struct can_frame rxFrame;
MCP2515 mcp2515(10);
int id1=0;


// ─── SETUP ──────────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);
  SPI.begin();
  canMsg1.can_id  = 0x040;
  canMsg1.can_dlc = 1;
  canMsg2.can_id  = 0x090;
  canMsg2.can_dlc = 1;

  while (!Serial);
  pinMode(gas,INPUT);
  pinMode(echo,INPUT);
  pinMode(trigg,OUTPUT);
  digitalWrite(trigg, LOW);
  mcp2515.reset();
  mcp2515.setBitrate(CAN_500KBPS,MCP_8MHZ);
  mcp2515.setNormalMode();
  Serial.println("Write to CAN");

}

void loop() {

  // ─── SENSOR READING ───────────────────────────────────────────────────────
  int gasr=0;
  gasr=analogRead(gas);
  gasd = map(constrain(gasr, 0, 1023), 0, 1023, 0, 200);
  digitalWrite(trigg, LOW);
  delay(2);
  digitalWrite(trigg, HIGH);
  delay(10);
  digitalWrite(trigg, LOW);
  time = pulseIn(echo, HIGH);
  dist = (time * 0.034) / 2;
 
  // ─── FAULT / DTC VALIDATION ───────────────────────────────────────────────
  if (gasd>=200){
    gasd=DTC_OVERHEAT;
  }else if(isnan(gasd)){
    gasd=DTC_DISCONNECTED;
  }else{
    gasd=gasd;
  }

   if (dist<2 || dist>400){
    dist=DTC_DISTINVALID;
  }else{
    dist=dist;
  }

  // ─── CAN RECEIVE & TRANSMIT ───────────────────────────────────────────────
  if (mcp2515.readMessage(&rxFrame) == MCP2515::ERROR_OK) {

  if (rxFrame.can_id & CAN_RTR_FLAG) {
      id1 = rxFrame.can_id & CAN_SFF_MASK;
      Serial.print("\nRTR RECEIVED FROM ID: ");
      Serial.println(id1, HEX);
      handleRTR(id1);
  }
}else{
    Serial.print("\n GAS :");
    Serial.print(gasd);
    Serial.print("\n DISTANCE    :");
    Serial.print(dist);
    canMsg1.data[0] = gasd;
    canMsg2.data[0] = dist;
    mcp2515.sendMessage(&canMsg1);
    mcp2515.sendMessage(&canMsg2);
    Serial.print("\n Data transmitted");
    Serial.print("\n BUS IDLE");
    Serial.print("\n");
    delay(5000);
  
  }
  
}

// ─── RTR HANDLER ─────────────────────────────────────────────────────────────
  void handleRTR(int id1){
    if (id1 == 0x040){
          txFrame.can_id  = 0x040;
          txFrame.can_dlc = 1;
          txFrame.data[0] = gasd;   
          mcp2515.sendMessage(&txFrame);
          Serial.print("\n sent gas data");
          delay(3000);
          Serial.print("\n SWITCHING TO NORMAL MODE");
    }else if (id1 == 0x090){
          txFrame.can_id  = 0x090;
          txFrame.can_dlc = 1;
          txFrame.data[0] = dist;   
          mcp2515.sendMessage(&txFrame);
          Serial.print("\n sent distance");
          delay(3000);
          Serial.print("\n SWITCHING TO NORMAL MODE");
    } else{
          txFrame.can_id  = 0x000;
          txFrame.can_dlc = 1;
          txFrame.data[0] = RTR_ERROR;   
          mcp2515.sendMessage(&txFrame);
          Serial.println("\n rtr request error"); 
          Serial.print("\n SWITCHING TO NORMAL MODE");
    }
    return;
  }