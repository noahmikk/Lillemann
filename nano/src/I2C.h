#pragma once
#include <Arduino.h>
#include <cstdint>
#include <Wire.h>
constexpr uint8_t AS5600_ADDR = 0x36; 
constexpr uint8_t AS5600_REGSTATUS = 0x0B; 
constexpr uint8_t AS5600_RAWREG = 0xC0; 
constexpr uint32_t FAST_I2C = 400000; 
constexpr uint32_t NORMAL_I2C = 100000;
constexpr float AS5600degRatio = 360/4096; 


void I2C_Arduino_init(uint32_t clockspeed);

void AS5600_sendAdress(uint16_t message); 

uint16_t AS5600_readRaw(void); 

uint8_t AS5600_readStatus(); 

void AS5600_update(); 
