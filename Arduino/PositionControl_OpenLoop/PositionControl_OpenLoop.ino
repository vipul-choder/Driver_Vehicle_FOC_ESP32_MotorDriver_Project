// Position tracking test: open-loop sine profile, logged as CSV over Serial
// Tested with: ESP32 core 2.0.17, SimpleFOC 2.3.0, board: SparkFun ESP32 Thing Plus C
//
// How to use:
//   1. Upload, open Serial Monitor at 115200 baud.
//   2. Press button 13. The motor is enabled, settles for 1 s, then the
//      sine starts. Every 20 ms one CSV line is printed.
//   3. After 3 periods the motor returns to 0 and is disabled. "# done" is printed.
//   4. Copy the lines from the header "t_ms,..." down to the last data line into a .csv file.

#include <Wire.h>
#include <SimpleFOC.h>
#include <SparkFun_TMAG5273_Arduino_Library.h>

// ---------------- Pins ----------------
#define BTN_START 13
#define uh16      16
#define ul17      17
#define vh18      18
#define wh19      19
#define vl23      23
#define wl33      33
#define curSense  32      // driver enable (STBY) on this board

// ---------------- Test profile ----------------
const float AMPLITUDE_DEG   = 360.0f;   // peak of the sine
const float PERIOD_S        = 4.0f;     // one full sine takes 4 s
const int   NUM_PERIODS     = 3;        // test length = 3 x 4 s = 12 s
const unsigned long LOG_MS  = 20;       // one CSV line every 20 ms (50 Hz)
const unsigned long SETTLE_MS = 1000;   // wait after enable before taking the zero
const float SENSOR_DIR      = -1.0f;     // set to -1.0f if the measured angle runs the opposite way

// ---------------- Objects ----------------
BLDCMotor motor = BLDCMotor(7);
BLDCDriver6PWM driver = BLDCDriver6PWM(uh16, ul17, vh18, vl23, wh19, wl33, curSense);
TMAG5273 hallSensor;

// ---------------- Test state machine ----------------
enum TestState { IDLE, SETTLING, RUNNING, RETURNING };
TestState state = IDLE;

float target = 0.0f;                  // commanded angle [rad], relative to the start position
unsigned long stateStart = 0;         // millis() when the current state began
unsigned long lastLog = 0;

// Sensor unwrapping: keeps counting past +-180 deg instead of jumping
float prevRaw = 0.0f;                 // last raw sensor angle [rad], -pi..+pi
float unwrapped = 0.0f;               // continuous angle since the zero [rad]

// Button (flag only in the interrupt)
volatile bool startPressed = false;
unsigned long lastPress = 0;
void IRAM_ATTR onStart() { startPressed = true; }

// ---------------- Sensor helpers ----------------
float readSensorRad() {
  float bx = hallSensor.getXData();
  float by = hallSensor.getYData();
  return atan2(by, bx);               // -pi .. +pi, zero = wherever the magnet points
}

void zeroSensor() {                   // "here" becomes 0
  prevRaw = readSensorRad();
  unwrapped = 0.0f;
}

float measuredRad() {                 // continuous angle relative to the zero
  float raw = readSensorRad();
  float d = raw - prevRaw;
  if (d > PI)       d -= 2.0f * PI;   // jumped from +180 to -180: it's really a small step
  else if (d < -PI) d += 2.0f * PI;   // jumped from -180 to +180
  unwrapped += d;
  prevRaw = raw;
  return SENSOR_DIR * unwrapped;
}

// ---------------- Setup ----------------
void setup() {
  Serial.begin(115200);
  delay(1000);

  Wire.begin();
  Wire.setClock(400000);
  if (hallSensor.begin(TMAG5273_I2C_ADDRESS_INITIAL, Wire) != 1) {
    Serial.println("# TMAG5273 not found");
  }

  driver.voltage_power_supply = 3.3;
  driver.pwm_frequency = 20000;
  driver.voltage_limit = 4;
  driver.init();
  motor.linkDriver(&driver);

  motor.voltage_limit  = 4;
  motor.velocity_limit = 20;                           // rad/s, max speed towards the target
  motor.controller = MotionControlType::angle_openloop;
  motor.init();
  motor.disable();

  pinMode(BTN_START, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(BTN_START), onStart, FALLING);

  Serial.println("# Ready. Press button 13 to start the test.");
}

// ---------------- Loop ----------------
void loop() {
  motor.move(target);                 // must run every loop in open loop

  // Start button: only starts a test when idle
  if (startPressed) {
    startPressed = false;
    if (millis() - lastPress > 200 && state == IDLE) {
      lastPress = millis();
      target = 0.0f;
      motor.enable();
      state = SETTLING;
      stateStart = millis();
      Serial.println("# settling...");
    }
  }

  switch (state) {

    case SETTLING:
      // Give the rotor time to snap to the field, then take the zero
      if (millis() - stateStart >= SETTLE_MS) {
        zeroSensor();
        Serial.println("t_ms,cmd_deg,openloop_deg,meas_deg,err_deg");
        state = RUNNING;
        stateStart = millis();
        lastLog = 0;
      }
      break;

    case RUNNING: {
      float t = (millis() - stateStart) / 1000.0f;     // seconds since the sine started
      if (t >= NUM_PERIODS * PERIOD_S) {
        target = 0.0f;                                 // go back to the start
        state = RETURNING;
        stateStart = millis();
        break;
      }

      target = AMPLITUDE_DEG * DEG_TO_RAD * sin(2.0f * PI * t / PERIOD_S);

      if (millis() - lastLog >= LOG_MS) {
        lastLog = millis();
        float meas = measuredRad();
        Serial.printf("%lu,%.2f,%.2f,%.2f,%.2f\n",
                      millis() - stateStart,
                      target * RAD_TO_DEG,               // what we asked for
                      motor.shaft_angle * RAD_TO_DEG,    // what open loop thinks it did
                      meas * RAD_TO_DEG,                 // what the sensor saw
                      (target - meas) * RAD_TO_DEG);     // tracking error
      }
      break;
    }

    case RETURNING:
      if (millis() - stateStart >= 1000) {
        motor.disable();
        state = IDLE;
        Serial.println("# done");
      }
      break;

    case IDLE:
    default:
      break;
  }
}