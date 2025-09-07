#include <avr/interrupt.h>

int button_state_start = 0;   // Start
int button_state_stop = 0;    // stop

int button_state_down = 0;    // trang thai nut nhan duoi
int button_state_up = 0;      // trang thai nut nhan tren
int endstop_down = 0;         // endstop duoi
int endstop_up = 0;           // endstop tren

int x;  

float n = 0;
float phut = 90; //thoi gian dao

int count = 0;
int limit = 288; //so lan dao xong

void setup()
{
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

//Serial.println("chuan bi vao chuong trinh start .............");
    //start();
    cli();                                  // tắt ngắt toàn cục
    /* Reset Timer/Counter1 */
    TCCR1A = 0;
    TCCR1B = 0;
    TIMSK1 = 0;
    
    /* Setup Timer/Counter1 */
    TCCR1B |= (1 << CS11) | (1 << CS10);    // prescale = 64
    TCNT1 = 3036;
    TIMSK1 = (1 << TOIE1);                  // Overflow interrupt enable 
  //--------------------------------------------------------------
    Serial.begin(9600);
//----------------------------------------------------------------------
}

void runup()
{
  
  while(endstop_up==0) // chay den het hanh trinh
  {
    endstop_up = digitalRead(10);
    digitalWrite(3,LOW); // cho chay len
    digitalWrite(4,LOW); // bat dong co
    if(endstop_up==1)
    {
        digitalWrite(4,HIGH); // Set Enable HIGH
        Serial.println("o tren");
        break;
    }
    for(x = 0; x < 1; x++) // Cho chay 1 step
        {
            digitalWrite(2,LOW);  // Output high
            delay(50); // chờ
            digitalWrite(2,HIGH); // Output low
            delay(50); // chờ
        }
  }
}

void rundown() // chay den het hanh trinh
{
  while(endstop_down==0)
  {
    endstop_down = digitalRead(9);
    digitalWrite(3,HIGH); // cho chay len
    digitalWrite(4,LOW);  // bat dong co
    if(endstop_down==1)
    {
        digitalWrite(4,HIGH); // Set Enable HIGH
         Serial.println("o duoi");
        break;
    }
    for(x = 0; x < 1; x++)        // Cho chay 1 step
        {
            digitalWrite(2,LOW);  // Output high
            delay(50); // chờ
            digitalWrite(2,HIGH); // Output low
            delay(50); // chờ
        }
  }
}

void ct_start()
{
  endstop_down = digitalRead(9);
  endstop_up = digitalRead(10);
  if(endstop_down==0 && endstop_down ==0)
    {
      rundown();
      delay(1000);
      digitalWrite(3,LOW); // cho chay len
      digitalWrite(4,LOW); // bat dong co
           for(x = 0; x < 2000; x++)        // Cho chay 1 step
              {
                digitalWrite(2,LOW);  // Output high
                delay(5); // chờ
                digitalWrite(2,HIGH); // Output low
                delay(5); // chờ
              }
              return;
    }
  else if(endstop_down==1 && endstop_up==0)
    {
           digitalWrite(3,LOW); // cho chay len
           digitalWrite(4,LOW); // bat dong co
           for(x = 0; x < 2000; x++)        // Cho chay 1 step
              {
                digitalWrite(2,LOW);  // Output high
                delay(5); // chờ
                digitalWrite(2,HIGH); // Output low
                delay(5); // chờ
              }
              return;
    }
  else if(endstop_down==0 && endstop_up==1)
    {
       rundown();
       delay(1000);
       
       digitalWrite(3,LOW); // cho chay len
       digitalWrite(4,LOW); // bat dong co
           for(x = 0; x < 2000; x++)        // Cho chay 1 step
              {
                digitalWrite(2,LOW);  // Output high
                delay(5); // chờ
                digitalWrite(2,HIGH); // Output low
                delay(5); // chờ
              }
              return;
    }
}

void ct_daotrung()
{   
    endstop_down = digitalRead(9);
    endstop_up = digitalRead(10);
    off_timer();
    n = 0; // reset dem thoi gian
    if(endstop_down==0 && endstop_down ==0)
    {
      rundown();
    }
    else if(endstop_down==1 && endstop_up==0)
    {
       runup();
    }
    else if(endstop_down==0 && endstop_up==1)
    {
       rundown();
    }
    return;
}

void on_timer()
{
    sei();                                  // cho phép ngắt toàn cục          
}

void off_timer()
{
      cli();                                  // tắt ngắt toàn cục
}

void loop()
{
    //ct_start();
        
    button_state_start = digitalRead(7);
    button_state_stop = digitalRead(6);
    
    button_state_down = digitalRead(11);
    button_state_up = digitalRead(12);

// Chay tung buoc xuong ____________________________________________________

    while(button_state_down == 1)
  {
    button_state_down = digitalRead(11);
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
          delay(50); // chờ
          digitalWrite(2,HIGH); // Output low
          delay(50); // chờ
        }
    }
    
  }
// Chay tung buoc len ____________________________________________________________________

    while(button_state_up ==1)
    {
      button_state_up = digitalRead(12);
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
            delay(50); // chờ
            digitalWrite(2,HIGH); // Output low
            delay(50); // chờ 
           }
       }
    }

// Khoi dong chuong trinh ap __________________________________________________________________
    while(button_state_start == 1)
    {   
        //ct_start();
        button_state_stop = digitalRead(6); // stop
        if(button_state_stop==1 || count == limit)
        {
          off_timer();
          break;
        }
        runup();
        on_timer();
        while(n==phut*60/0.25)
        {
          count = count + 1;
          Serial.println(count);
          ct_daotrung();
          break;
        }
    }
}

ISR (TIMER1_OVF_vect) 
{
    TCNT1 = 3036;
    n = n+1;
    Serial.println(n);  
}
