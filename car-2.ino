//ควบคุมมอเตอร์
int enL = 10;
int inL1 = 9;
int inL2 = 8;
int enR = 5;
int inR1 = 4;
int inR2 = 3;
int bLspd = 58;
int bRspd = 78;
//สำหรับวัดแสง
int lightsensor = A5;
int count = 0;
int lightcount = 0;
int lst = 0;
int check = 0;
//IR Sensor
int sensor1 = A4;
int sensor2 = A3;
int sensor3 = A2;
int sensor4 = A1;
int sensor5 = A0;
int detect = 700;
//State ต่างๆ
int st;
bool ptlight = 0;
bool Wcheck = 0;
bool Wtrig = 0;
bool wlst = 0;
//Ultra-Sonic
const int trigPin = 11;
const int echoPin = 12;
bool split = 0;
bool block = 0;
unsigned long ltime = 0;
unsigned long Wtime = 0;

void setup()
{
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(enR, OUTPUT);
  pinMode(inR1, OUTPUT);
  pinMode(inR2, OUTPUT);
  pinMode(enL, OUTPUT);
  pinMode(inL1, OUTPUT);
  pinMode(inL2, OUTPUT);
  Serial.begin(9600);
}
void loop()
{
  //ตอนที่ไม่มีสิ่งกีดขวางกั้น
  while(block == 0){
    //อ่านค่า IR
    int s1 = analogRead(sensor1);
    int s2 = analogRead(sensor2);
    int s3 = analogRead(sensor3);
    int s4 = analogRead(sensor4);
    int s5 = analogRead(sensor5);
  
    Serial.print(s1); Serial.print(" ");
    Serial.print(s2); Serial.print(" ");
    Serial.print(s3); Serial.print(" ");
    Serial.print(s4); Serial.print(" ");
    Serial.print(s5); Serial.print(" ");
    //Ultra Sonic
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    long duration = pulseIn(echoPin, HIGH);
    long distance = duration * 0.0343 / 2;
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.print(" cm");
    Serial.print(" ");
    Serial.print(ptlight);
    Serial.print(" ");
    //เจอเส้นดำล้วนเข้าStateรอไฟ
    if(s1<detect && s2<detect && s3<detect && s4<detect && s5<detect){
      stopCar();
      Serial.print("stop");
      Serial.print(" ");
      split = 1;
    }
    //เจอสิ่งกีดขวางเข้าStateหยุดรอ
    if(distance < 10){
      stopCar();
      block = 1;
    }
    //Stateปกติ
    if(split == 0){
      //เช็คว่ามีIRตัวไหนเจอดำเพื่อหยุดการถอยหลัง
      if(s1<detect){
        Wcheck = 0;
      }
      if(s2<detect){
        Wcheck = 0;
      }
      if(s3<detect){
        Wcheck = 0;
      }
      if(s4<detect){
        Wcheck = 0;
      }
      if(s5<detect){
        Wcheck = 0;
      }
      //ควบคุมทิศทาง
      if(s1>detect && s2<detect && s3<detect && s4>detect && s5>detect){
        Forward();
        st = 0;
      }
      else if(s1>detect && s2>detect && s3<detect && s4<detect && s5>detect){
        Forward();
        st = 0;
      }
      else if(s1>detect && s2<detect && s3<detect && s4<detect && s5>detect){
        Forward();
        st = 0;
      }
      else if(s1>detect && s2>detect && s3>detect && s4>detect && s5>detect){
        //เจอขาวล้วนเริ่มนับเวลา
        if(Wcheck == 0){
          Wtime = millis();
          Forward();
          Wcheck = 1;
        }
        st = 10;
      }
      else if(s1>detect && s2<detect && s3<detect && s4>detect && s5>detect){
        sligthLeft();
        st = 1;
      }
      else if(s1>detect && s2>detect && s3<detect && s4<detect && s5>detect){
        sligthRight();
        st = 4;
      }
      else if(s1<detect && s2<detect && s3>detect && s4>detect && s5>detect){
        quiteLeft();
        delay(150);
        st = 2;
      }
      else if(s1>detect && s2>detect && s3>detect && s4<detect && s5<detect){
        quiteRight();
        st = 5;
      }
      else if(s1<detect && s2>detect && s3>detect && s4>detect && s5>detect){
        turnLeft();
        st = 3;
      }
      else if(s1<detect && s2<detect && s3<detect && s4>detect && s5>detect){
        turnLeft();
        st = 3;
      }
      else if(s1>detect && s2>detect && s3>detect && s4>detect && s5<detect){
        turnRight();
        st = 6;
      }
      else if(s1>detect && s2>detect && s3<detect && s4<detect && s5<detect){
        turnRight();
        st = 6;
      }
      //สำหรับโค้งหักศอก ปิดใช้งานเมื่อเจอไฟรอบแรก กลับมาเปิดตอนผ่านไฟรอบสอง
      else if(s1<detect && s2<detect && s3<detect && s4<detect && s5>detect && ptlight == 0){
        hturnLeft();
        delay(350);
        st = 8;
      }
      else if(s1<detect && s2>detect && s3>detect && s4<detect && s5<detect && ptlight == 0){
        hturnLeft();
        delay(350);
        st = 8;
      }
      else if(s1>detect && s2<detect && s3<detect && s4<detect && s5<detect && ptlight == 0){
        hturnRight();
        delay(350);
        st = 9;
      }
      else if(s1<detect && s2<detect && s3>detect && s4>detect && s5<detect && ptlight == 0){
        hturnRight();
        delay(350);
        st = 9;
      }
      else if(s1>detect && s2>detect && s3<detect && s4>detect && s5<detect && ptlight == 0){ 
        hturnRight();
        delay(350);
        st = 11;
      }
      else if(s1<detect && s2>detect && s3<detect && s4>detect && s5>detect && ptlight == 0){ 
        hturnLeft();
        delay(350);
        st = 12;
      }
      //นับเวลาหากอยู่บนขาวล้วนเกินเวลาให้ถอยหลัง
      if(millis()-Wtime>1250 && st == 10){
        Back();
      }
      Serial.println(st);
    }
    //Stateรอไฟ
    else if(split == 1){
      //เริ่มนับเวลา
      if(wlst == 0){
        ltime = millis();
        wlst = 1;
      }
      //ตรวจจับไฟ
      int lightValue = analogRead(lightsensor);
      if(lightValue>50 && lightValue < 550 && lst == 0){
        ltime = millis();
        check = 1;
        count++;
        lst = 1;
      }
      if(lightValue>550){
        lst = 0;
      }
      //พอครบเวลาอัพเดตค่าว่ากระพริบกี่ครั้ง
      if(millis()-ltime>=3000 && check == 1){
        check = 0;
        lightcount = count;
        count = 0;
      }else if(millis()-ltime>=6000 && check == 0){
        //หากไม่พบไฟกระพริบเกิน6วิหักซ้ายเล็กน้อยสำหรับเจอกรณีโค้งหักศอกแล้วเจอดำล้วน
        sturnLeft();
        delay(250);
        wlst = 0;
        split = 0;
      }
      Serial.print(count);
      Serial.print(" ");
      Serial.print(lightcount);
      Serial.print(" ");
      Serial.print(lst);
      Serial.print(" ");
      Serial.println(lightValue);
      //เงื่อนไชสำหรับไฟกระพริบ 1 ครั้งเลี้ยวซ้าย 2 ครั้งเลี้ยวขวา
      if(lightcount == 1){
        //สำหรับปิดหรือเปิดการใช้คำสั่งการหักศอก
        if(ptlight == 0){
          ptlight = 1;
        }
        else if(ptlight == 1){
          ptlight = 0;
        }
        Serial.print("L");
        digitalWrite(inL1, HIGH);
        digitalWrite(inL2, LOW);
        digitalWrite(inR1, HIGH);
        digitalWrite(inR2, LOW);
        analogWrite(enL,0);
        analogWrite(enR,140);
        delay(350);
        lightcount = 0;
        split = 0;
        wlst = 0;
      }
      else if(lightcount > 1){
        //สำหรับปิดหรือเปิดการใช้คำสั่งการหักศอก
        if(ptlight == 0){
          ptlight = 1;
        }
        else if(ptlight == 1){
          ptlight = 0;
        }
        Serial.print("R");
        digitalWrite(inL1, HIGH);
        digitalWrite(inL2, LOW);
        digitalWrite(inR1, HIGH);
        digitalWrite(inR2, LOW);
        analogWrite(enL,80); 
        analogWrite(enR,0);
        delay(400);
        lightcount = 0;
        split = 0;
        wlst = 0;
      }
    }
  }
  //ตอนเจอสิ่งกีดขวาง
  while(block == 1){
    //Ultra Sonicเช็คระยะห่าง
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    long duration = pulseIn(echoPin, HIGH);
    long distance = duration * 0.0343 / 2;
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.print(" cm");
    Serial.println(" ");
    //ออกจากStateนี้
    if(distance>15){
      block = 0;
      Forward();
    }
  }
}
//ฟังก์ชันการควบคุมรถ
void Forward() {
  digitalWrite(inL1, HIGH);
  digitalWrite(inL2, LOW);
  digitalWrite(inR1, HIGH);
  digitalWrite(inR2, LOW);
  analogWrite(enL, bLspd);
  analogWrite(enR, bRspd);
}

