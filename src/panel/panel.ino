// GUNCELLEME NOTU: Uygulamada "Wi-Fi'a yeniden baglan" butonu; Wi-Fi koptuktan sonra daha sik arar
// WAVEX Panel v21 = v20 + (10 Aralik, kullanici istegi: "Wi-Fi'a tekrar baglan ozelligi olmali, 10 dk uzun"):
//   1) "WIFINOW" (uygulamadaki "Wi-Fi'a yeniden baglan" butonu): kayitli aglari (ev + telefon paylasimi) HEMEN arar
//      ve en gucluye baglanir. Kayitli ag bilgileri degismez.
//   2) Wi-Fi yokken arama araligi: ilk 10 dk 30 sn'de bir (eskiden 1 dk), sonra 2 dk'da bir (eskiden 3 dk).
//      Her arama ~1,5 sn; panel aradan sonra kendi kanalina doner (kumanda baglantisi etkilenmez).
// (v20 notu:) Kumandanin yeni surumunu uygulama soyler; kumanda Wi-Fi'dan kendini gunceller
// WAVEX Panel v20 = v19 + (10 Aralik):
//   1) "KUMVER <n>" (uygulama panele baglaninca yollar): GitHub'daki en yeni kumanda surumu. Panel bunu Wi-Fi'a
//      bagliyken 10 sn'de bir kumandaya duyurur; kumanda (C6 v46+) Wi-Fi bilgisini ister ve kendini Wi-Fi'dan gunceller.
//      Gerekce: panelin bos bellegi (~15 KB) surum listesini HTTPS ile indirmeye yetmiyor, duyuru hic yapilamiyordu.
//   2) Surum listesi alinamazsa buluta "fwErr<kod>/<bos bellek>k" yazilir (once sessizce kayboluyordu).
// (v19 notu:) Kumanda telefondan guncellenirken panel telsizi susar (panel acikken de guncelleme kesilmez)
// WAVEX Panel v19 = v18 + SESSIZ MOD (10 Aralik):
//   Kumanda (XIAO C6) tek telsizle hem Bluetooth hem panel mesajlarini dinler; panel acikken saniyede bir gelen
//   uzun menzil (LR) mesajlari telefondan guncellemeyi kesiyordu (10 Aralik 00:47: %4'te / 61 KB'ta kesildi;
//   panel kapaliyken gecer). Uygulama kumandayi guncellemeden once panele "QUIET <sn>" gonderir: panel KORUMA
//   KAPALIYKEN bu sure boyunca kumandaya hicbir sey yollamaz (durum, saat, surum duyurusu, kanal).
//   Biter: kumanda yeniden baslayip ilk nabzini yollayinca (komuttan en az 20 sn sonra), "QUIET 0" ile,
//   koruma acilinca ya da en gec 10 dk sonra. Buluta "quiet" / "quietEnd" olayi yazilir.
// (v18 notu:) Wi-Fi'dan kendini gunceller; kumandaya Wi-Fi guncellemesi verir; ikinci ag (telefon paylasimi)
// WAVEX Panel v18 = v17 + SAHAYA HAZIRLIK (9 Aralik):
//   1) WI-FI'DAN GUNCELLEME: Wi-Fi'a bagliyken yarim saatte bir GitHub'daki surum listesine bakar. Panel icin yeni
//      surum varsa ve KORUMA KAPALIYSA kendini indirip kurar (telefon gerekmez). Kumanda icin yeni surum varsa bunu
//      10 sn'de bir kumandaya duyurur (T_FWV); kumanda (C6 v46+) isterse Wi-Fi bilgisini verir (T_WREQ -> T_WCFG),
//      kumanda kendini Wi-Fi'dan gunceller.
//   2) IKI AG: ev modemi + telefon internet paylasimi (sahada). Uygulamadan "WIFI2 <ad>\t<sifre>".
//   3) KANAL DUYURUSU: panel modemin kanalina gecmeden once kumandaya yeni kanali 4 kez duyurur (T_CHG); kumanda
//      (v46+) aninda gecer, aramaya gerek kalmaz. Wi-Fi kopunca panel kanal DEGISTIRMEZ.
//   4) BAGLANTI: once kisa bir tarama (~1,5 sn) yapar, bilinen ag varsa dogrudan o kanala baglanir. Ag yoksa
//      baglanmaya ugrasmaz (eskiden 20 sn kanal atlayip kumandayi dusuruyordu). Kopunca 1 dk'da bir, 10 dk sonra
//      3 dk'da bir tarar.
//   5) Buluta ek olaylar: wifi(kanal), wifiLost, upd(surum), updFail, heap (bos bellek, 10 dk'da bir).
// (v17 notu:) Wi-Fi ile buluta kayit (dakikada bir durum + olaylar); kumanda C6 v45 ile birlikte
// WAVEX Panel v17 = v16 + BULUT KAYDI (gelistirme icin; urunde ayni kod GSM ile calisacak):
//   - Uygulamadan (Ayarlar > Wi-Fi ve kayit) ev Wi-Fi adi/sifresi ve ThingSpeak yazma anahtari girilir, panel hafizasina
//     yazilir (GitHub'a/koda HICBIR sifre yazilmaz). Bluetooth komutlari: "WIFI <ad>\t<sifre>", "TSKEY <anahtar>", "WIFIOFF".
//   - Panel Wi-Fi'a baglaninca modemin kanalina gecer; ESP-NOW kumandayla o kanalda konusur. Kumanda C6 v45+ kanali kendisi
//     bulur (eski kumanda/eski surum 1. kanalda kalir -> Wi-Fi acmadan ONCE kumanda v45'e guncellenmeli).
//   - Baglanamazsa 20 sn sonra vazgecer, telsiz 1. kanala doner, 10 dk sonra yeniden dener (arada kanal atlamaz).
//   - Dakikada bir ThingSpeak'e: 1 koruma, 2 isin alim %, 3 hiza, 4 kumanda bagli, 5 kumanda sinyal dBm, 6 kumanda pil %,
//     7 kumanda pil mV, 8 kumanda nabiz kaybi (dakikadaki kacirilan nabiz). "status" alaninda son olaylar.
//     Alarmda hemen (en az 16 sn arayla). Gonderim ayri gorevde: isin olcumu ve alarm hic beklemez.
//   - Kumanda nabzinda (v45+) pil mV'si gelir (b alani); nabiz sira numarasindan kacirilan nabiz sayilir.
// (v16 notu:) Gereksiz "kumanda baglantisi koptu" kayitlari kalkti
// WAVEX Panel v16 = v15 + kumanda kopma esigi 10 sn -> 20 sn (KUMANDA_LOST_MS).
//   9 Aralik: kumanda panelin dibindeyken (-21 dBm) uygulama Gecmis'inde 3 saatte ~10 kez "Kumanda baglantisi koptu"
//   + ayni dakikada "yeniden baglandi" goruldu; kumandanin kendi Gecmis'inde hicbir kopma yoktu. Kumanda 3 sn'de bir
//   nabiz yollar; 10 sn = yalniz 3 nabiz kacirmak (telsiz/Bluetooth paylasiminda olagan). 20 sn = 6 nabiz.
//   Bu kayit yalniz bilgi icindir, alarm ya da sirene etkisi yok.
// (v15 notu:) Guncellemeden sonra saat kaybolmaz
// WAVEX Panel v15 = v14 + telefondan guncellemeyle yeniden baslarken saat kaydedilir, acilista kaldigi yerden devam
//   eder (eskiden telefon yeniden baglanana kadar saat yoktu, kumanda da saat alamiyordu).
// (v14 notu:) Kumanda baglantisi uzun menzil (LR) moduna gecti
// WAVEX Panel v14 = v13 + ESP-NOW uzun menzil (LR, 250 kbps): kumanda ile daha uzak mesafede baglanti.
//   Kumandalar da LR'ye gecmeli (Kumanda C6 v40, eski kumanda v33); once kumandalar guncellenir, sonra panel.
// (v13 notu:) Gercek saat: telefondan alinir, dakikada bir kumandaya yayinlanir
// WAVEX Panel v13 = v12 + GERCEK SAAT: telefon uygulamasi baglaninca saati (UTC) ve saat dilimini gonderir
//   ("TIME <epoch> <dk>" OTA kontrol karakteristigine). Panel saati tutar ve dakikada bir ESP-NOW ile yayinlar
//   (T_TIME: epoch a,b,id alanlarinda; T_TZ: saat dilimi). Kumanda C6 v38+ bu saatle Gecmis'e gercek saat yazar.
// (v12 notu:) Koruma acikken mavi LED polis lambasi gibi cakar (3 hizli cakma + ara)
// WAVEX Panel v12 = v11 + KURULU iken LED: 3 hizli cakma (0,1 sn) + 0,5 sn ara, surekli tekrar.
//   (Karttaki kirmizi LED guc lambasidir, yazilimla kontrol edilemez; kirmizi+mavi duzen PCB'de.)
// WAVEX Panel v11 = v10 + guncelleme surerken durum mesajinda 64 biti: kumanda (v27+) baglanti kopunca bip calmaz,
//   "PANEL GUNCELLENIYOR" yazar.
// (v10 notu:) Yayin gucu ayari geri alindi (varsayilan 19.5 dBm)
// WAVEX Panel v8 = v7 + Bluetooth verici gucu en yuksek (+9 dBm, telefon baglantisi daha uzaktan) +
//   olay listesi (OLAYLAR) 500 bayti gecmez: sigmayan en eski kayitlar gonderilmez (eskiden liste yarim gelip bos gorunuyordu).
// WAVEX Panel v7 = v6 + arac plakasi panel hafizasinda (BLE PLAKA b6a10005, uygulama okur/yazar).
// WAVEX Panel v6 = v5 + isin darbeleri donanimla (RMT) uretilir, alici donanim zamanlayicisiyla okunur.
//   Telefon baglanirken / panel mesgulken olusan yanlis alarmlar icin. Eksik olcum penceresi karar vermez.
//   Nobet gucu: hizalamada olculen en zayif TAM kademeden bir ust kademe (eskiden hep tam guc K1).
//   Alarm olayina o anki alim yuzdesi (p) ve nobet kademesi (k) yazilir (teshis icin).
// WAVEX Panel v5 = v4 + susturma alarm bittikten sonra da calisir (sustur komutu kumandaya da iletilir),
//   alarm numarasi hafizada tutulur (yeniden baslayinca sifirlanmaz).
// (v4 aciklamasi:) WAVEX Panel v4 = v3 + ortak susturma + daha dogru hizalama olcumu
//   Alarm telefondan ("SILENCE") ya da kumandadan (T_SILENCE) susturulunca panel bunu herkese bildirir,
//   telefon ve kumanda birlikte susar. Koruma acik kalir; yeni bir kesilme yeni alarm olur.
//   Hizalama: kademe basina olcum 0,15 sn -> 0,30 sn (alici zayif kademede oturabilsin).
// (v3 aciklamasi:) WAVEX Panel v3 = v2 + telefondan kablosuz yazilim guncelleme (OTA, Bluetooth)
//   WAVEX Kumanda v19 ve WAVEX uygulamasi (web, Bluetooth) ile birlikte calisir.
//   Bu surum USB ile BIR KERE yuklenir; sonraki surumler telefondan yuklenir.
//   Koruma ACIKKEN guncelleme kabul edilmez.
//
// ONEMLI - Arduino IDE ayari (bir kere):
//   Araclar > Partition Scheme > "Minimal SPIFFS (1.9MB APP with OTA/190KB SPIFFS)"
//   (iki yazilim alani: biri calisirken digerine yeni surum yazilir.)
//
// Test paneli: ESP32 DevKit 30 pin.
//   Verici: D25 -> BC337 -> TSAL6100 (5 V, 2x10 Ohm). 38 kHz tasiyici, 500 us acik / 500 us kapali patlamalar.
//   Alici : TSSP4038 cikisi D13 (isik gorunce LOW).
//   Gunes : BPW34, VP (GPIO36).
//   LED   : kart uzerindeki mavi LED (GPIO2).
//
// Isleyis:
//   KORUMA KAPALI: isin her turda 5 guc kademesinde denenir (tur ~0,8 sn) -> HIZA 0..5
//                  (K1'den baslayarak arka arkaya TAM gecen kademe sayisi). Kumanda ve telefon canli gosterir.
//   KURMA: HIZA 0 ise reddedilir; 1-2 ise kurulur ama "HIZA ZAYIF" bildirilir; 3+ sorunsuz.
//   KORUMA ACIK  : isin tam guc (K1) ile izlenir; 200 ms'den uzun kesilirse ALARM.
//   Alarm, isin geri geldikten 10 sn sonra panelde biter; kumanda sofor susturana kadar calar.
//   Koruma durumu hafizaya yazilir: elektrik kesilip gelirse panel KORUMA ACIK olarak geri acilir.
//   Komutlar kumandadan (ESP-NOW) ya da telefondan (Bluetooth) gelebilir.
// Panel LED'i:
//   KAPALI: HIZA 3+ ise surekli, 1-2 ise yavas yanip soner, 0 ise soner | KURULU: 3 hizli cakma + ara | ALARM: hizli yanip soner
//
// ESP-NOW mesajlari (kanal 1, imzali):
//   STATUS (panel->kumanda): a = koruma (0/1), b = bit0 isin var, bit1 alarm, bit2-4 HIZA (0-5), id = alarm no
//   CMD    (kumanda->panel): a = 1 kur / 0 kapat, id = komut no
//   ACK    (panel->kumanda): a = 0 kapandi / 1 kuruldu / 2 kurulamadi (isin yok) / 3 kuruldu ama hiza zayif
//   HELLO  (kumanda->panel): a = kumanda pili %, her 3 sn
//
// Bluetooth (BLE) - uygulama ile ayni:
//   Servis b6a10001-5e7d-4a6f-9c2e-57415645584e, ad "WAVEX-Panel"
//   DURUM  b6a10002-... (read+notify) 16 bayt | OLAYLAR b6a10003-... (read) JSON | KOMUT b6a10004-... (write) "ARM"/"DISARM"
//   PLAKA  b6a10005-... (read+write) metin, en fazla 16 bayt, panel hafizasinda saklanir
// Seri ekran: 115200 baud.

