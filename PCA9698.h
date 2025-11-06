#ifndef PCA9698_H
#define PCA9698_H

#include <Arduino.h>
#include <Wire.h>

class PCA9698 {
public:
    PCA9698(uint8_t i2cAddress);
    bool begin(TwoWire &wirePort = Wire);
    void digitalWrite(uint8_t pin, uint8_t value);
    int  digitalRead(uint8_t pin);
    void pinMode(uint8_t pin, uint8_t mode);

private:
    uint8_t _i2cAddress;
    TwoWire* _wire;

    // PCA9698 má 5 portů (0–4), každý 8 bitů
    uint8_t portOutput[5];
    uint8_t portConfig[5]; // 0 = výstup, 1 = vstup

    void updatePort(uint8_t port);
    void writeRegister(uint8_t reg, uint8_t value);
    uint8_t readRegister(uint8_t reg);
    void mapPinToPortBit(uint8_t pin, uint8_t &port, uint8_t &bit);
};

#endif
