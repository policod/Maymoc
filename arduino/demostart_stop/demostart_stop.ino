int button_state_start = 0;   // Start
int button_state_stop = 0;    // stop

int button_state_down = 0;    // trang thai nut nhan duoi
int button_state_up = 0;      // trang thai nut nhan tren
int endstop_down = 0;         // endstop duoi
int endstop_up = 0;           // endstop tren

int x;  

float n = 0;
float phut = 1; //thoi gian dao

int count = 0;
int limit = 10; //so lan dao xong


void setup() {
  // put your setup code here, to run once:
  pinMode(4,OUTPUT); // Enable pin
  pinMode(2,OUTPUT); // Step pin
  pinMode(3,OUTPUT); // Dir pin // High chay len, Low chay xuong
  
  //digitalWrite(6,LOW); // Set Enable low

  pinMode(9,INPUT);   // endstop duoi
  pinMode(10,INPUT);  // endstop tren
  pinMode(11,INPUT);  // Button chay xuong
  pinMode(12,INPUT);  // Button chay len

  pinMode(7,INPUT);   // Button start
  pinMode(6,INPUT);   // Button stop
}

void loop() {
  // put your main code here, to run repeatedly:
 button_state_start = digitalRead(7);
    button_state_stop = digitalRead(6);
    
    button_state_down = digitalRead(11);
    button_state_up = digitalRead(12);
// Chay tung buoc xuong ____________________________________________________

    while(button_state_stop == 1)
  {
    button_state_stop = digitalRead(6);
    endstop_down = digitalRead(9);
    //kiem tra trang thai cua endstop duoi
    if(endstop_down==1)
    {
      digitalWrite(4,HIGH); // Set Enable HIGH
      break;
    }

    else if(endstop_down ==0)
    {
      digitalWrite(4,LOW);  // ko co endstop cho dong co chay
      digitalWrite(3,HIGH); // cho chay xuong
        // chay tung buoc
       for(x = 0; x < 1; x++) // Cho chay 1 step
        {
          digitalWrite(2,LOW); // Output high
          delay(1); // chờ
          digitalWrite(2,HIGH); // Output low
          delay(1); // chờ
        }
    }
    
  }
// Chay tung buoc len ____________________________________________________________________

    while(button_state_start ==1)
    {
      button_state_up = digitalRead(7);
      endstop_up = digitalRead(10);
      //kiem tra trang thai cua endstop duoi
      if(endstop_up==1)
      {
        digitalWrite(4,HIGH); // Set Enable HIGH
        break;
      }
      else if(endstop_up == 0)
      {
        digitalWrite(4,LOW);  // ko co endstop cho dong co chay
        digitalWrite(3,LOW); // cho chay len
        // chay tung buoc
        for(x = 0; x < 1; x++) // Cho chay 1 step
          {
            digitalWrite(2,LOW); // Output high
            delay(1); // chờ
            digitalWrite(2,HIGH); // Output low
            delay(1); // chờ 
           }
       }
    }

}
