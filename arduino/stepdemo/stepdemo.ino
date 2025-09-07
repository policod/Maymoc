// Run a A4998 Stepstick from an Arduino UNO.
// Paul Hurley Aug 2015 - http://www.instructables.com/id/Drive-a-Stepper-Motor-with-an-Arduino-and-a-A4988-/
int x; 
#define BAUD (9600)

void setup() 
{
  Serial.begin(BAUD);
  pinMode(4,OUTPUT); // Enable pin - chân khởi động - nối vào GND sẽ giúp ta bật động cơ bước, nối vô VCC động cơ bước được thả ra. Nôm na: GND = servo.attach, VCC = servo.detach
  pinMode(3,OUTPUT); // Dir - pin
  pinMode(2,OUTPUT); // Step pin
  
  digitalWrite(4,LOW); // Set Enable low
}

void loop() 
{
  digitalWrite(4,LOW); // Đặt Enable ở trạng thái LOW
  digitalWrite(3,HIGH); // Đặt Dir  ở trạng thái HIGH
  Serial.println("Cho chay 200 steps (1 vong)");

  for(x = 0; x < 500; x++) // Cho chay 1 vong
  {
    digitalWrite(2,LOW); // Output high
    delay(1); // chờ
    digitalWrite(2,HIGH); // Output low
    delay(1); // chờ
  }
   delay(1000); // dừng 1 s rồi quay tiếp
   
  Serial.println("Pause");
  delay(1000); // dừng 1 s rồi quay tiếp
  digitalWrite(3,LOW); // Đặt Dir  ở trạng thái HIGH
  Serial.println("Cho chay 200 steps (dao chieu)");
  for(x = 0; x < 500; x++) // Cho chay 1 vong
  {
    digitalWrite(2,LOW); // Output high
    delay(1); // chờ
    digitalWrite(2,HIGH); // Output low
    delay(1); // chờ
  }
   delay(1000); // dừng 1 s rồi quay tiếp
}
