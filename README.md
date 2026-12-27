# Driver_Vehicle_FOC_ESP32_MotorDriver_Project
A repository for a project that I am building with on my computer in the Winter vacation 2026. 
I am working with Sparkfun IoT Motor Driver with FOC, a MATLAB Vehicle model which would be flashed onto an STM32 Nucleo Board to imitate a Electric Vehicle powertrain and a driver built in Python.

The project has three domains:
   - An Arduino Code for the Motor Driver
   - A Simulink Model with State Machines and Longitudinal Vehicle dynamics (might include gear transitions)
   - A python script which could use the keyboard inputs as throttle pedal and brake pedal inputs and could communicate as the vehicle master with both STM32 and the motor driver
     