void lForward() {
  digitalWrite(inL1, HIGH);
  digitalWrite(inL2, LOW);
  digitalWrite(inR1, HIGH);
  digitalWrite(inR2, LOW);
  analogWrite(enL, 53);
  analogWrite(enR, 63);
}

void sligthRight() {
  digitalWrite(inL1, HIGH);
  digitalWrite(inL2, LOW);
  digitalWrite(inR1, HIGH);
  digitalWrite(inR2, LOW);
  analogWrite(enL, bLspd);
  analogWrite(enR, 66);
}

void sligthLeft() {
  digitalWrite(inL1, HIGH);
  digitalWrite(inL2, LOW);
  digitalWrite(inR1, HIGH);
  digitalWrite(inR2, LOW);
  analogWrite(enL, 44);
  analogWrite(enR, bRspd);
}

void quiteRight() {
  digitalWrite(inL1, HIGH);
  digitalWrite(inL2, LOW);
  digitalWrite(inR1, HIGH);
  digitalWrite(inR2, LOW);
  analogWrite(enL, 60);
  analogWrite(enR, 0);
}

void quiteLeft() {
  digitalWrite(inL1, HIGH);
  digitalWrite(inL2, LOW);
  digitalWrite(inR1, HIGH);
  digitalWrite(inR2, LOW);
  analogWrite(enL,0);
  analogWrite(enR,81);
}

