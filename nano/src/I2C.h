#pragma once
#include <Arduino.h>
#include <cstdint>
#include <Wire.h>

void I2C_Arduino_init(void);

void AS5600_sendAdress(uint16_t message); 

uint16_t AS5600_readRaw(void); 

uint8_t AS5600_readStatus(); 