#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <Preferences.h>

#define TX_PIN 25
#define RX_PIN 13
#define SUN_PIN 36
#define LED_PIN 2
#define CARRIER_HZ 38000
#define PWM_BITS 10

#if ESP_ARDUINO_VERSION_MAJOR < 3
#error "Panel v6: ESP32 Arduino 3.x gerekir (RMT ve zamanlayici)"
#endif
#include "soc/gpio_reg.h"

// ---- Telsiz (ESP-NOW) ----
#define MAGIC 0x57415658UL            // "WAVX"
const uint8_t CHANNEL = 1;
const uint8_t BCAST[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
const char* SECRET = "wavex-k1";

enum { T_STATUS = 1, T_CMD = 2, T_ACK = 3, T_HELLO = 4, T_SILENCE = 5, T_TIME = 6, T_TZ = 7,
       T_FWV = 8, T_WREQ = 9, T_WCFG = 10, T_CHG = 11 };   // v18

// v18: uzun mesaj (kumandaya Wi-Fi bilgisi). sig = imza(metin)
struct __attribute__((packed)) MsgL {
  uint32_t magic;
  uint8_t type;
  uint8_t len;
  char txt[100];
  uint16_t sig;
};

struct __attribute__((packed)) Msg {
  uint32_t magic;
  uint8_t type;
  uint8_t a;
  uint8_t b;
  uint16_t id;
  uint16_t sig;
};

// ---- Bluetooth ----
#define BLE_SVC "b6a10001-5e7d-4a6f-9c2e-57415645584e"
#define BLE_ST  "b6a10002-5e7d-4a6f-9c2e-57415645584e"
#define BLE_EV  "b6a10003-5e7d-4a6f-9c2e-57415645584e"
#define BLE_CMD "b6a10004-5e7d-4a6f-9c2e-57415645584e"
#define BLE_PL  "b6a10005-5e7d-4a6f-9c2e-57415645584e"

// ---- Isin ayarlari ----
const unsigned long BURST_US = 500;
const unsigned long GAP_US = 500;
const int NUM_LEVELS = 5;
const int LEVEL_DUTY[NUM_LEVELS] = {512, 205, 102, 51, 26};   // 10 bit: K1 %50 ... K5 %2,5
const unsigned long LVL_WIN_MS = 300;   // hizalama: kademe basina olcum suresi
const unsigned long LVL_SKIP_MS = 80;   // kademe degisince alicinin oturma suresi
const int FULL_MIN = 45;                // TAM esigi (tam alim ~%54)
const unsigned long WIN_MS = 100;       // nobet: olcum penceresi
const unsigned long SAMPLE_US = 73;     // alici okuma araligi (donanim zamanlayici)
const uint32_t MIN_WIN_SAMPLES = 700;   // 100 ms'de beklenen ~1370; daha azsa pencere gecersiz
const int OK_MIN = 25;                  // nobet: bu ve ustu isin VAR
const int CUT_MAX = 10;                 // nobet: bu ve alti isin KESIK
const int CUT_WINDOWS = 2;              // arka arkaya kesik pencere -> alarm (200 ms)
const unsigned long ALARM_HOLD_MS = 10000;

// ---- Zamanlama ----
const unsigned long STATUS_MS = 1000;
const unsigned long STATUS_ALARM_MS = 300;
const unsigned long BLE_MS = 1000;
const unsigned long REPORT_MS = 5000;
const unsigned long KUMANDA_LOST_MS = 20000;   // v16: 6 nabiz (kumanda 3 sn'de bir yollar)

// ---- Durum ----
bool armed = false;
bool beamOk = false;
bool alarmActive = false;
uint16_t alarmId = 0;
bool alarmSilenced = false;          // mevcut alarm susturuldu mu
unsigned long alarmEndAt = 0, armedAt = 0;
int cutCount = 0, lastPct = 0;
int hiza = 0;                      // 0-5
int lvlResult[NUM_LEVELS];
int lvlIdx = 0;                    // hizalama: su anki kademe
unsigned long lvlStart = 0;

int curDuty = 0;
int guardLvl = 0;                  // nobet kademesi (0 = K1)
unsigned long winStart = 0;
bool lvlSkipped = false;
unsigned long badWindows = 0;       // gecersiz (eksik) pencere sayaci
// Alici: donanim zamanlayici ile sayilir
volatile uint32_t isrSamples = 0, isrLow = 0;
portMUX_TYPE sampMux = portMUX_INITIALIZER_UNLOCKED;
hw_timer_t *sampTimer = nullptr;
void IRAM_ATTR onSample() {
  portENTER_CRITICAL_ISR(&sampMux);
  isrSamples++;
  if (!(REG_READ(GPIO_IN_REG) & (1UL << RX_PIN))) isrLow++;
  portEXIT_CRITICAL_ISR(&sampMux);
}
void takeSamples(uint32_t &n, uint32_t &lo) {
  portENTER_CRITICAL(&sampMux);
  n = isrSamples; lo = isrLow; isrSamples = 0; isrLow = 0;
  portEXIT_CRITICAL(&sampMux);
}
unsigned long lastStatus = 0, lastReport = 0, lastBle = 0;

uint16_t lastCmdId = 0;
uint8_t lastCmdResult = 0;
bool haveLastCmd = false;

// Kumanda nabzi
bool kLink = false;
unsigned long kLastHello = 0;
uint8_t kBat = 255;
int8_t kRssi = 0;
int kMv = 0;                         // v17: kumanda pil mV (0 = bilinmiyor)
uint16_t kSeqLast = 0;
bool kSeqValid = false;
volatile uint32_t kMissed = 0;       // v17: kacirilan nabiz (bulut gonderiminde sifirlanir)

// Telsizden gelenler (geri cagirmadan loop'a)
volatile bool cmdPending = false;
volatile uint8_t cmdTarget = 0;
volatile uint16_t cmdId = 0;
volatile bool silencePending = false;
volatile uint16_t silenceId = 0;
volatile bool helloPending = false;
volatile bool wreqPending = false;     // v18: kumanda Wi-Fi bilgisi istedi
volatile uint8_t helloBat = 255;
volatile uint8_t helloMvCode = 0;    // v17: kumanda pil mV = 2500 + 5*kod (0 = bilinmiyor)
volatile uint16_t helloSeqIn = 0;
volatile int helloRssi = 0;

Preferences prefs;

// v17: Wi-Fi / bulut ayarlari (Bluetooth'tan gelir, loop'ta hafizaya yazilir)
volatile int wifiCfgPending = 0;     // 1 WIFI, 2 TSKEY, 3 WIFIOFF, 4 WIFI2, 5 WIFINOW (v21)
String wifiCfgNew = "";
String wSsid = "", wPass = "", tsKey = "";
String wSsid2 = "", wPass2 = "";      // v18: ikinci ag (telefon paylasimi)
int curNet = 0;                       // bagli ag: 1 ev, 2 telefon
volatile uint16_t kumLatest = 0;      // GitHub'daki en yeni kumanda C6 surumu (0 = bilinmiyor)
volatile uint8_t wifiState = 0;      // 0 kapali/ayar yok, 1 baglaniyor, 2 bagli, 3 baglanamadi (bekliyor)
volatile int cloudLastCode = 0;      // son gonderimin HTTP cevabi (200 = tamam)

// Bluetooth'tan gelen komut
volatile int bleCmd = -1;          // -1 yok, 0 kapat, 1 kur, 2 sustur
volatile int quietReq = -1;        // v19: "QUIET <sn>" (0 = bitir)
unsigned long quietStart = 0, quietUntil = 0;   // v19: sessiz mod (0 = kapali)
bool quietOn() { return quietUntil != 0 && (long)(quietUntil - millis()) > 0 && !armed; }
void cloudAdd(const String &add, bool urgent);
bool bleConnected = false;
BLECharacteristic *chSt = nullptr, *chEv = nullptr, *chPl = nullptr;
String plate = "";
volatile bool platePending = false;
String plateNew = "";

// ---- Olay kaydi ----
const int EV_MAX = 20;
struct Ev { uint8_t t; unsigned long at; uint8_t p; uint8_t k; };
Ev evs[EV_MAX];
int evCount = 0;                   // kayitli olay (en fazla EV_MAX)
uint8_t evCounter = 0;             // her yeni olayda artar (uygulama yeniden okur)
const char* EV_NAME[] = {"boot", "arm", "disarm", "refuse", "alarm", "alarmEnd", "kLost", "kBack", "silence"};
enum { E_BOOT, E_ARM, E_DISARM, E_REFUSE, E_ALARM, E_ALARMEND, E_KLOST, E_KBACK, E_SILENCE };

// v17: buluta gidecek olaylar (gonderilince temizlenir)
String cloudEv = "";
SemaphoreHandle_t cloudMtx = nullptr;   // v17: olay metni (iki cekirdek)
volatile bool cloudUrgent = false;

void addEvent(uint8_t t) {
  {
    String add = String(EV_NAME[t]);
    if (t == E_ALARM) add += "(p" + String(lastPct) + ",K" + String(guardLvl + 1) + ")";
    if (cloudMtx) xSemaphoreTake(cloudMtx, portMAX_DELAY);
    if (cloudEv.length() < 200) { if (cloudEv.length()) cloudEv += " "; cloudEv += add; }
    if (t == E_ALARM || t == E_BOOT) cloudUrgent = true;
    if (cloudMtx) xSemaphoreGive(cloudMtx);
  }
  for (int i = EV_MAX - 1; i > 0; i--) evs[i] = evs[i - 1];
  evs[0].t = t;
  evs[0].at = millis();
  evs[0].p = (uint8_t)lastPct;
  evs[0].k = (uint8_t)(guardLvl + 1);
  if (evCount < EV_MAX) evCount++;
  evCounter++;
}

String eventsJson() {
  // En yeni kayit basta. Bluetooth tek okumada en fazla 512 bayt tasir:
  // liste 500 bayti gececekse sigmayan en eski kayitlar eklenmez.
  const unsigned int MAX_LEN = 500;
  String s = "[";
  unsigned long now = millis();
  for (int i = 0; i < evCount; i++) {
    String e = "{\"t\":\"";
    e += EV_NAME[evs[i].t];
    e += "\",\"age\":";
    e += String((now - evs[i].at) / 1000);
    if (evs[i].t == E_ALARM) { e += ",\"p\":"; e += evs[i].p; e += ",\"k\":"; e += evs[i].k; }
    e += "}";
    if (s.length() + e.length() + 2 > MAX_LEN) break;
    if (i) s += ",";
    s += e;
  }
  s += "]";
  return s;
}

// ---- Imza ----
uint16_t sigOf(uint8_t type, uint8_t a, uint8_t b, uint16_t id) {
  char t[48];
  snprintf(t, sizeof(t), "%u,%u,%u,%u,%s", type, a, b, id, SECRET);
  uint32_t h = 2166136261u;
  for (int i = 0; t[i]; i++) {
    h ^= (uint8_t)t[i];
    h *= 16777619u;
  }
  return (uint16_t)(h & 0xFFFF);
}

void sendMsg(uint8_t type, uint8_t a, uint8_t b, uint16_t id) {
  Msg m;
  m.magic = MAGIC;
  m.type = type;
  m.a = a;
  m.b = b;
  m.id = id;
  m.sig = sigOf(type, a, b, id);
  if (quietOn()) return;   // v19: kumanda telefondan guncelleniyor
  esp_now_send(BCAST, (const uint8_t *)&m, sizeof(m));
}

extern bool otaActive;
extern volatile bool wifiUpdating;

void sendStatus() {
  uint8_t flags = (beamOk ? 1 : 0) | (alarmActive ? 2 : 0) | ((hiza & 7) << 2) | ((alarmId && alarmSilenced) ? 32 : 0) |
                  ((otaActive || wifiUpdating) ? 64 : 0);
  sendMsg(T_STATUS, armed ? 1 : 0, flags, alarmId);
  lastStatus = millis();
}

void storeMsg(const uint8_t *data, int len, int rssi) {
  if (len != (int)sizeof(Msg)) return;
  Msg m;
  memcpy(&m, data, sizeof(Msg));
  if (m.magic != MAGIC) return;
  if (m.sig != sigOf(m.type, m.a, m.b, m.id)) return;
  if (m.type == T_CMD) {
    cmdTarget = m.a;
    cmdId = m.id;
    cmdPending = true;
  } else if (m.type == T_SILENCE) {
    silenceId = m.id;
    silencePending = true;
  } else if (m.type == T_WREQ) {
    wreqPending = true;
  } else if (m.type == T_HELLO) {
    helloBat = m.a;
    helloMvCode = m.b;
    helloSeqIn = m.id;
    helloRssi = rssi;
    helloPending = true;
  }
}

#if ESP_ARDUINO_VERSION_MAJOR >= 3
void onRecv(const esp_now_recv_info_t *info, const uint8_t *data, int len) { storeMsg(data, len, info->rx_ctrl->rssi); }
#else
void onRecv(const uint8_t *mac, const uint8_t *data, int len) { storeMsg(data, len, 0); }
#endif

// ---- Bluetooth geri cagirmalari ----
class SrvCb : public BLEServerCallbacks {
  void onConnect(BLEServer *s) { bleConnected = true; Serial.println("Telefon baglandi"); }
  void onDisconnect(BLEServer *s) {
    bleConnected = false;
    Serial.println("Telefon ayrildi");
    BLEDevice::startAdvertising();
  }
};

class CmdCb : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *c) {
    auto v = c->getValue();
    String s = String(v.c_str());
    s.trim();
    if (s == "ARM") bleCmd = 1;
    else if (s == "DISARM") bleCmd = 0;
    else if (s == "SILENCE") bleCmd = 2;
    else if (s.startsWith("WIFI ")) { wifiCfgNew = s.substring(5); wifiCfgPending = 1; }
    else if (s.startsWith("TSKEY ")) { wifiCfgNew = s.substring(6); wifiCfgPending = 2; }
    else if (s.startsWith("WIFI2 ")) { wifiCfgNew = s.substring(6); wifiCfgPending = 4; }
    else if (s == "WIFIOFF") { wifiCfgPending = 3; }
    else if (s == "WIFINOW") { wifiCfgPending = 5; }   // v21: kayitli aglari hemen ara
    else if (s.startsWith("QUIET ")) { quietReq = s.substring(6).toInt(); }   // v19
    else if (s.startsWith("KUMVER ")) { int v = s.substring(7).toInt(); if (v > 0 && v < 1000) kumLatest = (uint16_t)v; }   // v20
  }
};

