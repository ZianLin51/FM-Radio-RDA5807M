#include "RDA5807M_Simple.h"

RDA5807M_Simple::RDA5807M_Simple(TwoWire &wirePort, uint8_t i2cAddr)
  : _wire(&wirePort), _addr(i2cAddr) {}

bool RDA5807M_Simple::begin(int sdaPin, int sclPin, uint32_t i2cFreq) {
  _wire->begin(sdaPin, sclPin, i2cFreq);
  return begin();
}

bool RDA5807M_Simple::begin() {
  if (!isConnected()) {
    return false;
  }
  return powerOn();
}

bool RDA5807M_Simple::isConnected() {
  _wire->beginTransmission(_addr);
  return (_wire->endTransmission() == 0);
}

bool RDA5807M_Simple::writeReg(uint8_t reg, uint16_t value) {
  _wire->beginTransmission(_addr);
  _wire->write(reg);
  _wire->write((uint8_t)(value >> 8));
  _wire->write((uint8_t)(value & 0xFF));
  return (_wire->endTransmission() == 0);
}

bool RDA5807M_Simple::readReg(uint8_t reg, uint16_t &value) {
  _wire->beginTransmission(_addr);
  _wire->write(reg);
  if (_wire->endTransmission(false) != 0) {
    return false;
  }

  if (_wire->requestFrom((int)_addr, 2) != 2) {
    return false;
  }

  uint8_t hi = _wire->read();
  uint8_t lo = _wire->read();
  value = ((uint16_t)hi << 8) | lo;
  return true;
}

bool RDA5807M_Simple::updateReg02() { return writeReg(REG_CTRL, _reg02); }
bool RDA5807M_Simple::updateReg03() { return writeReg(REG_CHAN, _reg03); }
bool RDA5807M_Simple::updateReg04() { return writeReg(REG_IOCFG, _reg04); }
bool RDA5807M_Simple::updateReg05() { return writeReg(REG_VOL, _reg05); }

bool RDA5807M_Simple::powerOn() {
  _reg02 = CTRL_ENABLE | CTRL_DMUTE | CTRL_DHIZ;

  // band = 87~108MHz, spacing = 100kHz
  _reg03 = 0x0000;

  // deemphasis = 50us
  _reg04 = (1u << 11);

  _reg05 &= 0xFFF0;
  _reg05 |= (_volume & 0x0F);

  if (!updateReg02()) return false;
  delay(50);
  if (!updateReg03()) return false;
  if (!updateReg04()) return false;
  if (!updateReg05()) return false;

  return setFrequencyMHz(_currentFreqMHz);
}

bool RDA5807M_Simple::softReset() {
  _reg02 |= CTRL_SOFTRESET;
  if (!updateReg02()) return false;
  delay(5);
  _reg02 &= ~CTRL_SOFTRESET;
  return updateReg02();
}

uint16_t RDA5807M_Simple::freqToChan(float mhz) const {
  float f = mhz;
  if (f < 87.0f) f = 87.0f;
  if (f > 108.0f) f = 108.0f;
  return (uint16_t)((f - 87.0f) * 10.0f + 0.5f);
}

float RDA5807M_Simple::chanToFreq(uint16_t chan) const {
  return 87.0f + 0.1f * chan;
}

bool RDA5807M_Simple::setFrequencyMHz(float mhz) {
  uint16_t chan = freqToChan(mhz);

  _reg03 &= ~((uint16_t)0xFFC0);
  _reg03 |= (uint16_t)(chan << 6);
  _reg03 |= CHAN_TUNE;

  if (!updateReg03()) return false;
  if (!waitTuneComplete(800)) return false;

  uint16_t dummy = 0;
  readReg(REG_STATUS, dummy);

  _reg03 &= ~CHAN_TUNE;
  if (!updateReg03()) return false;

  delay(2);
  readReg(REG_STATUS, dummy);

  _currentFreqMHz = chanToFreq(chan);
  return true;
}

