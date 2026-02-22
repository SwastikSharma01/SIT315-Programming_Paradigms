#include <EnableInterrupt.h>
#include <TimerOne.h>

// -------------------- Pins --------------------
const int button1 = 8;
const int button2 = 9;
const int button3 = 10;

const int button1_led = 5;
const int button2_led = 6;
const int button3_led = 3;
const int timer_led   = 4;

// -------------------- Flags --------------------
volatile bool button1_flag = false;
volatile bool button2_flag = false;
volatile bool button3_flag = false;
volatile bool timer_flag   = false;

// -------------------- LED States --------------------
bool button1_state = false;
bool button2_state = false;
bool button3_state = false;
bool timer_state   = false;

// -------------------- ISR --------------------
void button1_ISR()
{
  button1_flag = true;
}

void button2_ISR()
{
  button2_flag = true;
}

void button3_ISR()
{
  button3_flag = true;
}
void timer_ISR()
{
  timer_flag = true;
}

// -------------------- Configuration --------------------
void configurePins()
{
  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);
  pinMode(button3, INPUT_PULLUP);

  pinMode(button1_led, OUTPUT);
  pinMode(button2_led, OUTPUT);
  pinMode(button3_led, OUTPUT);
  pinMode(timer_led, OUTPUT);
}

void configureInterrupts()
{
  enableInterrupt(button1, button1_ISR, RISING);
  enableInterrupt(button2, button2_ISR, RISING);
  enableInterrupt(button3, button3_ISR, RISING);
}

void configureTimer()
{
  Timer1.initialize(1000000);   // 1 second
  Timer1.attachInterrupt(timer_ISR);
}

// -------------------- Setup --------------------
void setup()
{
  Serial.begin(9600);

  configurePins();
  configureInterrupts();
  configureTimer();
}

// -------------------- Event Processing --------------------
void processEvents()
{
  // Button 1 toggle
  if(button1_flag)
  {
    button1_flag = false;

    button1_state = !button1_state;
    digitalWrite(button1_led, button1_state);

    Serial.println("Button 1 toggled");
  }

  // Button 2 toggle
  if(button2_flag)
  {
    button2_flag = false;

    button2_state = !button2_state;
    digitalWrite(button2_led, button2_state);

    Serial.println("Button 2 toggled");
  }

  // Button 3 toggle
  if(button3_flag)
  {
    button3_flag = false;

    button3_state = !button3_state;
    digitalWrite(button3_led, button3_state);

    Serial.println("Button 3 toggled");
  }

  // Timer toggle
  if(timer_flag)
  {
    timer_flag = false;

    timer_state = !timer_state;
    digitalWrite(timer_led, timer_state);

    Serial.println("Timer tick");
  }
}

// -------------------- Main Loop --------------------
void loop()
{
  processEvents();
}