class PlCb : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *c) {
    auto v = c->getValue();
    String s = String(v.c_str());
    s.trim();
    if (s.length() > 16) s = s.substring(0, 16);
    plateNew = s;
    platePending = true;   // hafizaya yazma loop() icinde yapilir
  }
};

class EvCb : public BLECharacteristicCallbacks {
  void onRead(BLECharacteristic *c) {
    String j = eventsJson();
    c->setValue((uint8_t *)j.c_str(), j.length());
  }
};

void fillBleStatus(uint8_t *b) {
  uint32_t age = armed ? (millis() - armedAt) / 1000 : 0;
  b[0] = 1;
  b[1] = (armed ? 1 : 0) | (alarmActive ? 2 : 0) | (kLink ? 4 : 0) | ((alarmId && alarmSilenced) ? 8 : 0);
  b[2] = 1;                              // test panelinde 1 isin
  b[3] = (uint8_t)hiza;
  b[4] = (uint8_t)(wifiState | ((cloudLastCode == 200) ? 0x10 : 0) | (tsKey.length() ? 0x20 : 0));   // v17
  b[5] = beamOk ? 1 : 0;
  b[6] = alarmId & 0xFF;
  b[7] = alarmId >> 8;
  b[8] = age & 0xFF;
  b[9] = (age >> 8) & 0xFF;
  b[10] = (age >> 16) & 0xFF;
  b[11] = (age >> 24) & 0xFF;
  b[12] = 255;                           // panel pili olculmuyor (powerbank)
  b[13] = kLink ? kBat : 255;
  b[14] = kLink ? (uint8_t)kRssi : 0;
  b[15] = evCounter;
}

