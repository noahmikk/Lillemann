#include "I2C.h"
static uint16_t motorpos = 0; 
static uint32_t time = 0; 
static int32_t filteredspeed = 0; 
static int16_t rounds = 0; 

void I2C_Arduino_init(uint32_t clockspeed) {
    Wire.begin(); 
    Wire.setClock(clockspeed); 
} 

bool AS5600_sendAdress(uint8_t message){
    Wire.beginTransmission(AS5600_ADDR); 
    Wire.write(message); 
    bool value = Wire.endTransmission();
    return !value; 
}

bool AS5600_init(void){
    bool test1 = AS5600_sendAdress(static_cast<uint8_t>(AS5600_RAWREG)); 
    bool test2 = false; 
    uint8_t status = AS5600_readStatus(); 
    if ( (status & (1<<5)) && !(status & (1<<4)) && !(status & (1<<3)) ){
        test2 = true; 
    }
    return test1 && test2; 
}

uint16_t AS5600_readRaw(void){
    bool check = AS5600_sendAdress(static_cast<uint8_t>(AS5600_RAWREG)); 
    
    if (!check) {
        return 0xFFFF; 
    }  
    
    uint8_t num_of_bytes = Wire.requestFrom(AS5600_ADDR, 2); 
    
    if (num_of_bytes != 2) {
        return 0xFFFF; 
    }
    
    uint8_t high_byte = Wire.read(); 
    uint8_t low_byte = Wire.read(); 
    uint16_t full_byte = ((high_byte & 0xF) << 8) | low_byte; 
    
    return full_byte; 
}

uint8_t AS5600_readStatus(void) {
    bool check = AS5600_sendAdress(static_cast<uint8_t>(AS5600_REGSTATUS));
    
    if (!check) {
        return 0x00; 
    } 

    uint8_t num_of_bytes = Wire.requestFrom(0x36, 1); 

    if (num_of_bytes != 1) {
        return 0x00; 
    }

    uint8_t full_byte = Wire.read(); 
    return full_byte; 
}

void AS5600_update_rounds(void){
    uint16_t current_angle = AS5600_readRaw(); 
    float dif = AS5600degRatio*(current_angle - motorpos);
    if (dif > 180) {
        rounds -= 1; 
    }
    if (!dif < 180) {
        rounds += 1; 
    }  

    uint16_t timedif = time - micros();
    filteredspeed = filteredspeed + 0.67*(dif/timedif - filteredspeed);
    motorpos = current_angle; 
    time = micros(); 
}



