#include "PCA9698.h"

// PCA9698 registry
#define PCA9698_INPUT0     0x00
#define PCA9698_OUTPUT0    0x08
#define PCA9698_CONFIG0    0x18

PCA9698::PCA9698(uint8_t i2cAddress) {
    _i2cAddress = i2cAddress;
    _wire = &Wire;

    for (int i = 0; i < 5; i++) {
        portOutput[i] = 0x00;
        portConfig[i] = 0x00; // defaultně vše jako výstup
    }
}

bool PCA9698::begin(TwoWire &wirePort) {
    _wire = &wirePort;
    _wire->begin();

    // Nastaví všechny piny jako výstup (CONFIG = 0)
    for (uint8_t p = 0; p < 5; p++) {
        writeRegister(PCA9698_CONFIG0 + p, portConfig[p]);
        writeRegister(PCA9698_OUTPUT0 + p, portOutput[p]);
    }
    return true;
}

void PCA9698::mapPinToPortBit(uint8_t pin, uint8_t &port, uint8_t &bit) {
    if (pin <= 5) { port = 1; bit = pin; }             // P1.0–P1.5
    else if (pin <= 11) { port = 0; bit = pin - 6; }   // P0.0–P0.5
    else if (pin <= 17) { port = 4; bit = pin - 12; }  // P4.0–P4.5
    else if (pin <= 23) { port = 3; bit = pin - 18; }  // P3.0–P3.5
    else { port = 0xFF; bit = 0xFF; } // neplatné
}

void PCA9698::digitalWrite(uint8_t pin, uint8_t value) {
    uint8_t port, bit;
    mapPinToPortBit(pin, port, bit);
    if (port == 0xFF) return;

    if (value == HIGH)
        portOutput[port] |= (1 << bit);
    else
        portOutput[port] &= ~(1 << bit);

    updatePort(port);
}

int PCA9698::digitalRead(uint8_t pin) {
    uint8_t port, bit;
    mapPinToPortBit(pin, port, bit);
    if (port == 0xFF) return LOW;

    uint8_t inputVal = readRegister(PCA9698_INPUT0 + port);
    return (inputVal & (1 << bit)) ? HIGH : LOW;
}

void PCA9698::pinMode(uint8_t pin, uint8_t mode) {
    uint8_t port, bit;
    mapPinToPortBit(pin, port, bit);
    if (port == 0xFF) return;

    if (mode == OUTPUT)
        portConfig[port] &= ~(1 << bit);
    else
        portConfig[port] |= (1 << bit);

    writeRegister(PCA9698_CONFIG0 + port, portConfig[port]);
}

void PCA9698::updatePort(uint8_t port) {
    writeRegister(PCA9698_OUTPUT0 + port, portOutput[port]);
}

void PCA9698::writeRegister(uint8_t reg, uint8_t value) {
    _wire->beginTransmission(_i2cAddress);
    _wire->write(reg);
    _wire->write(value);
    _wire->endTransmission();
}

uint8_t PCA9698::readRegister(uint8_t reg) {
    _wire->beginTransmission(_i2cAddress);
    _wire->write(reg);
    _wire->endTransmission(false);

    _wire->requestFrom(_i2cAddress, (uint8_t)1);
    if (_wire->available())
        return _wire->read();
    return 0;
}