void turnRight() {
  digitalWrite(inL1, HIGH);
  digitalWrite(inL2, LOW);
  digitalWrite(inR1, HIGH);
  digitalWrite(inR2, LOW);
  analogWrite(enL, bLspd);
  analogWrite(enR, 0);
}

void turnLeft() {
  digitalWrite(inL1, HIGH);
  digitalWrite(inL2, LOW);
  digitalWrite(inR1, HIGH);
  digitalWrite(inR2, LOW);
  analogWrite(enL,0);
  analogWrite(enR, bRspd);
}

void hturnRight() {
  digitalWrite(inL1, HIGH);
  digitalWrite(inL2, LOW);
  digitalWrite(inR1, HIGH);
  digitalWrite(inR2, LOW);
  analogWrite(enL, 110);
  analogWrite(enR, 0);
}

void hturnLeft() {
  digitalWrite(inL1, HIGH);
  digitalWrite(inL2, LOW);
  digitalWrite(inR1, HIGH);
  digitalWrite(inR2, LOW);
  analogWrite(enL,0);
  analogWrite(enR, 120);
}

void stopCar() {
  digitalWrite(inL1, LOW);
  digitalWrite(inL2, LOW);
  digitalWrite(inR1, LOW);
  digitalWrite(inR2, LOW);
  analogWrite(enL, 0);
  analogWrite(enR, 0);
}

void Back(){
  digitalWrite(inL1, LOW);
  digitalWrite(inL2, HIGH);
  digitalWrite(inR1, LOW);
  digitalWrite(inR2, HIGH);
  analogWrite(enL,67);
  analogWrite(enR,82);
}

void sturnLeft() {
  digitalWrite(inL1, HIGH);
  digitalWrite(inL2, LOW);
  digitalWrite(inR1, HIGH);
  digitalWrite(inR2, LOW);
  analogWrite(enL,45);
  analogWrite(enR,118);
}