void bleUpdate(bool notify) {
  if (!chSt) return;
  uint8_t b[16];
  fillBleStatus(b);
  chSt->setValue(b, 16);
  if (notify && bleConnected) chSt->notify();
  lastBle = millis();
}

void setupBle() {
  BLEDevice::init("WAVEX-Panel");
  // Bluetooth verici gucu en yuksek (+9 dBm): yayin, tarama ve baglanti
  BLEDevice::setPower(ESP_PWR_LVL_P9, ESP_BLE_PWR_TYPE_DEFAULT);
  BLEDevice::setPower(ESP_PWR_LVL_P9, ESP_BLE_PWR_TYPE_ADV);
  BLEDevice::setPower(ESP_PWR_LVL_P9, ESP_BLE_PWR_TYPE_SCAN);
  BLEDevice::setMTU(517);
  BLEServer *srv = BLEDevice::createServer();
  srv->setCallbacks(new SrvCb());
  BLEService *svc = srv->createService(BLE_SVC);
  chSt = svc->createCharacteristic(BLE_ST, BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_NOTIFY);
  chSt->addDescriptor(new BLE2902());
  chEv = svc->createCharacteristic(BLE_EV, BLECharacteristic::PROPERTY_READ);
  chEv->setCallbacks(new EvCb());
  BLECharacteristic *chCmd = svc->createCharacteristic(BLE_CMD, BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_WRITE_NR);
  chCmd->setCallbacks(new CmdCb());
  chPl = svc->createCharacteristic(BLE_PL, BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE);
  chPl->setCallbacks(new PlCb());
  svc->start();
  setupOtaService(srv);
  BLEAdvertising *adv = BLEDevice::getAdvertising();
  adv->addServiceUUID(BLE_SVC);
  adv->setScanResponse(true);
  BLEDevice::startAdvertising();
  bleUpdate(false);
}

const char *FW_NAME = "panel";
const int FW_VER = 21;

// ---- Gercek saat (v13) ----
#include <sys/time.h>
volatile bool timeReq = false;
volatile uint32_t timeReqEpoch = 0;
volatile int timeReqTz = 180;
bool timeOk = false;
int tzMin = 180;                    // Turkiye UTC+3
unsigned long lastTimeSend = 0;
const unsigned long TIME_SEND_MS = 60000;

void sendTime() {
  if (!timeOk) return;
  uint32_t ep = (uint32_t)time(nullptr);
  sendMsg(T_TIME, (ep >> 24) & 0xFF, (ep >> 16) & 0xFF, ep & 0xFFFF);
  sendMsg(T_TZ, 0, 0, (uint16_t)(tzMin + 1000));
  lastTimeSend = millis();
}

void handleTime() {
  if (timeReq) {
    timeReq = false;
    if (timeReqEpoch > 1700000000UL) {
      struct timeval tv = {(time_t)timeReqEpoch, 0};
      settimeofday(&tv, nullptr);
      timeOk = true;
      if (timeReqTz >= -720 && timeReqTz <= 840) tzMin = timeReqTz;
      Serial.printf("Saat telefondan alindi: %lu (dilim %+d dk)\n", (unsigned long)timeReqEpoch, tzMin);
      sendTime();
    }
  }
  if (timeOk && millis() - lastTimeSend >= TIME_SEND_MS) sendTime();
}
bool otaBlocked() { return armed; }

// ================= KABLOSUZ GUNCELLEME (OTA, Bluetooth) =================
// Telefon uygulamasi yeni yazilimi Bluetooth ile gonderir; cihaz yazar ve yeniden baslar.
// Servis  b6a10010-5e7d-4a6f-9c2e-57415645584e
//   KONTROL b6a10011-... (write + notify): "INFO" -> "INFO <ad> <surum> <mtu>"
//                                           "BEGIN <bayt>" -> "OK" | "ERR <neden>"
//                                           "END" -> "DONE" (sonra yeniden baslar) | "ERR <neden>"
//                                           "ABORT" -> "ABORTED"
//                                           ilerleme: "ACK <yazilan bayt>" (her 4096 baytta bir ve sonda)
//   VERI    b6a10012-... (write / write without response): yazilim parcalari
// Guncelleme yarida kalirsa eski yazilim calismaya devam eder (iki yazilim alani).
#include <Update.h>
#define OTA_SVC  "b6a10010-5e7d-4a6f-9c2e-57415645584e"
#define OTA_CTRL "b6a10011-5e7d-4a6f-9c2e-57415645584e"
#define OTA_DATA "b6a10012-5e7d-4a6f-9c2e-57415645584e"

BLEServer *otaServer = nullptr;
BLECharacteristic *otaCtrl = nullptr;
volatile int otaReq = 0;            // 1 BEGIN, 2 END, 3 ABORT, 4 INFO
volatile uint32_t otaReqSize = 0;
bool otaActive = false;
volatile bool wifiUpdating = false;   // v18: Wi-Fi'dan kendini guncelliyor (Bluetooth OTA'dan ayri)
uint32_t otaSize = 0, otaWritten = 0, otaLastAck = 0;
unsigned long otaLastData = 0;

const int OTA_BUF = 16384;
uint8_t otaBuf[OTA_BUF];
volatile int obHead = 0, obTail = 0;
volatile bool obOverflow = false;
portMUX_TYPE obMux = portMUX_INITIALIZER_UNLOCKED;

void otaNotify(const String &s) {
  if (!otaCtrl) return;
  otaCtrl->setValue((uint8_t *)s.c_str(), s.length());
  otaCtrl->notify();
}

