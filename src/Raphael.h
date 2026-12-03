#ifndef RAPHAEL_H
#define RAPHAEL_H

#include <Arduino.h>

class Raphael {
  public:
    Raphael();

    // Sistemi başlatır (tüm donanım pinlerini yapılandırır ve motorları durdurur)
    void begin();

    // Motor kontrolü (-255 ile +255 arası değer alır, PID için uygundur)
    void setMotor(int solHiz, int sagHiz);

    // Temel motor fonksiyonları (0 - 255)
    void ileri(uint8_t hiz);
    void geri(uint8_t hiz);
    void solaDon(uint8_t hiz);
    void sagaDon(uint8_t hiz);
    void dur();
    void fren(); // Aktif elektronik frenleme (INA & INB HIGH)

    // Arayüz ve geri bildirim
    void ledYak();
    void ledSondur();
    void buzzerCal(uint16_t frekans, uint16_t sure);
    void buzzerSustur();
    bool butonBasildiMi();

    // Sensör ve veri okuma
    float bataryaVoltaj();
    uint8_t taktikOku(); // 4-bit Rotary Switch değerini döner (SH-7010 ile 0-9)
    bool dijitalSensorOku(uint8_t pin);
    uint16_t analogSensorOku(uint8_t pin);

    // Sensör pin sabitleri (raphael_v0.1 şematiğine göre)
    static const uint8_t SENS1 = 12;  // D12 - 4x3 Sensör Bloğu (SENSOR7 / Jd11)
    static const uint8_t SENS2 = 11;  // D11 - 4x3 Sensör Bloğu (SENSOR6 / Jd12)
    static const uint8_t SENS3 = 8;   // D8  - 4x3 Sensör Bloğu (SENSOR5 / Jd5)
    static const uint8_t SENS4 = 7;   // D7  - 4x3 Sensör Bloğu (SENSOR4 / Jd6)
    static const uint8_t SENS5 = A4;  // A4  - Sol Kenar Sensörü (SENSOR3 / Jd4)
    static const uint8_t SENS6 = A3;  // A3  - Üst Sensör / MEB Start (SENSOR2 / Jd3)
    static const uint8_t SENS7 = 4;   // D4  - Sağ Alt Kenar Sensörü (SENSOR1 / Jd10)
    static const uint8_t ZEMIN = A0;  // A0  - Sağ Üst QTR / Zemin Sensörü (QTRSENSOR1 / Jd7)
    static const uint8_t START = A3;  // A3  - MEB Başlatma Modülü (SENS6 ile aynı pin)
    static const uint8_t NPN1  = 3;   // D3  - 12V NPN Sensör 1 (Sol JST / Jd9, INT1)
    static const uint8_t NPN2  = 2;   // D2  - 12V NPN Sensör 2 (Sağ JST / Jd1, INT0)

  private:
    // Raphael v1 dahili donanım haritası
    const uint8_t _led    = 13; // PB5
    const uint8_t _buzzer = A2; // PC2
    const uint8_t _buton  = A1; // PC1
    const uint8_t _lipo   = A5; // PC5 (10K / 4.7K gerilim bölücü)

    const uint8_t _m1_ina = 5;  // PD5 (VNH7100 U4)
    const uint8_t _m1_inb = 6;  // PD6 (VNH7100 U4)
    const uint8_t _m2_ina = 9;  // PB1 (VNH7100 U5)
    const uint8_t _m2_inb = 10; // PB2 (VNH7100 U5)

    const uint8_t _sw1 = 23;    // PE0 (Bit 1)
    const uint8_t _sw2 = 26;    // PE3 (Bit 2)
    const uint8_t _sw4 = 24;    // PE1 (Bit 4)
    const uint8_t _sw8 = 25;    // PE2 (Bit 8)

    void motorSur(uint8_t pinA, uint8_t pinB, int hiz);
};

#endif