float RDA5807M_Simple::getFrequencyMHz() const {
  return _currentFreqMHz;
}

bool RDA5807M_Simple::waitTuneComplete(uint32_t timeoutMs) {
  uint32_t start = millis();
  uint16_t status = 0;

  while (millis() - start < timeoutMs) {
    if (!readReg(REG_STATUS, status)) return false;
    if (status & STATUS_STC) return true;
    delay(10);
  }
  return false;
}

bool RDA5807M_Simple::waitSeekComplete(uint32_t timeoutMs, bool *failed) {
  uint32_t start = millis();
  uint16_t status = 0;

  while (millis() - start < timeoutMs) {
    if (!readReg(REG_STATUS, status)) return false;
    if (status & STATUS_STC) {
      if (failed) *failed = (status & STATUS_SF_BL);
      return true;
    }
    delay(20);
  }
  return false;
}

bool RDA5807M_Simple::seekUp(bool wrap) {
  if (wrap) _reg02 &= ~CTRL_SKMODE;
  else _reg02 |= CTRL_SKMODE;

  _reg02 |= CTRL_SEEKUP;
  _reg02 |= CTRL_SEEK;

  if (!updateReg02()) return false;

  bool failed = false;
  if (!waitSeekComplete(8000, &failed)) return false;

  uint16_t status = 0;
  if (!readReg(REG_STATUS, status)) return false;

  uint16_t chan = status & 0x03FF;
  _currentFreqMHz = chanToFreq(chan);

  _reg02 &= ~CTRL_SEEK;
  if (!updateReg02()) return false;

  delay(2);
  readReg(REG_STATUS, status);

  return !failed;
}

bool RDA5807M_Simple::seekDown(bool wrap) {
  if (wrap) _reg02 &= ~CTRL_SKMODE;
  else _reg02 |= CTRL_SKMODE;

  _reg02 &= ~CTRL_SEEKUP;
  _reg02 |= CTRL_SEEK;

  if (!updateReg02()) return false;

  bool failed = false;
  if (!waitSeekComplete(8000, &failed)) return false;

  uint16_t status = 0;
  if (!readReg(REG_STATUS, status)) return false;

  uint16_t chan = status & 0x03FF;
  _currentFreqMHz = chanToFreq(chan);

  _reg02 &= ~CTRL_SEEK;
  if (!updateReg02()) return false;

  delay(2);
  readReg(REG_STATUS, status);

  return !failed;
}

bool RDA5807M_Simple::setVolume(uint8_t vol) {
  if (vol > 15) vol = 15;
  _volume = vol;
  _reg05 &= 0xFFF0;
  _reg05 |= (_volume & 0x0F);
  return updateReg05();
}

uint8_t RDA5807M_Simple::getVolume() const {
  return _volume;
}

bool RDA5807M_Simple::setMute(bool mute) {
  if (mute) _reg02 &= ~CTRL_DMUTE;
  else _reg02 |= CTRL_DMUTE;
  return updateReg02();
}

bool RDA5807M_Simple::setMono(bool mono) {
  if (mono) _reg02 |= CTRL_MONO;
  else _reg02 &= ~CTRL_MONO;
  return updateReg02();
}

bool RDA5807M_Simple::setBassBoost(bool on) {
  if (on) _reg02 |= CTRL_BASS;
  else _reg02 &= ~CTRL_BASS;
  return updateReg02();
}

uint8_t RDA5807M_Simple::getRSSI() {
  uint16_t val = 0;
  if (!readReg(REG_RSSI, val)) {
    return 0;
  }
  return (uint8_t)((val >> 9) & 0x7F);
}

bool RDA5807M_Simple::isStereo() {
  uint16_t status = 0;
  if (!readReg(REG_STATUS, status)) {
    return false;
  }
  return (status & STATUS_STEREO);
}