class OtaCtrlCb : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *c) {
    auto v = c->getValue();
    String s = String(v.c_str());
    s.trim();
    if (s == "INFO") otaReq = 4;
    else if (s.startsWith("TIME ")) {          // "TIME <epoch UTC> <saat dilimi dk>"
      int sp = s.indexOf(' ', 5);
      timeReqEpoch = (uint32_t)strtoul(s.substring(5, sp > 0 ? sp : s.length()).c_str(), nullptr, 10);
      timeReqTz = (sp > 0) ? s.substring(sp + 1).toInt() : 180;
      timeReq = true;
    }
    else if (s.startsWith("BEGIN ")) { otaReqSize = (uint32_t)s.substring(6).toInt(); otaReq = 1; }
    else if (s == "END") otaReq = 2;
    else if (s == "ABORT") otaReq = 3;
  }
};

class OtaDataCb : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *c) {
    auto v = c->getValue();
    const uint8_t *d = (const uint8_t *)v.c_str();
    int n = v.length();
    portENTER_CRITICAL(&obMux);
    for (int i = 0; i < n; i++) {
      int nx = (obHead + 1) % OTA_BUF;
      if (nx == obTail) { obOverflow = true; break; }
      otaBuf[obHead] = d[i];
      obHead = nx;
    }
    portEXIT_CRITICAL(&obMux);
    otaLastData = millis();
  }
};

void setupOtaService(BLEServer *srv) {
  otaServer = srv;
  BLEService *svc = srv->createService(OTA_SVC);
  otaCtrl = svc->createCharacteristic(OTA_CTRL, BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_NOTIFY);
  otaCtrl->addDescriptor(new BLE2902());
  otaCtrl->setCallbacks(new OtaCtrlCb());
  BLECharacteristic *dat = svc->createCharacteristic(OTA_DATA, BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_WRITE_NR);
  dat->setCallbacks(new OtaDataCb());
  svc->start();
  BLEDevice::getAdvertising()->addServiceUUID(OTA_SVC);
}

void otaStop(const char *why) {
  if (otaActive) Update.abort();
  otaActive = false;
  Serial.printf("Guncelleme durdu: %s\n", why);
}

int otaPercent() { return otaSize ? (int)((uint64_t)otaWritten * 100 / otaSize) : 0; }

void handleOta() {
  if (otaReq == 4) {
    otaReq = 0;
    uint16_t mtu = 23;
    if (otaServer) mtu = otaServer->getPeerMTU(otaServer->getConnId());
    otaNotify(String("INFO ") + FW_NAME + " " + FW_VER + " " + mtu);
  }
  if (otaReq == 1) {
    otaReq = 0;
    if (otaBlocked()) {
      otaNotify("ERR korumaacik");
    } else {
      if (otaActive) Update.abort();
      portENTER_CRITICAL(&obMux);
      obHead = obTail = 0;
      obOverflow = false;
      portEXIT_CRITICAL(&obMux);
      otaSize = otaReqSize;
      otaWritten = 0;
      otaLastAck = 0;
      if (otaSize > 0 && Update.begin(otaSize)) {
        otaActive = true;
        otaLastData = millis();
        Serial.printf("Guncelleme basladi: %lu bayt\n", (unsigned long)otaSize);
        otaNotify("OK");
      } else {
        otaNotify("ERR yer");
      }
    }
  }
  if (otaReq == 3) {
    otaReq = 0;
    otaStop("iptal");
    otaNotify("ABORTED");
  }
  if (!otaActive) return;

  if (obOverflow) {
    otaStop("tampon tasti");
    otaNotify("ERR tampon");
    return;
  }

  // tampondaki veriyi flasha yaz
  uint8_t tmp[1024];
  int n = 0;
  portENTER_CRITICAL(&obMux);
  while (obTail != obHead && n < (int)sizeof(tmp)) {
    tmp[n++] = otaBuf[obTail];
    obTail = (obTail + 1) % OTA_BUF;
  }
  portEXIT_CRITICAL(&obMux);
  if (n > 0) {
    if (Update.write(tmp, n) != (size_t)n) {
      otaStop("yazma hatasi");
      otaNotify("ERR yazma");
      return;
    }
    otaWritten += n;
    if (otaWritten - otaLastAck >= 4096 || otaWritten >= otaSize) {
      otaLastAck = otaWritten;
      otaNotify(String("ACK ") + otaWritten);
    }
  }

  if (otaReq == 2 && obTail == obHead) {
    otaReq = 0;
    if (otaWritten == otaSize && Update.end(true)) {
      Serial.println("Guncelleme tamam, yeniden basliyor");
      otaNotify("DONE");
      if (timeOk) { prefs.putULong("ep", (uint32_t)time(nullptr)); prefs.putInt("tz", tzMin); }   // v15: saat korunur
      delay(800);
      ESP.restart();
    } else {
      otaStop("dogrulama hatasi");
      otaNotify("ERR dogrulama");
    }
  }

  if (millis() - otaLastData > 30000) {
    otaStop("zaman asimi");
  }
}
// ================= OTA SONU =================

// ---- Isin ----
// Isin darbeleri: RMT donanimi 500 us acik / 500 us kapali 38 kHz paketleri kendi kendine tekrarlar.
// Ana dongu ne kadar mesgul olursa olsun (Bluetooth, hafiza yazma) darbe zamanlamasi bozulmaz.
rmt_data_t burstSym[1];
rmt_data_t offSym[1];
void carrierDuty(int duty) {   // 10 bit (0-1023); 0 = isik kapali
  curDuty = duty;
  if (duty <= 0) { rmtWriteLooping(TX_PIN, offSym, 1); return; }
  rmtSetCarrier(TX_PIN, true, false, CARRIER_HZ, duty / 1024.0f);
  rmtWriteLooping(TX_PIN, burstSym, 1);
}

int readSunMv() {
  long sum = 0;
  for (int i = 0; i < 16; i++) sum += analogReadMilliVolts(SUN_PIN);
  return (int)(sum / 16);
}

void startAlarm() {
  alarmId++;
  if (alarmId == 0) alarmId = 1;
  prefs.putUShort("alarmId", alarmId);
  alarmActive = true;
  alarmSilenced = false;
  alarmEndAt = millis() + ALARM_HOLD_MS;
  addEvent(E_ALARM);
  Serial.printf(">>> ALARM #%u: isin kesildi (alim %%%d, nobet K%d)\n", alarmId, lastPct, guardLvl + 1);
  sendStatus();
  bleUpdate(true);
}

void setDuty(int d) {
  if (d != curDuty) carrierDuty(d);
}

void startAlignRound() {
  lvlIdx = 0;
  lvlStart = millis();
  lvlSkipped = false;
  setDuty(LEVEL_DUTY[0]);
}

// Koruma kapali: 5 kademe sirayla olculur
void handleAlign() {
  unsigned long el = millis() - lvlStart;
  uint32_t n, lo;
  if (!lvlSkipped) {
    if (el < LVL_SKIP_MS) return;
    takeSamples(n, lo);          // oturma suresindeki okumalari at
    lvlSkipped = true;
    return;
  }
  if (el < LVL_WIN_MS) return;

  takeSamples(n, lo);
  lvlResult[lvlIdx] = n ? (int)((lo * 100UL) / n) : 0;
  lvlIdx++;
  if (lvlIdx < NUM_LEVELS) {
    lvlStart = millis();
    lvlSkipped = false;
    setDuty(LEVEL_DUTY[lvlIdx]);
    return;
  }
  // tur bitti
  int run = 0;
  while (run < NUM_LEVELS && lvlResult[run] >= FULL_MIN) run++;
  int oldH = hiza;
  bool oldOk = beamOk;
  hiza = run;
  lastPct = lvlResult[0];
  beamOk = (hiza >= 1);
  if (oldH != hiza || oldOk != beamOk) {
    sendStatus();
    bleUpdate(true);
  }
  startAlignRound();
}

// Koruma acik: tam guc, kesilme izleme
void handleGuard() {
  if (millis() - winStart < WIN_MS) return;
  unsigned long span = millis() - winStart;
  winStart = millis();
  uint32_t n, lo;
  takeSamples(n, lo);
  // Pencere eksik olculduyse (panel mesgul kaldi, sure uzadi) karar verme
  uint32_t expect = (uint32_t)(span * 1000UL / SAMPLE_US);
  if (n < MIN_WIN_SAMPLES || span > 2 * WIN_MS || n < expect / 2) {
    badWindows++;
    return;
  }
  int pct = (int)((lo * 100UL) / n);
  lastPct = pct;

  bool wasOk = beamOk;
  if (pct >= OK_MIN) beamOk = true;
  else if (pct <= CUT_MAX) beamOk = false;

  if (beamOk) cutCount = 0;
  else cutCount++;

  if (wasOk != beamOk) {
    Serial.printf("Isin %s (alim %%%d)\n", beamOk ? "GELDI" : "KESILDI", pct);
    sendStatus();
    bleUpdate(true);
  }

  if (!beamOk && cutCount >= CUT_WINDOWS) {
    if (!alarmActive) startAlarm();
    alarmEndAt = millis() + ALARM_HOLD_MS;
  }

  if (alarmActive && beamOk && millis() > alarmEndAt) {
    alarmActive = false;
    addEvent(E_ALARMEND);
    Serial.printf("Alarm #%u bitti (isin geri geldi)\n", alarmId);
    sendStatus();
    bleUpdate(true);
  }
}

