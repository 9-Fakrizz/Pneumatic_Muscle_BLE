//This example code is in the Public Domain (or CC0 licensed, at your option.)
//By Evandro Copercini - 2018
//
//This example creates a bridge between Serial and Classical Bluetooth (SPP)
//and also demonstrate that SerialBT have the same functionalities of a normal Serial

#include "BluetoothSerial.h"

//#define USE_PIN // Uncomment this to use PIN during pairing. The pin is specified on the line below
const char *pin = "1234"; // Change this to more secure PIN.

String device_name = "ESP32-BT-Slave";

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run `make menuconfig` to and enable it
#endif

#if !defined(CONFIG_BT_SPP_ENABLED)
#error Serial Bluetooth not available or not enabled. It is only available for the ESP32 chip.
#endif

#define sln_pin 4
#define pump_pin 2

BluetoothSerial SerialBT;
char command;
long timer0;

void setup() {
  Serial.begin(115200);
  SerialBT.begin(device_name); //Bluetooth device name
  Serial.printf("The device with name \"%s\" is started.\nNow you can pair it with Bluetooth!\n", device_name.c_str());
  //Serial.printf("The device with name \"%s\" and MAC address %s is started.\nNow you can pair it with Bluetooth!\n", device_name.c_str(), SerialBT.getMacString()); // Use this after the MAC method is implemented
  #ifdef USE_PIN
    SerialBT.setPin(pin);
    Serial.println("Using PIN");
  #endif

  pinMode(sln_pin, OUTPUT);
  pinMode(pump_pin, OUTPUT);
  digitalWrite(sln_pin, LOW);
  digitalWrite(pump_pin, LOW);

  timer0 = millis();
}

void loop() {
  //for sending
  // if (Serial.available()) {
  //   SerialBT.write('0');
  // }

  //for receiving
  if (SerialBT.available()) {
    // Serial.write(SerialBT.read());
    command = SerialBT.read();
    Serial.println("command is : "+String(command));
  }

  if((millis() - timer0) > 1500){
    command = '0';
    Serial.println("reset command to 0 ........");
    timer0 = millis();
  }

  // 1 is for pump, 2 is for solenoid
  if(String(command) == "2" ){
    digitalWrite(sln_pin, HIGH);
    Serial.println("Solenoid On");
  }
  else if(String(command) == "1"){
    digitalWrite(pump_pin, HIGH);
    Serial.println("Pump On");
  }
  else{
    digitalWrite(sln_pin, LOW);
    digitalWrite(pump_pin, LOW);
    Serial.println("everything off");
  }

  delay(20);
}
