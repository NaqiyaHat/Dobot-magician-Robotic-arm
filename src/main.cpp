#include <Arduino.h>  
#include <Dobot.h>

// create a Dobot object so we can send commands to the robot arm
Dobot dobot = Dobot();

/*
 These are the saved positions for:
 O = origin / sensing position
 R = red drop location
 G = green drop location
 B = blue drop location

 
//71 34 69 67 93 135 58 64 242 17 75 194 137 214 88 63                GREEN   84
//120 202 71 67 218 169 86 194 26 71 73 194 182 144 112 193           RED     95
//72 212 72 67 220 144 90 66 102 217 76 194 99 135 115 65             BLUE    15

//33 134 144 63 74 109 116 195 228 118 79 194 125 120 179 194         ORIGINAL 112


 These byte arrays are sent directly to the Dobot using commandFrame()
*/

byte basePositionO[] =  {0xAA, 0xAA, 19, 84, 3, 0, 33, 134, 144, 63, 74, 109, 116, 195, 228, 118, 79, 194, 125, 120, 179, 194, 112};
byte basePositionR[] =  {0xAA, 0xAA, 19, 84, 3, 0, 120, 202, 71, 67, 218, 169, 86, 194, 26, 71, 73, 194, 182, 144, 112, 193, 95};
byte basePositionB[] =  {0xAA, 0xAA, 19, 84, 3, 0, 72, 212, 72, 67, 220, 144, 90, 66, 102, 217, 76, 194, 99, 135, 115, 65, 15};
byte basePositionG[] =  {0xAA, 0xAA, 19, 84, 3, 0, 71, 34, 69, 67, 93, 135, 58, 64, 242, 17, 75, 194, 137, 214, 88, 63, 84};

// suction ON and OFF commands for the Dobot suction cup
byte suctionOn[]  = {0xAA,0xAA,4,62,1,1,1, 191};
byte suctionOff[] = {0xAA,0xAA,4,62,1,1,0, 192};

void setup() {
  // start communication with the Dobot
  dobot.begin();
}

void loop() {

  // read the colour sensor value from Arduino pin A0
  int sensorValue = analogRead(A0);
  Serial.println(sensorValue);   // print it to serial monitor
  delay(500);                    // short delay so the values don't spam too fast


  //------------------ BLUE BLOCK DETECTED ------------------
  if(sensorValue >= 755 && sensorValue <= 765){

    // move arm to origin (O) to pick up block
    dobot.commandFrame(basePositionO); 
    delay(1500);

    // turn suction ON to grab the block
    if (basePositionO) {
      dobot.commandFrame(suctionOn);
      delay(3000);
    }

    // move robot to BLUE drop-off position
    dobot.commandFrame(basePositionB);

    // release block at BLUE drop location
    if (basePositionB){
      dobot.commandFrame(suctionOn); // ensure holding until arrival
      delay(4000);
      dobot.commandFrame(suctionOff); // drop block
    }
  }



  //------------------ GREEN BLOCK DETECTED ------------------
  if(sensorValue >= 790 && sensorValue <= 805){

    // move to origin (O)
    dobot.commandFrame(basePositionO); 
    delay(1500);

    // turn suction on to pick up block
    if (basePositionO){
      dobot.commandFrame(suctionOn);
      delay(3000);
    }

    // move to GREEN drop position
    dobot.commandFrame(basePositionG);

    // drop block
    if (basePositionG){
      dobot.commandFrame(suctionOn);
      delay(4000);
      dobot.commandFrame(suctionOff);
    }
  }



  //------------------ RED BLOCK DETECTED ------------------
  if(sensorValue >= 720 && sensorValue <= 730){

    // move to origin (O)
    dobot.commandFrame(basePositionO); 
    delay(1500);

    // suction ON to pick block
    if (basePositionO){
      dobot.commandFrame(suctionOn);
      delay(3000);
    }

    // move to RED position
    dobot.commandFrame(basePositionR);

    // release block
    if (basePositionR){
      dobot.commandFrame(suctionOn);
      delay(4000);
      dobot.commandFrame(suctionOff);
    }
  }

  // loop ends normally (while(0) does nothing)
  while (0);
}



//dobot.printPose();
 
//dobot.commandFrame(basePositionO);
/*
int SensorValue = analogRead(A0);
Serial.print("Sensor Value");
Serial.println(SensorValue);
delay(1000);


      //Blue : 755  - 765
      //Green: 790 -  800
      //Red : 720 - 730
}

*/
