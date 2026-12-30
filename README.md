# Driver\_Vehicle\_FOC\_ESP32\_MotorDriver\_Project

A repository for a project that I am building with on my computer in the Winter vacation 2026.
I am working with Sparkfun IoT Motor Driver with FOC Control implemented on its motor, a MATLAB Vehicle model with a state machine for drive mode selection integrated and flashed onto an STM32 Nucleo Board. The whole system is supposed to imitate an electric vehicle powertrain with a driver.

The project has four domains:

* An Arduino Code for the Motor Driver
* A Simulink Model with a Vehicle level State Machine for choosing DRIVE \& REVERSE modes based on communication with the Python Script along with Longitudinal Vehicle dynamics (might include gear transitions).
* An STM32 Embedded Code where the Simulink model is exported along with some LED functionality
* A Python script which could use the keyboard inputs as throttle pedal and brake pedal inputs and could communicate as the vehicle master with both STM32 and the motor driver

