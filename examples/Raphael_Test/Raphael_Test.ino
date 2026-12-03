// ---------------------------------------------------------
// RAPHAEL v1 - KÜTÜPHANE TABANLI DONANIM TEST KODU
// ---------------------------------------------------------

#include <Raphael.h>

Raphael robot;

unsigned long sonYazdirmaZamani = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("========================================");
  Serial.println("--- RAPHAEL v1 SİSTEM TESTİ BAŞLADI ---");
  Serial.println("========================================");

  robot.begin();

  // Açılış sesli bildirimi
  robot.buzzerCal(1200, 150);
  delay(200);
  robot.buzzerCal(1800, 300);
  delay(300);

  Serial.println("Sistem hazır. Sensör ve donanım verileri okunuyor.");
  Serial.println("Motor testi için kullanıcı butonuna (A1) basın.");
  Serial.println("------------------------------------------------");
}

void loop() {
  // 1. Kullanıcı butonu ile motor testi
  if (robot.butonBasildiMi()) {
    motorTestGorevi();
  }

  // 2. Her 500 ms'de bir donanım verilerini seri porta yazdır
  if (millis() - sonYazdirmaZamani > 500) {
    sonYazdirmaZamani = millis();

    static bool ledDurum = false;
    ledDurum = !ledDurum;
    if (ledDurum) robot.ledYak();
    else robot.ledSondur();

    float voltaj   = robot.bataryaVoltaj();
    uint8_t taktik = robot.taktikOku();

    // 4x3 Sensör bloğu ve kenar sensörleri
    bool s1    = robot.dijitalSensorOku(Raphael::SENS1); // D12
    bool s2    = robot.dijitalSensorOku(Raphael::SENS2); // D11
    bool s3    = robot.dijitalSensorOku(Raphael::SENS3); // D8
    bool s4    = robot.dijitalSensorOku(Raphael::SENS4); // D7
    bool s5    = robot.dijitalSensorOku(Raphael::SENS5); // A4
    bool s6    = robot.dijitalSensorOku(Raphael::SENS6); // A3 (MEB Start)
    bool s7    = robot.dijitalSensorOku(Raphael::SENS7); // D4
    bool zemin = robot.dijitalSensorOku(Raphael::ZEMIN); // A0 (QTR / Zemin)

    // 12V Endüstriyel NPN sensör girişleri
    bool npn1  = robot.dijitalSensorOku(Raphael::NPN1);  // D3 (Sol JST)
    bool npn2  = robot.dijitalSensorOku(Raphael::NPN2);  // D2 (Sağ JST)

    Serial.print("LIPO: "); Serial.print(voltaj, 2); Serial.print("V");
    Serial.print(" | TAKTIK: "); Serial.print(taktik);
    Serial.print(" | SENS(12,11,8,7,A4,A3,D4,A0): ");
    Serial.print(s1); Serial.print("-");
    Serial.print(s2); Serial.print("-");
    Serial.print(s3); Serial.print("-");
    Serial.print(s4); Serial.print("-");
    Serial.print(s5); Serial.print("-");
    Serial.print(s6); Serial.print("-");
    Serial.print(s7); Serial.print("-");
    Serial.print(zemin);
    Serial.print(" | NPN(D3,D2): ");
    Serial.print(npn1); Serial.print("-");
    Serial.println(npn2);
  }
}

void motorTestGorevi() {
  Serial.println("\n*** MOTOR SÜRÜCÜ TESTİ AKTİF ***");
  robot.buzzerCal(1000, 200);
  delay(300);

  Serial.println("-> Sol Motor (M1) İLERİ (%100 PWM)");
  robot.setMotor(255, 0);
  delay(2000);
  robot.dur();
  delay(500);

  Serial.println("-> Sağ Motor (M2) İLERİ (%100 PWM)");
  robot.setMotor(0, 255);
  delay(2000);
  robot.dur();
  delay(500);

  Serial.println("-> Çift Motor GERİ (%60 PWM)");
  robot.setMotor(-150, -150);
  delay(2000);

  Serial.println("-> AKTİF ELEKTRONİK FRENLEME");
  robot.fren();
  robot.buzzerCal(2200, 400);
  delay(1000);

  robot.dur();
  Serial.println("*** MOTOR SÜRÜCÜ TESTİ TAMAMLANDI ***\n");
}
