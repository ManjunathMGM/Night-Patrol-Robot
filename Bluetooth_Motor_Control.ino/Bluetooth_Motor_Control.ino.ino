#include <Motor_Shield.h>
#include <avr/wdt.h>  // Include AVR watchdog library

void softwareReset() {
  wdt_enable(WDTO_15MS);  // Enable watchdog with a 15ms timeout
  while (1);              // Wait for reset
}

DCMotor Amotor(1);      // Creating instances for Motor 1
DCMotor Bmotor(2);      // Creating instances for Motor 2

char command; 


void setup() {
  // put your setup code here, to run once:

  Serial.begin(9600); 
}

void loop() 
{

  if (Serial.available()> 0) 
  {
    command = Serial.read();  // Read Bluetooth command
    
    if (command == 'F') {  // Move Forward
      Forward(250);
    }
    else if (command == 'B') {  // Move Backward
      Backward(250);
    }
    else if (command == 'L') {  // Turn Left
      Left();
    }
    else if (command == 'R') {  // Turn Right
      Right();
    }
    else if (command == 'S') {  // Stop
      Stop();
    }
    else if (command == 'Y') {  //Automate
   
      while(command != 'R'){
        command= Serial.read();
        if (command=='R'){
          softwareReset(); }
        Forward(250);
        delay(3000);
        Stop();
        delay(1000);
        Right();
        delay(1000);
      }}}}

void Forward(unsigned char Speed){ //Forward Function
            Amotor.run(FORWARD);
            Bmotor.run(FORWARD);
            Amotor.setSpeed(Speed);                            
            Bmotor.setSpeed(Speed);
           
}
void Backward(unsigned char Speed) { //Backward Function
            Amotor.run(BACKWARD);
            Bmotor.run(BACKWARD);
            Amotor.setSpeed(Speed);                        
            Bmotor.setSpeed(Speed);
           
}
void Left(void){ //Turn Left Function   
           Amotor.run(FORWARD);
           Bmotor.run(BACKWARD);
           Amotor.setSpeed(200);                          
           Bmotor.setSpeed(200);
          
}
void Right(void) {  //Turn Right Function  
           Amotor.run(BACKWARD);
           Bmotor.run(FORWARD); 
           Amotor.setSpeed(200);                          
           Bmotor.setSpeed(200);
           
}
 void Stop(void) {  //All motors stop to stop the robot
            Amotor.setSpeed(0);
            Bmotor.setSpeed(0);
            delay(10);
}


