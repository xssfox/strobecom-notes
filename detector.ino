
/*

pretty rough code for detecting strobecom signals, designed for rp2040 but probably works on others
not tested with really emmiter
sun light can overwhelm the photodiode, so try to shade that
LED will be solid on if saturated
LED will blink on rx (can test with an IR remote at close prox)
outputs code onto the cdc serial

(ideally resistor is a pot but I can't find mine)
                                                                        
                                                                        
                                                                        
                                                                        
                 VCC                                   
                  +                                    
                  |                                    
                  o---------\                          
                  |         |                          
                  |         |                          
                  |         |                          
                  |         |                          
     photodiode   V         |                          
                  -         |                          
                  |       |/                           
                  \-------|     2n22222222             
                          |>                           
                            |-----------               
                            |        GPIO 0            
                           .-.                         
                     2.6k  | |                         
                           | |                         
                           '-'                         
                            |                          
                            |                          
                            |                          
                            |                          
                           ===                         
                           GND                         
                                                         
(created by AACircuit.py © 2020 JvO)

*/



const byte interruptPin = 0;
volatile byte state = LOW;

unsigned char pulseidx = 0;
unsigned long pulses[256];

unsigned char lastcheck = 0;

const unsigned long lower_search = 69000;
const unsigned long upper_search = 73000;
const unsigned int thres = 5;

const unsigned int smalllong_thres= 90; // micros

// the setup function runs once when you press reset or power the board
void setup() {
  // initialize digital pin LED_BUILTIN as an output.
  pinMode(0, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);


  attachInterrupt(digitalPinToInterrupt(interruptPin), rx, RISING);
  delay(2000);
  Serial.println("Boot");


}

// the loop function runs over and over again forever
void loop() {
  if (digitalRead(0)){
    digitalWrite(LED_BUILTIN, HIGH);
  } else {
    if (state){
      digitalWrite(LED_BUILTIN, HIGH);
      delay(50);
      digitalWrite(LED_BUILTIN, LOW);
      state = 0;
    }
    

  }
  
  if (pulses[pulseidx] + 200000   < micros()){
    for (int x = 0; x < 256; x++) {
      pulses[pulseidx] = 0; // wipe pulses if nothing for awhile
    }
  }
  if (lastcheck != pulseidx) {
    for (int x = 0; x < 256-34; x++) {  // try all possible starting points, we need to move all the away across because the first pulse determines our testing length
      unsigned char search = x + 1;  // start at the oldest (which will be one past the current starting point)
      unsigned long last = pulses[search];
      unsigned int matching = 0;

      unsigned long data_lengths[256];
      unsigned int data_idx = 0;

      while (search != x) {  // loop through until we get to the first
        unsigned long pulse_gap_len = pulses[search] - last;
        if ((pulse_gap_len > lower_search) && (pulse_gap_len < upper_search)) {
          matching++;
          last = pulses[search];
          data_lengths[data_idx] = pulse_gap_len;
          data_idx++;
        }
        search++;
      }


        unsigned long smallest = 1000000;
        unsigned long largest = 0;
        unsigned long delm_index = 0;


        if (matching > 34) {
          // Serial.print("Got ");
          // Serial.println(matching);
          for (int x = 0; x < data_idx; x++) {  // get the stats
            // Serial.println(data_lengths[x]);
            if (data_lengths[x] < smallest) {
              smallest = data_lengths[x];
            }
            if (data_lengths[x] > largest) {
              largest = data_lengths[x];
              delm_index = x % 17;
            }
          }

          // Serial.print("Smallest: ");
          // Serial.println(smallest);
          // Serial.print("Longest: ");
          // Serial.println(largest);

          unsigned int code=0;

          // Serial.print("data_idx:");
          // Serial.println(data_idx);
          // Serial.print("delm_index:");
          // Serial.println(delm_index);
          unsigned int cur_delm = delm_index;
          bool err=false;
          
          if (data_idx - delm_index > 34) {                // check that we have 2 "frames"
            //Serial.println("Got enough data. Trying to decode");
            unsigned int last_try = 0;
            for (int x = delm_index; x < data_idx - delm_index; x++) {  // check if all data bits are less than the adjacent delms
              if (x % 17 != 0){  // only check data bits)
                if (
                    data_lengths[x] > data_lengths[cur_delm] || 
                    data_lengths[x] > data_lengths[cur_delm + 17] 
                  ) {
                    err=true;
                  //Serial.println("Err: long found in data");
                }

                if (data_lengths[x] < smallest + smalllong_thres){
                  code = code + 1; // toggle last bit
                } 
                if (x  % 17 != 16){// don't perform bitshift on iteration
                  code = code << 1;
                }
              } else {
                cur_delm = x;
                if (last_try == code && err != true && x != 0 && code != 0){
                  char hex_out[12];
                  sprintf( hex_out, "0x%02X", code);
                  Serial.println(hex_out);

                   
                }
                last_try = code;
                code=0;
                if (data_lengths[cur_delm]<largest-smalllong_thres || data_lengths[cur_delm+17]<largest-smalllong_thres){ // skip this block if the delms are not within range
                  err=true;
                } else {
                  err=false;
                }
                
              }
            }
          }


        }
    }
    lastcheck = pulseidx;
  }
}

void rx() {
  state = 1;
  pulses[pulseidx] = micros();
  pulseidx += 1;  // overflow the char #yolo
}
