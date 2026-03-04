// Example code for transmitting a strobecom signal using a Pi Pico

#define l 71225 - 0xffff
#define s 71100 - 0xffff
#define p 71270 - 0xffff
#define LENGTH 17
#define on 200

unsigned int payload[LENGTH] = {p,    s,s,s,l, s,s,s,s,  l,l,s,l, l,s,s,s };
int pos=0;

void setup() {
  // put your setup code here, to run once:
  pinMode(0, OUTPUT);
  digitalWrite(0, LOW);
  Serial.begin(9600);
}

void loop() {
  delayMicroseconds(0xffff-on);
  delayMicroseconds(payload[pos]);
  digitalWrite(0, HIGH);
  delayMicroseconds(on);
  digitalWrite(0, LOW);
  pos++;
  if (pos >= LENGTH){
    pos = 0;
  }
}