// result: 0 kapandi, 1 kuruldu, 2 kurulamadi, 3 kuruldu (hiza zayif)
uint8_t applyCommand(uint8_t target, const char* from) {
  uint8_t result;
  if (target == 1) {
    if (armed) {
      result = 1;
    } else if (hiza >= 1) {
      armed = true;
      armedAt = millis();
      cutCount = 0;
      // Nobet gucu: en zayif TAM kademeden bir ust kademe (hiza 5 -> K4, hiza 4 -> K3 ... hiza 1-2 -> K1)
      guardLvl = hiza >= 2 ? hiza - 2 : 0;
      setDuty(LEVEL_DUTY[guardLvl]);
      delay(LVL_SKIP_MS);
      { uint32_t n, lo; takeSamples(n, lo); }
      winStart = millis();
      beamOk = true;
      result = (hiza >= 3) ? 1 : 3;
      addEvent(E_ARM);
      Serial.printf("KORUMA ACIK (%s)%s, nobet kademesi K%d\n", from, result == 3 ? " - HIZA ZAYIF" : "", guardLvl + 1);
    } else {
      result = 2;
      addEvent(E_REFUSE);
      Serial.printf("KURMA REDDEDILDI (%s): isin gorulmuyor\n", from);
    }
  } else {
    if (armed) addEvent(E_DISARM);
    armed = false;
    alarmActive = false;
    result = 0;
    startAlignRound();
    Serial.printf("KORUMA KAPALI (%s)\n", from);
  }
  prefs.putBool("armed", armed);
  sendStatus();
  bleUpdate(true);
  return result;
}

// Susturma: alarm bitmis olsa bile son alarm icin gecerli; kumandaya da dogrudan iletilir
void silenceAlarm(uint16_t id, const char* from) {
  if (alarmId == 0 || id != alarmId) return;
  if (!alarmSilenced) {
    alarmSilenced = true;
    addEvent(E_SILENCE);
    Serial.printf("Alarm #%u susturuldu (%s)\n", alarmId, from);
  }
  for (int i = 0; i < 3; i++) { sendMsg(T_SILENCE, 0, 0, alarmId); delay(15); }
  sendStatus();
  bleUpdate(true);
}

void handleCommand() {
  if (cmdPending) {
    noInterrupts();
    uint8_t target = cmdTarget;
    uint16_t id = cmdId;
    cmdPending = false;
    interrupts();
    if (haveLastCmd && id == lastCmdId) {
      sendMsg(T_ACK, lastCmdResult, 0, id);   // tekrar gelen komut: ayni cevap
    } else {
      uint8_t r = applyCommand(target, "kumanda");
      lastCmdId = id;
      lastCmdResult = r;
      haveLastCmd = true;
      sendMsg(T_ACK, r, 0, id);
    }
  }
  if (quietReq >= 0) {   // v19
    int q = quietReq;
    quietReq = -1;
    if (q > 0 && !armed) {
      quietStart = millis();
      quietUntil = quietStart + (unsigned long)min(q, 600) * 1000UL;
      if (quietUntil == 0) quietUntil = 1;
      Serial.printf("SESSIZ: kumanda guncelleniyor, %d sn panel telsizi susar\n", min(q, 600));
      cloudAdd("quiet", false);
    } else if (q == 0 && quietUntil) {
      quietUntil = 0;
      cloudAdd("quietEnd", false);
    }
  }
  if (quietUntil && !quietOn()) { quietUntil = 0; cloudAdd("quietEnd", false); }
  if (bleCmd >= 0) {
    int c = bleCmd;
    bleCmd = -1;
    if (c == 2) silenceAlarm(alarmId, "telefon");
    else applyCommand((uint8_t)c, "telefon");
  }
  if (silencePending) {
    noInterrupts();
    uint16_t id = silenceId;
    silencePending = false;
    interrupts();
    silenceAlarm(id, "kumanda");
  }
}

void handleKumanda() {
  if (helloPending) {
    noInterrupts();
    uint8_t b = helloBat;
    int r = helloRssi;
    helloPending = false;
    interrupts();
    kBat = b;
    kRssi = (int8_t)r;
    kLastHello = millis();
    if (quietUntil && millis() - quietStart > 20000UL) {   // v19: kumanda yeniden basladi, sessiz mod biter
      quietUntil = 0;
      cloudAdd("quietEnd", false);
      Serial.println("SESSIZ: kumanda nabzi geldi, panel telsizi yeniden acik");
    }
    noInterrupts();
    uint8_t mvc = helloMvCode;
    uint16_t sq = helloSeqIn;
    interrupts();
    kMv = mvc ? 2500 + 5 * (int)mvc : 0;
    if (kSeqValid) {
      uint16_t gap = (uint16_t)(sq - kSeqLast);
      if (gap > 1 && gap < 200) kMissed += gap - 1;   // 200'den buyuk = kumanda yeniden basladi
    }
    kSeqLast = sq;
    kSeqValid = true;
    if (!kLink) {
      kLink = true;
      addEvent(E_KBACK);
      Serial.printf("Kumanda bagli (pil %%%u, sinyal %d dBm)\n", b, r);
      bleUpdate(true);
    }
  }
  if (kLink && millis() - kLastHello > KUMANDA_LOST_MS) {
    kLink = false;
    addEvent(E_KLOST);
    Serial.println("Kumanda baglantisi koptu");
    bleUpdate(true);
  }
}

void handleLed() {
  if (otaActive || wifiUpdating) { digitalWrite(LED_PIN, (millis() % 100) < 50 ? HIGH : LOW); return; }
  if (alarmActive) digitalWrite(LED_PIN, (millis() % 200) < 100 ? HIGH : LOW);
  else if (armed) {
    // Polis lambasi ritmi: 3 x (0,1 sn yanik + 0,1 sn sonuk) + 0,5 sn ara = 1,1 sn tur
    unsigned long t = millis() % 1100;
    digitalWrite(LED_PIN, (t < 600 && (t % 200) < 100) ? HIGH : LOW);
  }
  else if (hiza >= 3) digitalWrite(LED_PIN, HIGH);
  else if (hiza >= 1) digitalWrite(LED_PIN, (millis() % 1000) < 500 ? HIGH : LOW);
  else digitalWrite(LED_PIN, LOW);
}

// ---- ESP-NOW uzun menzil (LR) modu (v14) ----
// Espressif'in uzun menzil modu: mesajlar 250 kbps ile, daha saglam gonderilir (menzil artar).
// Alici hem LR hem normal mesaji alir (11b/g/n + LR), gonderim LR ile.
#include "esp_idf_version.h"
void radioLongRange() {
  esp_wifi_set_protocol(WIFI_IF_STA, WIFI_PROTOCOL_11B | WIFI_PROTOCOL_11G | WIFI_PROTOCOL_11N | WIFI_PROTOCOL_LR);
}

void peerLongRange() {
#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 3, 0)
  esp_now_rate_config_t rc = {};
  rc.phymode = WIFI_PHY_MODE_LR;
  rc.rate = WIFI_PHY_RATE_LORA_250K;
  rc.ersu = false;
  rc.dcm = false;
  esp_err_t e = esp_now_set_peer_rate_config(BCAST, &rc);
#else
  esp_err_t e = esp_wifi_config_espnow_rate(WIFI_IF_STA, WIFI_PHY_RATE_LORA_250K);
#endif
  Serial.printf("ESP-NOW uzun menzil (LR 250 kbps): %s\n", e == ESP_OK ? "acik" : "HATA");
}

// ================= v17/v18: WI-FI + BULUT KAYDI + WI-FI'DAN GUNCELLEME =================
#include <HTTPClient.h>
#include <HTTPUpdate.h>
#include <WiFiClientSecure.h>
const unsigned long CLOUD_MS = 60000;         // dakikada bir durum
const unsigned long CLOUD_MIN_MS = 16000;     // ThingSpeak ucretsiz: en az 15 sn ara
const unsigned long FW_CHECK_MS = 1800000;    // yarim saatte bir surum kontrolu
const char *FW_BASE = "https://wavextrucks.github.io/wavex/";
volatile bool wifiRestart = false;

uint16_t sigTxt(const char *t, int n) {
  uint32_t h = 2166136261u;
  for (int i = 0; i < n; i++) { h ^= (uint8_t)t[i]; h *= 16777619u; }
  for (int i = 0; SECRET[i]; i++) { h ^= (uint8_t)SECRET[i]; h *= 16777619u; }
  return (uint16_t)(h & 0xFFFF);
}

