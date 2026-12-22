/*
 * eLSI-Sprint-2 | Task 1B: Reading the line sensors (ADC)     (50 marks)
 *
 * When you press Build & Run, the robot drives itself straight along the road
 * (0.2 m/s for 10 s). Your program does not drive: it only reads the sensors. Write a program that:
 *
 *   1. Sets up the TLC1543 ADC pins and Serial at 115200 baud.
 *   2. Every 50 ms, reads all five line sensors by talking to the TLC1543
 *      yourself (no library), and decides between which two sensors the
 *      white line is.
 *   3. Prints ONE line every 50 ms:
 *
 *          millis,pair        e.g.  1250,3-4
 *
 *      pair = 1-2, 2-3, 3-4 or 4-5   (IR1 is on the robot's left)
 *             0                       when no sensor sees the line
 *
 * TLC1543 wiring:  CS = D10 (PB2)   DATA OUT = D11 (PB3)
 *                  ADDRESS = D12 (PB4)   I/O CLOCK = D13 (PB5)
 *                  IR1..IR5 = channels 0..4
 *
 * The Instructions tab explains the ADC protocol step by step, and the grading.
 */

// Pins (TLC1543 ADC, IR1..IR5 = channels 0..4):
//   CS        = D10 (PB2)  output, active low
//   DATA OUT  = D11 (PB3)  input
//   ADDRESS   = D12 (PB4)  output
//   I/O CLOCK = D13 (PB5)  output
// Serial: 115200 baud. Print one line every 50 ms:  millis,pair   (e.g. 1250,3-4)
#include<Arduino.h>
constexpr uint8_t CS_PIN=10;
constexpr uint8_t DATA_PIN=11;
constexpr uint8_t ADDR_PIN=12;
constexpr uint8_t CLK_PIN=13;
constexpr uint16_t BLACK_LEVEL=120;
constexpr unsigned long SAMPLE_INTERVAL_MS=50;
unsigned long lastSample=0;
uint16_t adcTransfer(uint8_t channel)
{
  uint16_t value=0;
  digitalWrite(CS_PIN,LOW);

  for (uint8_t clock=0;clock<10;++clock)
    {
      if (clock<4){
        digitalWrite(ADDR_PIN,(channel>>(3 - clock))&1);}
      value=(value<<1) | digitalRead(DATA_PIN);
      digitalWrite(CLK_PIN,HIGH);
      digitalWrite(CLK_PIN,LOW);
    }
  for (uint8_t clock=0; clock<2;++clock){
    digitalWrite(CLK_PIN,HIGH);
    digitalWrite(CLK_PIN,LOW);
  }
  digitalWrite(CS_PIN,HIGH);
  return value;
  
}
void readSensors(uint16_t readings[5]){
  (void)adcTransfer(0);
  for (uint8_t channel=0;channel<4;++channel){
    readings[channel]=adcTransfer(channel+1);}
  readings[4]=adcTransfer(0);
}
const char* findLinePair(const uint16_t readings[5]){
  constexpr uint16_t weights[5]={0,1000,2000,3000,4000};
  uint32_t signalSum=0;
  uint32_t weightedSum=0;
  for (uint8_t i=0;i<5;++i){
    const uint16_t signal=
    readings[i]>BLACK_LEVEL?readings[i]-BLACK_LEVEL:0;

    signalSum+=signal;
    weightedSum+=static_cast<uint32_t>(signal)*weights[i];}
  if (signalSum==0){
    return "0";
  }
  const uint32_t position=weightedSum/signalSum;
  if (position<1000) return "1-2";
  if (position<2000) return "2-3";
  if (position<3000) return "3-4";
  return "4-5";
}
void setup()
{
  pinMode(CS_PIN,OUTPUT);
  pinMode(ADDR_PIN,OUTPUT);
  pinMode(CLK_PIN,OUTPUT);
  pinMode(DATA_PIN,INPUT);

  digitalWrite(CS_PIN,HIGH);
  digitalWrite(CLK_PIN,LOW);
  digitalWrite(ADDR_PIN,LOW);
  Serial.begin(115200);
}

void loop()
{
  const unsigned long now=millis();

  if (now - lastSample >= SAMPLE_INTERVAL_MS){
    lastSample=now;
    uint16_t readings[5];
    readSensors(readings);
    Serial.print(now);
    Serial.print(',');
    Serial.println(findLinePair(readings));
  }

}
    

