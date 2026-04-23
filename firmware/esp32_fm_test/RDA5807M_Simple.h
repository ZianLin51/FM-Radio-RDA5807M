#ifndef RDA5807M_SIMPLE_H
#define RDA5807M_SIMPLE_H

#include <Arduino.h>
#include <Wire.h>

class RDA5807M_Simple {
public:
  explicit RDA5807M_Simple(TwoWire &wirePort = Wire, uint8_t i2cAddr = 0x11);

  bool begin(int sdaPin, int sclPin, uint32_t i2cFreq = 100000);
  bool begin();

  bool isConnected();

  bool powerOn();
  bool softReset();

  bool setFrequencyMHz(float mhz);
  float getFrequencyMHz() const;

  bool seekUp(bool wrap = true);
  bool seekDown(bool wrap = true);

  bool setVolume(uint8_t vol);   // 0..15
  uint8_t getVolume() const;

  bool setMute(bool mute);
  bool setMono(bool mono);
  bool setBassBoost(bool on);

  uint8_t getRSSI();
  bool isStereo();

  bool waitTuneComplete(uint32_t timeoutMs = 500);
  bool waitSeekComplete(uint32_t timeoutMs = 5000, bool *failed = nullptr);

private:
  TwoWire *_wire;
  uint8_t _addr;
  uint8_t _volume = 3;
  float _currentFreqMHz = 101.9f;

  uint16_t _reg02 = 0;
  uint16_t _reg03 = 0;
  uint16_t _reg04 = 0;
  uint16_t _reg05 = 0;

  static constexpr uint8_t REG_CHIPID = 0x00;
  static constexpr uint8_t REG_CTRL   = 0x02;
  static constexpr uint8_t REG_CHAN   = 0x03;
  static constexpr uint8_t REG_IOCFG  = 0x04;
  static constexpr uint8_t REG_VOL    = 0x05;
  static constexpr uint8_t REG_STATUS = 0x0A;
  static constexpr uint8_t REG_RSSI   = 0x0B;

  static constexpr uint16_t CTRL_DHIZ      = (1u << 15);
  static constexpr uint16_t CTRL_DMUTE     = (1u << 14);
  static constexpr uint16_t CTRL_MONO      = (1u << 13);
  static constexpr uint16_t CTRL_BASS      = (1u << 12);
  static constexpr uint16_t CTRL_SEEKUP    = (1u << 9);
  static constexpr uint16_t CTRL_SEEK      = (1u << 8);
  static constexpr uint16_t CTRL_SKMODE    = (1u << 7);
  static constexpr uint16_t CTRL_SOFTRESET = (1u << 1);
  static constexpr uint16_t CTRL_ENABLE    = (1u << 0);

  static constexpr uint16_t CHAN_TUNE      = (1u << 4);

  static constexpr uint16_t STATUS_STC     = (1u << 14);
  static constexpr uint16_t STATUS_SF_BL   = (1u << 13);
  static constexpr uint16_t STATUS_STEREO  = (1u << 10);

  bool writeReg(uint8_t reg, uint16_t value);
  bool readReg(uint8_t reg, uint16_t &value);

  uint16_t freqToChan(float mhz) const;
  float chanToFreq(uint16_t chan) const;

  bool updateReg02();
  bool updateReg03();
  bool updateReg04();
  bool updateReg05();
};

#endif