void cloudAdd(const String &add, bool urgent) {
  if (cloudMtx) xSemaphoreTake(cloudMtx, portMAX_DELAY);
  if (cloudEv.length() < 200) { if (cloudEv.length()) cloudEv += " "; cloudEv += add; }
  if (urgent) cloudUrgent = true;
  if (cloudMtx) xSemaphoreGive(cloudMtx);
}

void handleWifiCfg() {
  if (!wifiCfgPending) return;
  int k = wifiCfgPending;
  String v = wifiCfgNew;
  wifiCfgPending = 0;
  if (k == 1 || k == 4) {
    int tab = v.indexOf('\t');
    String ss = tab >= 0 ? v.substring(0, tab) : v;
    String pw = tab >= 0 ? v.substring(tab + 1) : "";
    if (k == 1) { wSsid = ss; wPass = pw; prefs.putString("wssid", wSsid); prefs.putString("wpass", wPass); }
    else { wSsid2 = ss; wPass2 = pw; prefs.putString("wssid2", wSsid2); prefs.putString("wpass2", wPass2); }
    Serial.printf("Wi-Fi ayari kaydedildi (ag %d): %s\n", k == 1 ? 1 : 2, ss.c_str());
  } else if (k == 2) {
    v.trim();
    tsKey = v;
    prefs.putString("tskey", tsKey);
    Serial.println("Bulut anahtari kaydedildi");
  } else if (k == 3) {
    wSsid = ""; wPass = ""; wSsid2 = ""; wPass2 = "";
    prefs.putString("wssid", ""); prefs.putString("wpass", "");
    prefs.putString("wssid2", ""); prefs.putString("wpass2", "");
    Serial.println("Wi-Fi kapatildi");
  } else if (k == 5) {
    Serial.println("Wi-Fi: kayitli aglar hemen araniyor (WIFINOW)");
  }
  wifiRestart = true;
  bleUpdate(true);
}

// Kumandaya yeni kanali duyur (kumanda v46+ aninda gecer)
void announceChannel(uint8_t ch) {
  for (int i = 0; i < 4; i++) { sendMsg(T_CHG, ch, 0, (uint16_t)millis()); delay(60); }
}

void cloudSend() {
  String ev;
  if (cloudMtx) xSemaphoreTake(cloudMtx, portMAX_DELAY);
  ev = cloudEv; cloudEv = ""; cloudUrgent = false;
  if (cloudMtx) xSemaphoreGive(cloudMtx);
  uint32_t missed = kMissed; kMissed = 0;
  String url = "http://api.thingspeak.com/update?api_key=" + tsKey;
  url += "&field1=" + String(armed ? 1 : 0);
  url += "&field2=" + String(lastPct);
  url += "&field3=" + String(hiza);
  url += "&field4=" + String(kLink ? 1 : 0);
  if (kLink) {
    url += "&field5=" + String((int)kRssi);
    if (kBat != 255) url += "&field6=" + String(kBat);
    if (kMv) url += "&field7=" + String(kMv);
  }
  url += "&field8=" + String(missed);
  String st = "v" + String(FW_VER);
  if (alarmActive) st += " ALARM";
  if (ev.length()) st += " | " + ev;
  st.replace(" ", "%20"); st.replace("|", "%7C"); st.replace("(", "%28"); st.replace(")", "%29"); st.replace(",", "%2C");
  url += "&status=" + st;
  HTTPClient http;
  http.setTimeout(8000);
  int code = -1;
  if (http.begin(url)) { code = http.GET(); http.end(); }
  cloudLastCode = code;
  if (code != 200) {   // gonderilemeyen olaylar kaybolmasin
    if (cloudMtx) xSemaphoreTake(cloudMtx, portMAX_DELAY);
    if (ev.length() && cloudEv.length() + ev.length() < 220) cloudEv = ev + (cloudEv.length() ? " " : "") + cloudEv;
    if (cloudMtx) xSemaphoreGive(cloudMtx);
  }
  Serial.printf("Bulut: %d\n", code);
}

int jsonVer(const String &j, const char *key) {
  int k = j.indexOf(String("\"") + key + "\"");
  if (k < 0) return 0;
  int v = j.indexOf("\"ver\"", k);
  if (v < 0) return 0;
  int c = j.indexOf(':', v);
  if (c < 0) return 0;
  return j.substring(c + 1).toInt();
}

// GitHub'daki surum listesi. Panel icin yeni surum varsa (koruma kapaliyken) kendini gunceller.
void fwCheck() {
  WiFiClientSecure cl;
  cl.setInsecure();
  HTTPClient http;
  http.setTimeout(10000);
  String url = String(FW_BASE) + "fw/manifest.json?t=" + String(millis());
  int code = -1;
  String body;
  if (http.begin(cl, url)) { code = http.GET(); if (code == 200) body = http.getString(); http.end(); }
  if (code != 200) {
    Serial.printf("Surum listesi alinamadi: %d (bos bellek %u)\n", code, ESP.getFreeHeap());
    cloudAdd("fwErr" + String(code) + "/" + String(ESP.getFreeHeap() / 1024) + "k", false);   // v20
    return;
  }
  int pv = jsonVer(body, "panel");
  int kv = jsonVer(body, "kumandac6");
  if (kv > (int)kumLatest) kumLatest = (uint16_t)kv;   // v20: uygulamanin soyledigi daha yeniyse korunur
  Serial.printf("Surum listesi: panel v%d, kumanda C6 v%d\n", pv, kv);
  if (pv > FW_VER && !armed && !alarmActive && !otaActive && !wifiUpdating) {
    cloudAdd("upd(v" + String(pv) + ")", true);
    cloudSend();
    Serial.printf("Panel kendini guncelliyor: v%d -> v%d (bos bellek %u)\n", FW_VER, pv, ESP.getFreeHeap());
    wifiUpdating = true;                            // isik hizli yanip soner, kumandaya "guncelleniyor" gider
    WiFiClientSecure c2;
    c2.setInsecure();
    httpUpdate.rebootOnUpdate(false);
    t_httpUpdate_return r = httpUpdate.update(c2, String(FW_BASE) + "fw/panel.bin");
    if (r == HTTP_UPDATE_OK) {
      if (timeOk) { prefs.putULong("ep", (uint32_t)time(nullptr)); prefs.putInt("tz", tzMin); }
      Serial.println("Panel guncellendi, yeniden basliyor");
      delay(500);
      ESP.restart();
    }
    wifiUpdating = false;
    Serial.printf("Panel guncellemesi olmadi: %s\n", httpUpdate.getLastErrorString().c_str());
    cloudAdd("updFail", true);
  }
}

// Kumanda Wi-Fi bilgisi istedi: bagli oldugumuz agi ver (kumanda ayni kanalda baglanir)
void sendWifiToKumanda() {
  if (wifiState != 2) return;
  String ss = curNet == 2 ? wSsid2 : wSsid;
  String pw = curNet == 2 ? wPass2 : wPass;
  String t = ss + "\t" + pw;
  if (t.length() > sizeof(MsgL::txt)) return;
  MsgL m = {};
  m.magic = MAGIC;
  m.type = T_WCFG;
  m.len = t.length();
  memcpy(m.txt, t.c_str(), m.len);
  m.sig = sigTxt(m.txt, m.len);
  for (int i = 0; i < 3; i++) { esp_now_send(BCAST, (const uint8_t *)&m, sizeof(m)); delay(40); }
  Serial.println("Kumandaya Wi-Fi bilgisi verildi");
}

// Bilinen agi ara (kisa tarama, ~1,5 sn). Bulursa 1/2 ve kanali dondurur.
int findNet(int &ch, uint8_t *bssid) {
  int n = WiFi.scanNetworks(false, false, false, 110);
  int best = 0, bestR = -200;
  for (int i = 0; i < n; i++) {
    String id = WiFi.SSID(i);
    int r = WiFi.RSSI(i);
    int which = 0;
    if (wSsid.length() && id == wSsid) which = 1;
    else if (wSsid2.length() && id == wSsid2) which = 2;
    if (which && r > bestR) { best = which; bestR = r; ch = WiFi.channel(i); memcpy(bssid, WiFi.BSSID(i), 6); }
  }
  WiFi.scanDelete();
  return best;
}

uint8_t radioChannel() {
  uint8_t p = 0; wifi_second_chan_t s2;
  esp_wifi_get_channel(&p, &s2);
  return p;
}

