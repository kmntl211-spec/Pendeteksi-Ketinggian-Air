#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

#define trigPin 5
#define echoPin 18

// ===== TABEL KALIBRASI (hasil pengukuran) =====
const float tabelJarak[]  = {10.80, 9.45, 7.79, 6.50, 5.54, 4.90,   4.10,   3.80};
const float tabelVolume[] = {0,     50,   100,  150,  200,  250, 300, 350};
const int jumlahTitik = sizeof(tabelJarak) / sizeof(tabelJarak[0]);

const float volumeMaks = 500.0;

// Nilai tengah dari 15 pembacaan
float bacaJarak()
{
  float data[15];
  int n = 0;

  for (int i = 0; i < 15; i++)
  {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    long durasi = pulseIn(echoPin, HIGH, 30000);

    if (durasi > 0)
    {
      float d = durasi * 0.0343 / 2.0;
      int j = n - 1;
      while (j >= 0 && data[j] > d)
      {
        data[j + 1] = data[j];
        j--;
      }
      data[j + 1] = d;
      n++;
    }
    delay(40);
  }

  if (n == 0) return -1;
  return data[n / 2];
}

// Interpolasi antar titik tabel
float hitungVolume(float jarak)
{
  int k = 1;
  while (k < jumlahTitik - 1 && jarak < tabelJarak[k]) k++;

  float d0 = tabelJarak[k - 1], d1 = tabelJarak[k];
  float v0 = tabelVolume[k - 1], v1 = tabelVolume[k];

  float volume = v0 + (d0 - jarak) * (v1 - v0) / (d0 - d1);
  return constrain(volume, 0.0, volumeMaks);
}

void setup()
{
  Serial.begin(115200);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Sistem Pengukur");
  lcd.setCursor(0, 1);
  lcd.print("Volume Air 500mL");
  delay(2000);
  lcd.clear();
}

void loop()
{
  float jarak = bacaJarak();

  if (jarak < 0)
  {
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error    ");
    lcd.setCursor(0, 1);
    lcd.print("Periksa Sensor  ");
    delay(500);
    return;
  }

  float volume = hitungVolume(jarak);

  Serial.printf("Jarak: %.2f cm | Volume: %.0f mL\n", jarak, volume);

  char a[17], b[17], teks[17];
  snprintf(a, sizeof(a), "Jarak: %.2f cm", jarak);
  snprintf(b, sizeof(b), "Volume: %.0f mL", volume);

  lcd.setCursor(0, 0);
  snprintf(teks, sizeof(teks), "%-16s", a);
  lcd.print(teks);
  lcd.setCursor(0, 1);
  snprintf(teks, sizeof(teks), "%-16s", b);
  lcd.print(teks);

  delay(500);
}