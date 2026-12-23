#define enA    9
#define in1    8
#define in2    7
#define in3    6
#define in4    5
#define enB    4


int Speed = 255;
char incomingByte;


void forward()
{
    analogWrite(enA, Speed);
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    analogWrite(enB, Speed);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
}


void backward()
{
    analogWrite(enA, Speed);
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    analogWrite(enB, Speed);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
}


void forward_left()
{
    analogWrite(enA, Speed);
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    analogWrite(enB, Speed);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
}


void forward_right()
{
    analogWrite(enA, Speed);
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    analogWrite(enB, Speed);
    digitalWrite(in3, LOW);
    digitalWrite(in4, LOW);
}


void backward_left()
{
    analogWrite(enA, Speed);
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    analogWrite(enB, Speed);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
}


void backward_right()
{
    analogWrite(enA, Speed);
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    analogWrite(enB, Speed);
    digitalWrite(in3, LOW);
    digitalWrite(in4, LOW);
}


void turn_left()
{
    analogWrite(enA, Speed);
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    analogWrite(enB, Speed);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
}


void turn_right()
{
    analogWrite(enA, Speed);
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    analogWrite(enB, Speed);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
}


void Stop()
{
    analogWrite(enA, 0);
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    analogWrite(enB, 0);
    digitalWrite(in3, LOW);
    digitalWrite(in4, LOW);
}

void setup()
{
    Serial.begin(9600);
    pinMode(enA, OUTPUT);
    pinMode(in1, OUTPUT);
    pinMode(in2, OUTPUT);
    pinMode(in3, OUTPUT);
    pinMode(in4, OUTPUT);
    pinMode(enB, OUTPUT);

}

void loop()
{
   if (Serial.available() > 0)
   { 
      incomingByte = Serial.read();

      switch (incomingByte)
      {
           case 'F':
           {
                forward();
                incomingByte = '*';
                break;
           }
           case 'B':
           {
                backward();
                incomingByte = '*';
                break;
           }
           case 'L':
           {
                turn_left();
                incomingByte = '*';
                break;
           }
           case 'R':
           {
                turn_right();
                incomingByte = '*';
                break;
           }
           case 'G':
           {
                forward_left();
                incomingByte = '*';
                break;
           }
           case 'I':
           {
                forward_right();
                incomingByte = '*';
                break;
           }
           case 'H':
           {
                backward_left();
                incomingByte = '*';
                break;
           }
           case 'J':
           {
                backward_right();
                incomingByte = '*';
                break;
           }
           case 'S':
           {
                Stop();
                incomingByte = '*';
                break;
           }
           case '0':
           {
                Speed = 0;
                incomingByte = '*';
                break;
           }
           case '1':
           {
                Speed = (255 * 0.1);
                incomingByte = '*';
                break;
           }
           case '2':
           {
                Speed = (255 * 0.2);
                incomingByte = '*';
                break;
           }
           case '3':
           {
                Speed = (255 * 0.3);
                incomingByte = '*';
                break;
           }
           case '4':
           {
                Speed = (255 * 0.4);
                incomingByte = '*';
                break;
           }
           case '5':
           {
                Speed = (255 * 0.5);
                incomingByte = '*';
                break;
           }
           case '6':
           {
                Speed = (255 * 0.6);
                incomingByte = '*';
                break;
           }
           case '7':
           {
                Speed = (255 * 0.7);
                incomingByte = '*';
                break;
           }
           case '8':
           {
                Speed = (255 * 0.8);
                incomingByte = '*';
                break;
           }
           case '9':
           {
                Speed = (255 * 0.9);
                incomingByte = '*';
                break;
           }
           case 'q':
           {
                Speed = 255;
                incomingByte = '*';
                break;
           }
      }
   }
}