// Ayri gorev (cekirdek 0): ana dongu (isin olcumu, alarm) hic beklemez
void netTask(void *) {
  unsigned long lastScan = 0, lostAt = 0, lastCloud = 0, lastFw = 0, lastFwv = 0, lastHeap = 0;
  bool everConn = false;
  vTaskDelay(pdMS_TO_TICKS(5000));
  for (;;) {
    vTaskDelay(pdMS_TO_TICKS(250));
    if (otaActive) continue;
    unsigned long now = millis();
    if (wifiRestart) {
      wifiRestart = false;
      if (wifiState == 2 || wifiState == 1) { WiFi.disconnect(false, false); }
      wifiState = 0; lastScan = 0;
    }
    if (wreqPending) { wreqPending = false; sendWifiToKumanda(); }
    if (!wSsid.length() && !wSsid2.length()) { if (wifiState) { WiFi.disconnect(false, false); wifiState = 0; } continue; }

    if (wifiState == 2) {
      if (WiFi.status() != WL_CONNECTED) {
        Serial.println("Wi-Fi koptu (kanal degismez)");
        wifiState = 3; lostAt = now; lastScan = now;
        cloudAdd("wifiLost", false);
        continue;
      }
      if (tsKey.length()) {
        bool due = lastCloud == 0 || now - lastCloud >= CLOUD_MS || (cloudUrgent && now - lastCloud >= CLOUD_MIN_MS);
        if (due) { lastCloud = now; cloudSend(); }
      }
      if (lastFw == 0 || now - lastFw >= FW_CHECK_MS) { lastFw = now; fwCheck(); }
      if (kumLatest && now - lastFwv >= 10000) { lastFwv = now; sendMsg(T_FWV, 1, 0, kumLatest); }
      if (now - lastHeap >= 600000) { lastHeap = now; cloudAdd("heap" + String(ESP.getFreeHeap() / 1024) + "k", false); }
      continue;
    }

    // Bagli degil: tara (once hemen; kopunca ilk 10 dk 30 sn'de bir, sonra 2 dk'da bir) (v21: eskiden 1 dk / 3 dk)
    unsigned long every = (wifiState == 3 && now - lostAt > 600000) ? 120000 : 30000;
    if (lastScan != 0 && now - lastScan < every) continue;
    lastScan = now;
    int ch = 0; uint8_t bssid[6];
    uint8_t myCh = radioChannel();
    int which = findNet(ch, bssid);
    esp_wifi_set_channel(myCh, WIFI_SECOND_CHAN_NONE);    // tarama sonrasi eski kanala don
    if (!which) { wifiState = 3; if (!everConn) lostAt = now; continue; }
    if (ch != myCh) { announceChannel(ch); Serial.printf("Kanal %d -> %d (kumandaya duyuruldu)\n", myCh, ch); }
    String ss = which == 2 ? wSsid2 : wSsid;
    String pw = which == 2 ? wPass2 : wPass;
    Serial.printf("Wi-Fi'a baglaniyor: %s (kanal %d)\n", ss.c_str(), ch);
    wifiState = 1;
    WiFi.begin(ss.c_str(), pw.c_str(), ch, bssid);
    unsigned long t0 = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - t0 < 12000) vTaskDelay(pdMS_TO_TICKS(200));
    if (WiFi.status() == WL_CONNECTED) {
      wifiState = 2; curNet = which; everConn = true;
      radioLongRange();
      lastCloud = 0;
      Serial.printf("Wi-Fi bagli: %s, kanal %d, IP %s\n", ss.c_str(), WiFi.channel(), WiFi.localIP().toString().c_str());
      cloudAdd("wifi(" + String(which == 2 ? "tel" : "ev") + ",k" + String(WiFi.channel()) + ")", false);
    } else {
      Serial.println("Wi-Fi baglanamadi");
      WiFi.disconnect(false, false);
      wifiState = 3; lostAt = now;
      // kanal yeni kanalda kalir; kumanda zaten oraya gecti
    }
  }
}
// ================= v17/v18 SONU =================

void setup() {
  cloudMtx = xSemaphoreCreateMutex();
  Serial.begin(115200);
  delay(300);
  pinMode(RX_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  analogSetPinAttenuation(SUN_PIN, ADC_11db);

  // Verici: RMT, 1 us cozunurluk. Bir paket = 500 us 38 kHz + 500 us bos
  burstSym[0].level0 = 1; burstSym[0].duration0 = BURST_US;
  burstSym[0].level1 = 0; burstSym[0].duration1 = GAP_US;
  offSym[0].level0 = 0; offSym[0].duration0 = BURST_US;
  offSym[0].level1 = 0; offSym[0].duration1 = GAP_US;
  if (!rmtInit(TX_PIN, RMT_TX_MODE, RMT_MEM_NUM_BLOCKS_1, 1000000)) Serial.println("HATA: RMT baslatilamadi");
  rmtSetEOT(TX_PIN, LOW);
  carrierDuty(0);

  // Alici: donanim zamanlayici her 73 us'de bir okur
  sampTimer = timerBegin(1000000);
  timerAttachInterrupt(sampTimer, &onSample);
  timerAlarm(sampTimer, SAMPLE_US, true, 0);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  radioLongRange();
  esp_wifi_set_channel(CHANNEL, WIFI_SECOND_CHAN_NONE);
  if (esp_now_init() != ESP_OK) {
    Serial.println("HATA: ESP-NOW baslatilamadi");
    while (true) { digitalWrite(LED_PIN, !digitalRead(LED_PIN)); delay(100); }
  }
  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, BCAST, 6);
  peer.channel = 0;          // v17: telsiz hangi kanaldaysa (Wi-Fi'a baglaninca modemin kanali)
  peer.ifidx = WIFI_IF_STA;
  peer.encrypt = false;
  esp_now_add_peer(&peer);
  peerLongRange();
  esp_now_register_recv_cb(onRecv);

  setupBle();
  int8_t txGuc = 0;
  esp_wifi_get_max_tx_power(&txGuc);
  Serial.printf("ESP-NOW yayin gucu: %.1f dBm\n", txGuc / 4.0);
  addEvent(E_BOOT);
  prefs.begin("wavex", false);
  {   // v15: guncellemeyle yeniden baslandiysa saat kaldigi yerden devam eder
    uint32_t ep = prefs.getULong("ep", 0);
    prefs.putULong("ep", 0);
    tzMin = prefs.getInt("tz", 180);
    if (esp_reset_reason() == ESP_RST_SW && ep > 1700000000UL) {
      struct timeval tv = {(time_t)(ep + 3), 0};
      settimeofday(&tv, nullptr);
      timeOk = true;
      lastTimeSend = 0;
    }
  }
  alarmId = prefs.getUShort("alarmId", 0);
  wSsid = prefs.getString("wssid", "");
  wPass = prefs.getString("wpass", "");
  tsKey = prefs.getString("tskey", "");
  wSsid2 = prefs.getString("wssid2", "");
  wPass2 = prefs.getString("wpass2", "");
  WiFi.setAutoReconnect(false);   // kendimiz yonetiriz: kopunca kanal atlamasin
  WiFi.persistent(false);
  if (!cloudMtx) cloudMtx = xSemaphoreCreateMutex();
  xTaskCreatePinnedToCore(netTask, "net", 8192, nullptr, 1, nullptr, 0);
  plate = prefs.getString("plate", "");
  if (chPl) chPl->setValue((uint8_t *)plate.c_str(), plate.length());
  alarmSilenced = true;          // acilista eski alarm susturulmus sayilir

  Serial.println();
  Serial.printf("WAVEX Panel v%d basladi.\n", FW_VER);
  Serial.println("Bluetooth adi: WAVEX-Panel");
  winStart = millis();
  startAlignRound();

  // Elektrik kesilmeden once koruma aciksa, acik olarak devam et
  if (prefs.getBool("armed", false)) {
    armed = true;
    armedAt = millis();
    guardLvl = 0;
    setDuty(LEVEL_DUTY[0]);
    delay(LVL_SKIP_MS);
    { uint32_t n, lo; takeSamples(n, lo); }
    winStart = millis();
    hiza = 1;
    beamOk = true;
    cutCount = 0;
    addEvent(E_ARM);
    Serial.println("Elektrik geri geldi: KORUMA ACIK olarak devam ediyor");
  }
}

void handlePlate() {
  if (!platePending) return;
  platePending = false;
  String s = plateNew;
  if (s == plate) return;
  plate = s;
  prefs.putString("plate", plate);
  if (chPl) chPl->setValue((uint8_t *)plate.c_str(), plate.length());
  Serial.printf("Plaka kaydedildi: %s\n", plate.c_str());
}

void loop() {
  if (armed) handleGuard();
  else handleAlign();
  handleCommand();
  handleKumanda();
  handleOta();
  handlePlate();
  handleTime();
  handleWifiCfg();

  unsigned long period = alarmActive ? STATUS_ALARM_MS : STATUS_MS;
  if (millis() - lastStatus >= period) sendStatus();
  if (millis() - lastBle >= BLE_MS) bleUpdate(true);

  if (millis() - lastReport >= REPORT_MS) {
    lastReport = millis();
    Serial.printf("Durum: koruma %s (K%d, alim %%%d, gecersiz pencere %lu) | isin %s | hiza %d/5 (K1-K5: %d %d %d %d %d) | alarm %s | kumanda %s | telefon %s | gunes %d mV\n",
                  armed ? "ACIK" : "KAPALI", guardLvl + 1, lastPct, badWindows, beamOk ? "VAR" : "YOK", hiza,
                  lvlResult[0], lvlResult[1], lvlResult[2], lvlResult[3], lvlResult[4],
                  alarmActive ? "VAR" : "yok", kLink ? "bagli" : "yok", bleConnected ? "bagli" : "yok", readSunMv());
  }

  handleLed();
}
