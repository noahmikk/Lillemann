#include <I2C.h>

void I2C_Arduino_init(void) {
    Wire.begin(); 
    Wire.setClock(100000); 
} 

void AS5600_sendAdress(uint8_t message){
    Wire.beginTransmission(0x36); 
    Wire.write(message); 
    Wire.endTransmission(false); 
}

uint16_t AS5600_readRaw(void){
    AS5600_sendAdress(static_cast<uint8_t>(0x0C)); 
    uint8_t num_of_bytes = Wire.requestFrom(0x36, 2); 
    
    if (num_of_bytes != 2){
        return 0xFFFF; 
    }
    
    uint8_t high_byte = Wire.read(); 
    uint8_t low_byte = Wire.read(); 
    uint16_t full_byte = ((high_byte & 0xF) << 8) | low_byte; 
    
    return full_byte; 
}


