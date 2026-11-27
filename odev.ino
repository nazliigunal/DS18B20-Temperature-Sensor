// kullanicagimiz pini tanimladik
#define DATA_PIN 2 
#include <stdint.h> // int16_t turunu kullandigimiz icin ekledik 
// calismamasinin nedeni olabilir mi diye

// 0 biti yazdirma
//60 mikrosaniye LOW tuttugumuz icin 0 bitini gonderiyor
void write_0() {
  pinMode(DATA_PIN, OUTPUT);
  digitalWrite(DATA_PIN, LOW);
  delayMicroseconds(60);
  pinMode(DATA_PIN, INPUT_PULLUP);
  delayMicroseconds(1);
}

// sensore 1 gonderme
//0 gondermekten farkli olarak 1 gondermek icin 5 mikrosaniye bekliyoruz
// hem 0 hem de 1 gondermek icin LOW yapilir onun suresi hangisi oldugunu belirler
void write_1() {
  pinMode(DATA_PIN, OUTPUT);
  digitalWrite(DATA_PIN, LOW);
  delayMicroseconds(5);
  pinMode(DATA_PIN, INPUT_PULLUP);
  delayMicroseconds(60);
}

// 8 bit veriyi gondermek icin
//tek tek bitler okunur
void write_byte(int a) {
  for (int i = 0; i < 8; i++) {
    if (a & 1) //bit duzeyindeki and islemidir bit 1 mi diye kontrol etmemizi saglar
      write_1();
    else
      write_0();
    a = a >> 1;//saga kaydirmak icin
  }
}

// reset ve presence
//sesore reset darbesi gonderip cevap verip vermedigi kontrol edilir
bool reset_sensor() {
  pinMode(DATA_PIN, OUTPUT);
  digitalWrite(DATA_PIN, LOW);
  delayMicroseconds(480);//reset darbesi gondermek icin kullanilan suredir

  pinMode(DATA_PIN, INPUT_PULLUP);
  delayMicroseconds(70);

  bool var = (digitalRead(DATA_PIN) == LOW); //okunan deger LOW mu diye bakilir
  // reset darbesinden sonra var oldugunu gostermek icin hatti LOW seviyesine ceker

  delayMicroseconds(410);
  return var;
}

// bir bit okuma
// okuma zamani baslatip sensorun gonderdigi biti okur
int read_bit() {
  pinMode(DATA_PIN, OUTPUT);
  digitalWrite(DATA_PIN, LOW);
  delayMicroseconds(3);

  pinMode(DATA_PIN, INPUT_PULLUP);
  delayMicroseconds(10);

  int bit = digitalRead(DATA_PIN);
  delayMicroseconds(53);

  return bit;
}

// byte okuma
// bit okumayi 8 kez cagiriyoruz
// bu ';lemlerde 0 lari degil birleri okuruz(ben oyle anladim)
int read_byte() {
  int a = 0;
  for (int i = 0; i < 8; i++) {
    if (read_bit())
      a = a | (1 << i);
  }
  return a;
}

// sicaklik okuma ve yazma
//
float sicaklik_oku() {
  if (!reset_sensor())//sensore reset gonderip varligi kontrol edilir ve not yapilir
    return -1000;// oylesine bi hata islemi

  write_byte(0xCC); // Skip ROM
  write_byte(0x44); // Convert T sicaklik donusumunu baslatir

  delay(750); // 12 bit donusum icin beklenmesi gereken sure

  if (!reset_sensor())
    return -1000;

  write_byte(0xCC); // Skip ROM 
  write_byte(0xBE); // Read Scratchpad (gecici bellek gibi)

  //sicaklik verimiz 16 bit uzunlugundadir onu 2 ye ayiririz high ve low diye
  int low = read_byte();
  int high = read_byte();

  // tek bir 16 bitlik hale getirmek icin
  int raw = (high << 8) | low;
  return (int16_t)raw / 16.0;//sicakligin gercek degerini hesaplamak icin

}

void setup() {
  Serial.begin(9600);
  pinMode(DATA_PIN, INPUT_PULLUP);
  Serial.println("Sistem Baslatildi");
}

void loop() {
  float sicaklik = sicaklik_oku();

  if (sicaklik == -1000) {
    Serial.println("Sensor bulunamadi");
  } else {
    Serial.print("Sicaklik: ");
    Serial.print(sicaklik);
    Serial.println(" C");
  }

  delay(2000);
} 
