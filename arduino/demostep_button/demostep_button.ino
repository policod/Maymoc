int state1 = 0;
int state2 = 0;
int stop1 = 0;
int x; 
void setup() 
{
  pinMode(13, OUTPUT); 
  pinMode(5,OUTPUT); // Step pin
  pinMode(4,OUTPUT); // Dir - pin
  digitalWrite(6,LOW); // Set Enable low

  pinMode(10,INPUT); // endstop1
  pinMode(11,INPUT); // Button
  pinMode(12,INPUT); // Button
}

void loop() 
{ 
  digitalWrite(6,LOW); // Set Enable low
  state1 = digitalRead(11);
  state2 = digitalRead(12);
  stop1 = digitalRead(10);
  while(stop1 ==1)
  {
    stop1 = digitalRead(10);
    digitalWrite(6,HIGH); // Set Enable high --> stop motor
  }
  if(state1 == 1)  
  {
    digitalWrite(4,HIGH); // Đặt Dir  ở trạng thái HIGH
    for(x = 0; x < 1; x++) // Cho chay 1 step
      {
        digitalWrite(5,LOW); // Output high
        delay(2); // chờ
        digitalWrite(5,HIGH); // Output low
        delay(2); // chờ
      }
  }

    if(state2 == 1)  
  {
    digitalWrite(4,LOW); // Đặt Dir  ở trạng thái HIGH
    for(x = 0; x < 1; x++) // Cho chay 1 step
      {
        digitalWrite(5,LOW); // Output high
        delay(2); // chờ
        digitalWrite(5,HIGH); // Output low
        delay(2); // chờ
      }
  }
}
