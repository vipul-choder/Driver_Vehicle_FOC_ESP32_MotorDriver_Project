// Tested with: ESP32 core 2.0.17, SimpleFOC 2.3.0, board: SparkFun ESP32 Thing Plus C

#include <Wire.h>
#include <SimpleFOC.h>
#include <SparkFun_TMAG5273_Arduino_Library.h>

// GPIO
#define auxBtn2   13   // start/stop
#define auxBtn1   14   // change direction

// driver pins
#define uh16      16
#define ul17      17
#define vh18      18
#define wh19      19
#define vl23      23
#define wl33      33
#define curSense  32
#define IA_PIN    35
#define IB_PIN    36
#define IC_PIN    39

float offA = 0, offB = 0, offC = 0;   // zero-current readings (mV)

BLDCMotor motor = BLDCMotor(7);
BLDCDriver6PWM driver = BLDCDriver6PWM(uh16, ul17, vh18, vl23, wh19, wl33, curSense);
TMAG5273 hallSensor;

float target_velocity = 0.0;
bool motorOn = false;
bool pythonControl = false;
unsigned long lastMsgTime = 0;

Commander command = Commander(Serial);
void doTarget(char* cmd) {

  // Keeping the track of time when the new Msg on Serial is received
  lastMsgTime = millis();
  pythonControl = true;

  command.scalar(&target_velocity, cmd);
  if (target_velocity != 0 && !motorOn) {
    motorOn = true;
    motor.enable();
  }
}
void doLimit(char* cmd)  {command.scalar(&motor.voltage_limit, cmd); }

// flags set by interrupts
volatile bool btn1Pressed = false;
volatile bool btn2Pressed = false;
unsigned long lastPressTime = 0;


void IRAM_ATTR isr1() { btn1Pressed = true; }   // only set flag
void IRAM_ATTR isr2() { btn2Pressed = true; }   // only set flag

void setup() {
  Serial.begin(115200);          // start Serial FIRST
  delay(1000);
  SimpleFOCDebug::enable(&Serial); // let SimpleFOC print its messages

  Wire.begin();
  Wire.setClock(400000);
  if (hallSensor.begin(TMAG5273_I2C_ADDRESS_INITIAL, Wire) != 1) {
      Serial.println("TMAG5273 not found");
  }

  driver.voltage_power_supply = 3.3;
  driver.pwm_frequency = 20000;
  driver.voltage_limit = 4;
  if (!driver.init()) {
    Serial.println("Driver init FAILED");
    return;
  }

  motor.linkDriver(&driver);

  motor.voltage_limit = 4;
  motor.controller = MotionControlType::velocity_openloop;
  motor.init();
  motor.disable();

  pinMode(auxBtn1, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(auxBtn1), isr1, FALLING);
  pinMode(auxBtn2, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(auxBtn2), isr2, FALLING);

  command.add('T', doTarget, "target velocity");
  command.add('L', doLimit,  "voltage limit");

  Serial.println("Ready. Press button 13 to start.");

  // Measure zero-current offset (motor disabled = no current)
  for (int i = 0; i < 500; i++) {
    offA += analogReadMilliVolts(IA_PIN);
    offB += analogReadMilliVolts(IB_PIN);
    offC += analogReadMilliVolts(IC_PIN);
    delay(1);
  }
  offA /= 500; offB /= 500; offC /= 500;
}

void loop() {
  // --- Start/stop button ---
  if (btn2Pressed) {
    btn2Pressed = false;
    if (millis() - lastPressTime > 200) {   // debounce
      lastPressTime = millis();
      motorOn = !motorOn;
      if (motorOn) {
        motor.enable();
        target_velocity = 2;
        Serial.println("Starting motor..");
      } else {
        target_velocity = 0;
        motor.disable();
        Serial.println("Stopping motor..");
      }
    }
  }

  if (pythonControl && motorOn && millis() - lastMsgTime > 500){
    motorOn = false;
    pythonControl = false;
    target_velocity = 0;
    motor.disable();
    Serial.println("No Msg received from Python");
  }

  // --- Direction button ---
  if (btn1Pressed) {
    btn1Pressed = false;
    if (millis() - lastPressTime > 200) {
      lastPressTime = millis();
      target_velocity = -target_velocity;
      Serial.println("Changing direction..");
    }
  }

  motor.move(target_velocity);
  command.run();
  /*
  // Getting the phase currents

  static unsigned long lastPlot = 0;
  if (millis() - lastPlot >= 50) {          // print every 5 ms
    lastPlot = millis();

    // 1. Phase "currents" (in mV for now, proportional to current)
    float ia = analogReadMilliVolts(IA_PIN) - offA;
    float ib = analogReadMilliVolts(IB_PIN) - offB;
    float ic = analogReadMilliVolts(IC_PIN) - offC;

    // 2. Clarke transform
    float i_alpha = (2.0f/3.0f)*(ia - 0.5f*ib - 0.5f*ic);
    float i_beta  = (ib - ic) / 1.732f;   // sqrt(3)

    Serial.print("Ia:");     Serial.print(ia);
    Serial.print(",Ib:");    Serial.print(ib);
    Serial.print(",Ic:");    Serial.print(ic);
    Serial.print(",Sum:");   Serial.print(ia + ib + ic);
    Serial.print(",Ialpha:");Serial.print(i_alpha);
    Serial.print(",Ibeta:"); Serial.println(i_beta);
  }
  */

  /*
  // Getting the mechanical rotor position
  float bx = hallSensor.getXData();
  float by = hallSensor.getYData();
  float angleDeg = atan2(by, bx) * 180.0f / PI;   // -180 .. +180

  Serial.print("Angle:"); Serial.println(angleDeg);
  Serial.print("Angle (estimated):"); Serial.println(motor.shaft_angle * 180.0f / PI);
  */
} 
