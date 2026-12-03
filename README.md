# Raphael v1 Robot Kontrol Kartı Kütüphanesi

**Raphael v1**, Robiduck tarafından geliştirilen **ATmega328PB** tabanlı Mini Sumo robot kontrol kartı için resmi Arduino kütüphanesidir.

---

## 1. Kart Kurulumu (Arduino IDE)

Raphael v1, **ATmega328PB** mikrodenetleyicisi kullandığı için **MiniCore** çekirdeğine ihtiyaç duyar.

1. Arduino IDE'de **Tercihler (Preferences)** penceresini açın.
2. **Ek Devre Kartları Yöneticisi URL'leri** bölümüne aşağıdaki iki bağlantıyı alt alta ekleyin:
   ```text
   https://mcudude.github.io/MiniCore/package_MCUdude_MiniCore_index.json
   https://robiduck.github.io/raphael-board/package_raphael_index.json
   ```
3. **Kart Yöneticisi (Boards Manager)** üzerinden sırayla:
   - Önce **MiniCore** paketini kurun.
   - Ardından **Raphael AVR Boards** paketini kurun.
4. **Araçlar → Kart → Raphael AVR Boards → Raphael v1** seçeneğini seçin.

---

## 2. Kütüphane Kurulumu

### Yöntem A: Arduino Kütüphane Yöneticisi (Önerilen)
1. **Taslak → Library Ekle → Kütüphaneleri Yönet...** menüsünü açın.
2. Arama kutusuna **Raphael** yazın ve **robiduck** tarafından yayınlanan paketi kurun.

### Yöntem B: Manuel (.ZIP)
1. Bu depoyu **Code → Download ZIP** ile indirin.
2. Arduino IDE'de **Taslak → Library Ekle → .ZIP Kitaplığı Ekle...** ile seçin.

---

## 3. Fonksiyon Referansı

```cpp
#include <Raphael.h>
Raphael robot;
```

### Başlatma ve Arayüz
| Fonksiyon | Açıklama |
| :--- | :--- |
| `robot.begin()` | Tüm donanım pinlerini başlatır ve motorları durdurur (`setup()` içinde çağrılmalıdır). |
| `robot.ledYak()` / `robot.ledSondur()` | Dahili durum LED'ini (`D13`) yakar / söndürür. |
| `robot.buzzerCal(frekans, sure)` | Pasif buzzer'ı (`A2`) belirtilen frekansta (Hz) ve sürede (ms) çalar. |
| `robot.buzzerSustur()` | Çalan buzzer sesini hemen durdurur. |
| `robot.butonBasildiMi()` | Kullanıcı butonuna (`A1`) basıldığında `true` döndürür. |

### Sensör ve Veri Okuma
| Fonksiyon | Açıklama |
| :--- | :--- |
| `robot.bataryaVoltaj()` | LiPo batarya voltajını (`A5`, 10K/4.7K bölücü) `float` (Volt) olarak döndürür. |
| `robot.taktikOku()` | 4-bit Rotary Switch konumunu (`0–9`) `uint8_t` olarak döndürür. |
| `robot.dijitalSensorOku(pin)` | Belirtilen sensör pinini dijital (`bool`) olarak okur. |
| `robot.analogSensorOku(pin)` | Belirtilen analog sensör pinini (`0–1023`) okur. |

### Motor Kontrolü (`VNH7100BASTR`)
| Fonksiyon | Açıklama |
| :--- | :--- |
| `robot.setMotor(solHiz, sagHiz)` | Sol ve sağ motorlara `-255` ile `+255` arası bağımsız PWM hız/yön verir (PID uyumlu). |
| `robot.ileri(hiz)` / `robot.geri(hiz)` | Her iki motoru `0–255` hızında ileri veya geri sürer. |
| `robot.solaDon(hiz)` / `robot.sagaDon(hiz)` | Kendi ekseninde sola veya sağa döndürür. |
| `robot.dur()` | Motor çıkışlarını sıfırlar (`INA=LOW, INB=LOW`). |
| `robot.fren()` | Aktif elektronik fren uygular (`INA=HIGH, INB=HIGH`). |

---

## 4. Donanımsal Pin Haritası (`raphael_v0.1`)

| Donanım Bloğu | Arduino Pini | MCU Bacağı | Kütüphane Sabiti / Fonksiyonu | Açıklama |
| :--- | :--- | :--- | :--- | :--- |
| **Durum LED'i** | `D13` | `PB5` | `robot.ledYak()` / `ledSondur()` | Kart üstü durum LED'i |
| **Kullanıcı Butonu** | `A1` | `PC1` | `robot.butonBasildiMi()` | Harici 4.7K pull-up'lı buton |
| **Pasif Buzzer** | `A2` | `PC2` | `robot.buzzerCal()` | BC847 sürücülü pasif buzzer |
| **LiPo Voltaj** | `A5` | `PC5` | `robot.bataryaVoltaj()` | 10K / 4.7K gerilim bölücü (`V_RAW`) |
| **Rotary Switch** | `D23, D26, D24, D25` | `PE0, PE3, PE1, PE2` | `robot.taktikOku()` | 4-bit BCD taktik anahtarı (`B1, B2, B4, B8`) |
| **Sol Motor (M1)** | `D5`, `D6` | `PD5`, `PD6` | `robot.setMotor()` | `VNH7100BASTR` (`INA_M1`, `INB_M1`) |
| **Sağ Motor (M2)** | `D9`, `D10` | `PB1`, `PB2` | `robot.setMotor()` | `VNH7100BASTR` (`INA_M2`, `INB_M2`) |
| **12V Sensör 1 (Sol JST)** | `D3` | `PD3` (`INT1`) | `Raphael::NPN1` | 12V NPN sensör girişi (10K pull-up + 15K/10K bölücü) |
| **12V Sensör 2 (Sağ JST)** | `D2` | `PD2` (`INT0`) | `Raphael::NPN2` | 12V NPN sensör girişi (10K pull-up + 15K/10K bölücü) |
| **4x3 Sensör Bloğu 1** | `D12` | `PB4` | `Raphael::SENS1` | 5V Sensör girişi (`Jd11`) |
| **4x3 Sensör Bloğu 2** | `D11` | `PB3` | `Raphael::SENS2` | 5V Sensör girişi (`Jd12`) |
| **4x3 Sensör Bloğu 3** | `D8` | `PB0` | `Raphael::SENS3` | 5V Sensör girişi (`Jd5`) |
| **4x3 Sensör Bloğu 4** | `D7` | `PD7` | `Raphael::SENS4` | 5V Sensör girişi (`Jd6`) |
| **Sol Kenar Sensörü** | `A4` | `PC4` | `Raphael::SENS5` | 5V Sensör girişi (`Jd4`) |
| **Üst Sensör / MEB Start** | `A3` | `PC3` | `Raphael::SENS6` / `Raphael::START` | MEB başlatma modülü veya sensör (`Jd3`) |
| **Sağ Alt Kenar Sensörü** | `D4` | `PD4` | `Raphael::SENS7` | 5V Sensör girişi (`Jd10`) |
| **Sağ Üst Zemin / QTR** | `A0` | `PC0` | `Raphael::ZEMIN` | QTR / Zemin sensörü (`Jd7`) |

---

## 5. Örnek Kullanım

Kurulum sonrası Arduino IDE'de **Dosya → Örnekler → Raphael → Raphael_Test** yolundan tüm sensör, buton, buzzer, LiPo voltaj ve motorları test eden hazır örneği açabilirsiniz.
