#include <avr/interrupt.h>

int button_state_down = 0; // trang thai nut nhan duoi
int button_state_up = 0; // trang thai nut nhan tren
int endstop_down = 0;  // endstop duoi
int endstop_up = 0;  // endstop tren
int x;  

float n = 0;
float phut = 0.125; //thoi gian dao

/*
void start()
{
    Serial.println("vao chuong trinh start .............");
    endstop_down = digitalRead(9);
    endstop_up = digitalRead(10);
    if(endstop_down==1 && endstop_up==0)
        {
              digitalWrite(4,HIGH); // cho chay len
    digitalWrite(6,LOW); // bat dong co
           for(x = 0; x < 400; x++) // Cho chay 1 step
            {
            endstop_down = digitalRead(9);
            endstop_up = digitalRead(10);
            if(endstop_down==1)
                {
                  digitalWrite(6,HIGH); // Set Enable HIGH
                  break;
                }
            digitalWrite(5,LOW); // Output high
            delay(2); // chờ
            digitalWrite(5,HIGH); // Output low
            delay(2); // chờ
            }
        }
     else if(endstop_down==0 && endstop_up==1)
        {
              digitalWrite(4,LOW); // cho chay len
              digitalWrite(6,LOW); // bat dong co
           for(x = 0; x < 400; x++) // Cho chay 1 step
            {
               endstop_down = digitalRead(9);
               endstop_up = digitalRead(10);
               if(endstop_up==1)
                {
                  digitalWrite(6,HIGH); // Set Enable HIGH
                  break;
                }
              digitalWrite(5,LOW); // Output high
              delay(2); // chờ
              digitalWrite(5,HIGH); // Output low
              delay(2); // chờ
            }
        }
         digitalWrite(6,HIGH); // tat dong co
}
*/
void setup()
{
  pinMode(6,OUTPUT); // Enable pin
  pinMode(5,OUTPUT); // Step pin
  pinMode(4,OUTPUT); // Dir pin // High chay len, Low chay xuong
  
  //digitalWrite(6,LOW); // Set Enable low

  pinMode(9,INPUT); // endstop duoi
  pinMode(10,INPUT); // endstop tren
  pinMode(11,INPUT); // Button chay xuong
  pinMode(12,INPUT); // Button chay len


//Serial.println("chuan bi vao chuong trinh start .............");
    //start();
  
  //--------------------------------------------------------------
    Serial.begin(9600);
    
    cli();                                  // tắt ngắt toàn cục
    
    /* Reset Timer/Counter1 */
    TCCR1A = 0;
    TCCR1B = 0;
    TIMSK1 = 0;
    
    /* Setup Timer/Counter1 */
    TCCR1B |= (1 << CS11) | (1 << CS10);    // prescale = 64
    TCNT1 = 3036;
    TIMSK1 = (1 << TOIE1);                  // Overflow interrupt enable 
    sei();                                  // cho phép ngắt toàn cục
//----------------------------------------------------------------------
}

void runup()
{
  while(endstop_up==0)
  {
    endstop_up = digitalRead(10);
    digitalWrite(4,LOW); // cho chay len
    digitalWrite(6,LOW); // bat dong co
    if(endstop_up==1)
    {
        digitalWrite(6,HIGH); // Set Enable HIGH
        Serial.println("o tren");
        break;
    }
    for(x = 0; x < 1; x++) // Cho chay 1 step
        {
            digitalWrite(5,LOW); // Output high
            delay(1); // chờ
            digitalWrite(5,HIGH); // Output low
            delay(1); // chờ
        }
  }
}

void rundown()
{
  while(endstop_down==0)
  {
    endstop_down = digitalRead(9);
    digitalWrite(4,HIGH); // cho chay len
    digitalWrite(6,LOW); // bat dong co
    if(endstop_down==1)
    {
        digitalWrite(6,HIGH); // Set Enable HIGH
         Serial.println("o duoi");
        break;
    }
    for(x = 0; x < 1; x++) // Cho chay 1 step
        {
            digitalWrite(5,LOW); // Output high
            delay(1); // chờ
            digitalWrite(5,HIGH); // Output low
            delay(1); // chờ
        }
  }
}
 
void loop()
{
    endstop_down = digitalRead(9);
    endstop_up = digitalRead(10);    
    Serial.println(n);

    while(n==phut*60/0.25) // du thoi gian la 1 phut, dong thoi chay xong moi dem tiep
    {
      cli();                                  // tắt ngắt toàn cục
      n = 0; // reset dem thoi gian
      Serial.println("du thoi gian nha");            
      //digitalWrite(6,HIGH); // tat dong co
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
    
    /* Reset Timer/Counter1 */
    TCCR1A = 0;
    TCCR1B = 0;
    TIMSK1 = 0;
    
    /* Setup Timer/Counter1 */
    TCCR1B |= (1 << CS11) | (1 << CS10);    // prescale = 64
    TCNT1 = 3036;
    TIMSK1 = (1 << TOIE1);                  // Overflow interrupt enable 
    sei();          
   
    }
}
ISR (TIMER1_OVF_vect) 
{
    TCNT1 = 3036;
    n = n+1;

}
