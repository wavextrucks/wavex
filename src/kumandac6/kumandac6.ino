// GUNCELLEME NOTU: Sarjda DOLU %100 artik gelir; kumanda modeme kanalini bilerek baglanir, olmazsa sebebini yazar
// WAVEX Kumanda C6 v56 = v55 + (13 Aralik; olcum: ThingSpeak 10-12 Aralik):
//   1) DOLU GELMIYORDU: 12 Aralik v55 ile kumanda 80 dk sarjda kaldi, gerilim 3,565-3,570 V'ta durdu (pil dolu) ama
//      DOLU hic gelmedi, yuzde %95'te kaldi. Gerilim birkac dakikada bir 1-4 dk boyunca 3,50-3,54 V'a iniyor
//      (sarj karti dolu pilde kesip yeniden basliyor). Yazilim bu inisleri "fis cekildi" sayip 40 dk sayacini
//      her seferinde sifirliyordu. Artik sabit gerilim evresinde (ortalama 3,50 V ustu) dusus once "supheli"
//      sayilir: 5 dk icinde gerilim geri gelirse fis cekilmemistir, sarj ve sayac surer (bip yok). 5 dk geri
//      gelmezse fis cekildi sayilir (yuzde dusus anindaki degere doner). DOLU esigi 3,54 V; sayac ancak 6 dk hic
//      esige cikilmazsa sifirlanir. Pil sayfasinda sarjdayken "Dolu sayaci xx/40dk" ve dusus sayisi gorunur.
//   2) EV MODEMINDEN GUNCELLEME: 10 Aralik'taki basarili ev guncellemelerinde modem kanal 1'deydi; 12 Aralik'ta
//      12-13. kanallardaydi ve guncelleme olmadi. Kumanda artik modeme panelin kanalini vererek baglanir (panel gibi);
//      olmazsa bir kez de tam taramayla dener.
//   3) Wi-Fi guncellemesi olmazsa SEBEP ekranda 60 sn yazar (AG YOK / SIFRE-EL SIKISMA / KOPTU / ZAMAN ASIMI /
//      INDIRME hata kodu, kanal, sinyal dBm), hafizaya yazilir ve Gecmis'e "WIFI GUNC YOK" eklenir.
// WAVEX Kumanda C6 v54 = v53 + PIL OLCUMUNE GORE DUZELTMELER (12 Aralik; ThingSpeak kaydi 10-12 Aralik):
//   1) Pil kapasitesi OLCULDU: tam doludan (11 Aralik 14:30) kendiliginden kapanmaya (12 Aralik ~09:08) 18,6 saat,
//      ortalama ~104 mA (INA219) -> kullanilabilir ~1950 mAh. Eski varsayim 3800 mAh'ti; pil biterken ekran %43
//      gosteriyordu. CAP_MAH = 1950.
//   2) DOLU kurali: sarjda gerilim 3,55 V ve ustunde 40 dk kalirsa DOLU. Telsiz gonderimlerindeki anlik dususler
//      (~70 mV, tek okuma) artik sayaci sifirlamaz; sayac ancak gerilim 2 dk boyunca hic esige cikmazsa sifirlanir.
//      (11 Aralik: kural hic tutmadi, ekran %95'te kaldi.) TP5000'in kendi "doldu" ucu kumanda acikken gelmez
//      (kumandanin ~105 mA'i kartin bitirme akimina esit) -> DOLU yalniz gerilimle anlasilir.
//   3) Sarj akimi tahmini CHG_MA 900 mA (olcum: bostan 3,56 V'a ~2,4 saat).
//   4) Panel sinyali guclu iken birden kesilince yazi "PANEL KAPANDI" degil "PANEL DUYULMUYOR" (Gecmis'te
//      "PANEL SESSIZ"): kumanda panelin kapandigini mi yoksa sinyalin mi koptugunu ayirt edemez (11 Aralik 14:31:
//      panel acikken bu uyari geldi). Kesin ayrim PCB'de panelin "kapaniyorum" mesajiyla. Alarm davranisi ayni.
// (v55 notu:) Pil yuzdesi olculen kapasiteyle (1950 mAh), sarj her durumda gorulur, DOLU %100, PANEL DUYULMUYOR
// WAVEX Kumanda C6 v55 = v54 + (12 Aralik): pil tamamen bitmisken sarja takilinca kumanda sarji GORMUYORDU
//   (12 Aralik 15:54: 3,51 V, "Durum: PILDE", %2, halka pil uyarisi). Sebep: bitmis pilde kumanda sarjla birlikte
//   acildi; gerilim bir anda degil yavas yukseldi, fis takma sicramasi (25 mV) hic gorulmedi. Dinlenen LiFePO4
//   3,43 V'u gecmez; artik gerilim 10 sn boyunca 3,43 V ustunde kalirsa "SARJDA" sayilir. Fis cekildikten sonraki
//   10 dk bu kural calismaz (dolu pil cekilince birkac dakika 3,43 V ustunde kalir; 11 Aralik 07:15 kaydi).
//   Bu durumda Wi-Fi guncellemesi de reddediliyordu (pil %25 alti ve sarj yok sayiliyordu).
// WAVEX Kumanda C6 v51 = v50 + (10 Aralik): telefondan (Bluetooth) guncelleme durursa kumanda ekraninda 60 sn
//   "GUNCELLEME DURDU" ve sebebi (iptal / tampon tasti / yazma hatasi / dogrulama / zaman asimi) ile
//   alinan ve yazilan KB gorunur; hafizaya da yazilir ("otaWhy"). Bluetooth guncellemesi neden yarida kaliyor,
//   kesin olcmek icin. (v50 notu: Bluetooth guncelleme testi icin surum.)
// WAVEX Kumanda C6 v50 = v49 (10 Aralik): yalniz surum numarasi; v49'daki "guncellemede LR kapali" duzeltmesinin
//   telefondan guncellemeyi kurtarip kurtarmadigini olcmek icin yuklenecek bir sonraki surum.
// (v49 notu:) Telefondan guncellemede uzun menzil alma modu kapanir (Bluetooth'a yer acilir)
// WAVEX Kumanda C6 v49 = v48 + (10 Aralik):
//   1) Guncelleme basinda (telefondan ya da Wi-Fi'dan) telsiz uzun menzil (LR) alma modundan cikar, normal 11b/g/n'de
//      kalir; bitince/olmazsa LR'ye doner. C6'da tek telsiz Bluetooth ile paylasiliyor; LR alma modu Bluetooth'tan
//      zaman caliyor olabilir (LR'den once v38'de telefondan guncelleme ilk denemede bitiyordu; 10 Aralik'ta panel
//      susturulsa bile 416 KB'ta kesildi). Wi-Fi'dan guncellemede de modeme baglanmayi kolaylastirir.
//   2) Ekran: panel sesi kesildiginde (panel susturuldu ya da kumanda yeni guncellendi) "PANEL GUNCELLENIYOR" yerine
//      "GUNCELLEME / Panel bekleniyor" yazar.
//   (Koruma acikken panel birden susarsa zaten ALARM caliyor; alarm sessiz modda da calar. Degismedi.)
// (v48 notu:) Sarj kendiliginden durur (yeni TP5000 3,6 V): USB'YI CIKAR uyarisi kalkti, dolunca DOLU %100
// WAVEX Kumanda C6 v48 = v47 + YENI SARJ KARTI (9-10 Aralik):
//   Kumanda yeniden toplandi; yeni TP5000 3,6 V (LiFePO4) ayarinda, sarji kendisi bitirir (pilsiz olcum 3,55-3,65 V).
//   1) "USB'YI CIKAR" uyarisi ve 10 sn'de bir bip KALKTI. Yalniz olculen gerilim 3,80 V'u gecerse (yanlis/bozuk sarj
//      karti) guvenlik uyarisi verilir.
//   2) DOLU: sarjdayken olculen gerilim 3,56 V ve ustunde 40 dk kalirsa (sabit gerilim evresi) pil dolu sayilir:
//      ekran "DOLU %100", yuzde 100'e oturur, Gecmis'e "SARJ DOLDU" yazilir (bip yok).
//   3) Sarjda tahmini yuzde %95'e kadar cikar (eskiden %89).
//   (Esikler ilk sarj kaydina gore v49'da kesinlestirilecek.)
// (v47 notu:) Telefondan (Bluetooth) guncelleme yeniden saglam; Wi-Fi'dan kendini gunceller
// WAVEX Kumanda C6 v47 = v46 + TELEFONDAN GUNCELLEME DUZELTMESI (9 Aralik):
//   v45'te eklenen "sessiz guncelleme" (guncellemede loop'un yalniz guncellemeyle ugrasmasi + panel mesaj alicisinin
//   kapatilmasi) telefondan gelen yazilimi flasha yazdirmiyordu: veri Bluetooth'tan geliyor, kumanda ara onay
//   gondermiyor, ekran GUNCELLENIYOR'a gecmiyordu (v45 -> v46 hic yuklenemedi, kumanda USB ile yuklendi).
//   v44'teki kanitlanmis davranisa donuldu: guncellemede loop tam calisir (her islev otaActive'i kendisi kontrol eder),
//   panel mesaj alicisi acik kalir, yalniz nabiz durur.
// (v46 notu:) Bundan sonra Wi-Fi'dan kendini gunceller (telefon gerekmez); pil yuzdesi alt siniri
// WAVEX Kumanda C6 v46 = v45 + SAHAYA HAZIRLIK (9 Aralik):
//   1) WI-FI'DAN GUNCELLEME: panel (v18+) Wi-Fi'a bagliyken GitHub'daki en yeni kumanda surumunu duyurur (T_FWV).
//      Daha yeniyse ve koruma KAPALI, alarm yok, pil %25 ustu (ya da sarjda) ise kumanda panelden Wi-Fi bilgisini ister
//      (T_WREQ -> T_WCFG), modeme baglanip yeni yazilimi kendisi indirir ve kurar. Telefon gerekmez.
//      Olmazsa yarim saat sonra yeniden dener; eski surumle calismaya devam eder.
//   2) KANAL DUYURUSU (T_CHG): panel kanal degistirmeden once haber verir, kumanda aninda gecer.
//   3) PIL ALT SINIRI: pilde (sarjda degil) olculen gerilim 3,10 V altindaysa yuzde en fazla %10 gosterilir
//      (9 Aralik: ekran %41 derken pil bitti, %3'e atladi).
// (v45 notu:) Panel Wi-Fi'a baglaninca kanali kendisi bulur; nabizda pil voltaji (bulut kaydi icin)
//   3) SESSIZ GUNCELLEME: guncelleme baslayinca kumanda yalniz guncellemeyle ugrasir (pil, buzzer, isik, panel mesajlari durur).
// (v45 ilk derlemesi hataliydi: kanal degiskenleri setup()'tan sonra tanimliydi, kumandaya eski v44 dosyasi gitti. Duzeltildi.)
// WAVEX Kumanda C6 v45 = v44 +
//   1) KANAL ARAMA: panel (v17+) ev Wi-Fi'ina baglaninca modemin kanalina gecer. Kumanda 4 sn panel duymazsa kanallari
//      sirayla dener (son bilinen, 1, 6, 11, sonra digerleri; her birinde 1,1 sn). Paneli duydugu kanalda kalir ve
//      hafizaya yazar. Tum kanallar ~15 sn surer (baglanti uyarisi esigi de 15 sn).
//   2) NABIZDA PIL VOLTAJI: b alani = (mV - 2500) / 5 (0 = bilinmiyor). Panel v17 bunu buluta yazar.
//      Eski panel b alanini kullanmaz, sorun olmaz.
// (v44 notu:) Okunan uyari bir daha calmaz, uyari en fazla 2 kez; sarjda yuzde %89'u gecmez
// WAVEX Kumanda C6 v44 = v43 +
//   1) UYARI TEKRARI SINIRI (8 Aralik: panel kapatildi, "PANEL KAPANDI" okundu, bilgi bipi 30 sn'de bir calmaya devam etti):
//      Okundu denen (ya da susturulan) uyari bir daha bip CALMAZ. Okunmazsa risk durumuna gore en fazla:
//      - koruma acikken panel kapandi / menzil disi: 2 kez (ilk uyari + 1 dk sonra 1 tekrar)
//      - pil %5 alti (BITIYOR): 2 kez (ilk + 2 dk sonra 1 tekrar)
//      - pil %10 alti: 1 kez
//      Baglanti geri gelirse sayac sifirlanir. ISIN KESILDI alarmi degismedi: susturulana kadar calar.
//   2) SARJDA YUZDE: sarj akimi olculemedigi icin yuzde sarjda en fazla %89'a kadar tahmin edilir; "USB'YI CIKAR"
//      uyarisinda %90'a oturur (8 Aralik: sarjda %97-99 gorundu, cikarinca gercek %89'du).
// (v43 notu:) Telefondan guncelleme yine saglam (v39'daki telsiz kapatma kaldirildi)
// WAVEX Kumanda C6 v43 = v42 + v39'da eklenen "guncellemede Wi-Fi/ESP-NOW telsizini tamamen kapat" (esp_wifi_stop)
//   C6'da Bluetooth'u da bozuyordu: v39'dan sonra guncellemeler %2-20'de "zaman asimi" ile kesildi, hiz cok dustu
//   (v38'de telsiz acikken guncelleme ilk denemede bitiyordu). Artik telsiz acik kalir; guncelleme sirasinda yalniz
//   kumandanin kendi nabiz mesajlari durur, ekran saniyede bir cizilir, baglanti uyarisi calmaz.
// (v42 notu:) Sarj sonu duzeltmesi: pil gercekten dolunca "USB'YI CIKAR"; Gecmis'te tarih bosluklu
// WAVEX Kumanda C6 v42 = v41 +
//   1) SARJ SONU: sarj akimi yatak yaylari/klemensten gecerken olculen gerilimi 0,1-0,2 V yuksek gosteriyordu; 3,50 V'ta
//      uyari erken caliyordu (8 Aralik: uyari 3,49 V, fis cekilince pil 3,22 V = yari dolu). Artik fis takildigi andaki
//      gerilim sicramasi (bu fark) olculur ve cikarilir: pilin kendi gerilimi 3,50 V olunca uyari. Fark bilinmiyorsa
//      (sarjda acildiysa) 0,15 V varsayilir. Guvenlik siniri: olculen 3,80 V'ta her durumda uyari.
//   2) Gecmis'te tarih ile olay arasina bosluk ("08.12 PIL BITIYOR").
// (v41 notu:) Sarja takinca telefondaki gibi: bip + 5 sn sarj ekrani; ana ekranda simsek
// WAVEX Kumanda C6 v41 = v40 +
//   1) SARJ ANINDA ALGILANIR: fis takilinca pil gerilimi birden 25 mV+ sicrar; kumanda 1-2 sn'de anlar (eskiden 3,43 V
//      beklenirdi). Fis cekilince gerilim duser, sarj biter. Acilista 3,43 V ustu yine "sarjda" sayilir.
//   2) TAKINCA: 1 kisa bip, ekran uyanir, 5 sn buyuk sarj ekrani (dolan pil simgesi + simsek + yuzde). Halka surekli yanar.
//      Ana ekranda pil yuzdesinin yaninda simsek. CIKARINCA: 1 kisa bip.
//   3) Yanlis "PIL BITIYOR" duzeltmesi: dusuk gerilim (2,95 V alti) ancak 30 sn surerse yuzde %3'e cekilir;
//      telefondan guncelleme sirasinda pil uyarisi verilmez (guncellemedeki anlik gerilim dususu uyari sayilmaz).
// (v40 notu:) Panel baglantisi uzun menzil (LR) moduna gecti
// WAVEX Kumanda C6 v40 = v39 + ESP-NOW uzun menzil (LR, 250 kbps): panelle daha uzak mesafede baglanti.
//   Panel v14 ile calisir. Guncelleme sirasi: once kumanda, sonra panel.
// (v39 notu:) Guncelleme sirasinda panel trafigi durur: panel kapatmadan guncellenir
// WAVEX Kumanda C6 v39 = v38 + telefondan guncelleme baslayinca kumandanin panel telsizi (Wi-Fi / ESP-NOW) tamamen
//   durdurulur, radyo yalniz Bluetooth'a kalir; ekran saniyede bir cizilir. Guncelleme yarida kalirsa telsiz kendiliginden
//   geri acilir (20 sn bip/uyari yok). Boylece panel acikken de guncelleme kesilmez; paneli kapatmaya gerek yok.
// (v38 notu:) Gecmis'te gercek saat ve tarih (saat telefondan/panelden alinir)
// WAVEX Kumanda C6 v38 = v37 + GERCEK SAAT: telefon uygulamasi kumandaya ya da panele baglaninca saati verir;
//   panel (v13+) dakikada bir kumandaya yayinlar. Kumanda kapanip acilsa da panelin yanina gelince saati kendisi alir.
//   Her olay gercek zamanla kaydedilir: Gecmis'te bugunku olaylar "22:15", eskiler "03.12"; okunmamis olay ekraninda
//   "3 Ara 22:15". Saat gelmeden olan olaylar saat gelince geriye dogru hesaplanip doldurulur.
//   Gecmis kayit bicimi degisti: guncellemede eski (saatsiz) gecmis silinir, bir kez.
// (v37 notu:) Gecmis'te guncellemeden sonra da "kac dk once" yazar (ONC yerine)
// WAVEX Kumanda C6 v37 = v36 + telefondan guncellemeyle yeniden baslarken gecen sure kaydedilir; acilista eski olaylarin
//   zamani yeni saate kaydirilir, Gecmis'te "ONC" yerine "12dk", "2sa" yazar. Kumanda dugmeyle kapatilip acilirsa kapali
//   kalinan sure bilinmedigi icin eski olaylar yine "ONC" yazar (gercek saat icin ileride telefondan saat alinacak).
// (v36 notu:) Yeni Ayarlar/Gecmis ekranlari; pil yuzdesi ilk tam sarjda (USB'YI CIKAR aninda) %90'a oturur
// WAVEX Kumanda C6 v36 = v35 + pil yuzdesi kalibrasyonu: "USB'YI CIKAR" uyarisi (3,50 V) caldigi an yuzde kesin olarak
//   %90 yapilir (eskiden yalniz %90'in altindaysa yukseltiliyordu; masa testinde USB 5 V'u "dolu" sanilip kalan yanlis
//   %100 boylece duzelir). Sonrasinda harcanan akim sayilir (2x Power-Xtra IFR18650 2000 mAh, kullanilabilir 3800 mAh).
// (v35 notu:) Ayarlar ve Gecmis ekranlari yenilendi: 4 ferah satir, sagda kaydirma cubugu
// WAVEX Kumanda C6 v35 = v34 + Ayarlar ve Gecmis yeni gorunum: ustte baslik (sagda surum / olay sayisi), 4 satir
//   12 piksel aralikla; Ayarlar'da ad solda, deger sagda, secili satir yuvarlak koseli ters renk; liste secime gore
//   kayar. Gecmis'te uzun basis sonraki 4 olay (sonda basa doner). Ikisinde de sagda ince kaydirma cubugu.
// (v34 notu:) Halka daha parlak, korumada 5 sn'de 2 parlama; Gecmis'te uzun basisla asagi; Ayarlar'da anten secimi
// WAVEX Kumanda C6 v34 = v33 +
//   1) Halka isigi: sonuk seviye arttirildi (30 -> 80). Koruma acikken 5 sn'de bir 2 kez parlar (eskiden 1).
//      Panel baglantisi yokken 5 sn'de bir 3 kez parlar (koruma ile karismasin diye).
//   2) GECMIS sayfasinda uzun basis bir sonraki 4 olayi gosterir; sonda basa doner. Altta "1-4/9" yazar.
//   3) Ayarlar > "Anten: HARICI / KART": sinyal karsilastirmasi icin U.FL harici anten ya da kart ustu seramik anten.
//      Secim hafizada kalir. Varsayilan HARICI.
// (v33 notu:) Guc butonu halka isigi; sarj dolunca "USB'YI CIKAR" uyarisi; baglanti yokken de sayfalar acilir
// WAVEX Kumanda C6 v33 = v32 +
//   1) GUC BUTONU HALKA ISIGI (D8 / GPIO19, PWM): acik = sonuk yanar; koruma acik = 5 sn'de bir kisa parlar;
//      panel baglantisi yok = 5 sn'de bir cift kisa parlar; pil %10 alti = yavas yanip soner; sarjda = surekli yanar;
//      ALARM ya da "USB'YI CIKAR" = hizli yanip soner. Ayarlar > "Halka: ACIK/KAPALI" (kapaliyken yalniz alarmda yanar).
//   2) MANUEL SARJ TAKIBI: TP5000 4,2 V ayarinda kaldi (LiFePO4 icin fazla) ve CHRG/STDBY telleri yok. Sarj pil
//      geriliminden (INA219) anlasilir: 3,43 V ustu = sarjda. 3,50 V'a ulasinca ekran "USB'YI CIKAR", buzzer 10 sn'de
//      bir 3 uzun bip (SESSIZ modda da), halka hizli yanip soner. USB cikarilinca (gerilim 30 mV duser) uyari biter.
//      Sarj yalniz kumanda ACIKKEN izlenir: kapaliyken sarj ETME.
//   3) Panel baglantisi yokken de kisa basisla sayfalar (Gecmis, Sinyal, Pil, Ayarlar) acilir; ana sayfada uyari gorunur.
// (v32 notu:) Yeniden baslama sebebi kaydedilir; gecmis kapaninca silinmez
// WAVEX Kumanda C6 v32 = v31 + kumanda her acilista neden yeniden basladigini Gecmis'e yazar (dugmeyle acildi /
//   GUC DUSTU / YAZILIM HATASI / DONMA / GUNCELLEME). Beklenmedik yeniden baslama OKUNMAMIS olarak ekranda kalir.
//   Gecmis (son 20 olay) kalici hafizada tutulur; kapanip acilinca silinmez, eski olaylar "ONC" (onceki acilis) yazar.
// WAVEX Kumanda C6 v31 = v30 + koruma acikken LED: sonuk bekler, 3 sn'de bir ~1 sn icinde yavasca parlayip
//   tekrar sonuklesir (ruzgar turbini ikaz lambasi gibi; eskiden koruma acikken LED sonuktu). LED PWM ile surulur.
// (v30 notu:) Sessiz mod eklendi (Ayarlar > Ses): alarm yine calar, diger bipler susar
// WAVEX Kumanda C6 v30 = v29 + SESSIZ MOD: Ayarlar sayfasinda "Ses: NORMAL/SESSIZ". Sessizde tus sesi,
//   baglanti/menzil bipleri, pil uyarisi ve onay bipleri calmaz. Hirsizlik alarmi ve koruma acikken
//   "PANEL KAPANDI" alarmi yine calar. Ayar hafizada saklanir.
// (v29 notu:) Panelden 15 sn ses gelmezse kopma sayilir (kisa telsiz kesintisi yanlis "PANEL KAPANDI" alarmi caldirmaz)
// WAVEX Kumanda C6 v28 = v27 + OKUNMAMIS OLAYLAR ve GECMIS (eski kumanda v28 ile ayni):
//   Bip calan her olay (alarm, panel kapandi, menzil disi, pil uyarisi...) kaydedilir. Kumanda yaninda
//   degilken olduysa ekranda "OKUNMAMIS" olarak kalir; kisa basinca okundu sayilir, siradakine gecer.
//   Kendi basisinla olan olaylar (koruma ac/kapat) dogrudan okunmus sayilir. Son 20 olay "GECMIS" sayfasinda.
//   Sayfalar: Ana / Gecmis / Sinyal / Pil / Ayarlar.
// (v27 notu:) Yeni kumanda (XIAO ESP32-C6): INA219 ile pil yuzdesi, guncellemede baglanti bipi yok
// ============================================================================================
// WAVEX Kumanda C6 v27 = Kumanda v26'nin Seeed XIAO ESP32-C6 kartina uyarlanmis hali (yeni 3D baski kutu).
//   Eski kumanda (klasik ESP32) src/kumanda klasorunde kalir; bu dosya sadece YENI kumanda icindir.
//   Telefon uygulamasi cihazin adina bakar: eski kumanda "kumanda", yeni kumanda "kumandac6" der,
//   boylece yanlis karta yanlis yazilim gitmez.
//
// Arduino IDE (ilk yukleme USB ile, MONTAJDAN ONCE, PIL BAGLI DEGILKEN):
//   Kart: "ESP32C6 Dev Module"  (XIAO kart secimi degil: onda 1,9 MB'lik OTA bolumu yok)
//   Partition Scheme: "Minimal SPIFFS (1.9MB APP with OTA/128KB SPIFFS)"
//   USB CDC On Boot: "Enabled"  (seri ekran USB'den gelsin)
//   Pil bagliyken XIAO'nun USB'sine kablo TAKILMAZ. Sonraki surumler telefondan (Bluetooth) gelir.
//
// XIAO ESP32-C6 baglantilari:
//   D0 (GPIO0)  <- TP5000 CHRG ("sarj oluyor", LOW = sarjda)   arada 10 kOhm seri direnc
//   D1 (GPIO1)  <- TP5000 STDBY ("doldu", LOW = dolu)          arada 10 kOhm seri direnc
//   D2 (GPIO2)  -> buzzer modulu (S ucu)
//   D3 (GPIO21) <- koruma butonu (WD12A 12 mm), butonun diger ucu GND
//   D4 (GPIO22) =  SDA: OLED + INA219 ortak
//   D5 (GPIO23) =  SCL: OLED + INA219 ortak
//   3V3         -> OLED VCC, INA219 VCC, buzzer +
//   5V bacagi   <- INA219 VIN- (pil -> guc butonu -> INA219 VIN+ -> VIN- -> 5V bacagi)
//   BAT pedleri BOS (pil asla buraya baglanmaz)
//   Anten: U.FL harici anten (yazilim GPIO3 = LOW, GPIO14 = HIGH ile harici antene gecer)
//   Kart ustu sari LED (GPIO15) durum LED'i olarak kullanilir.
//
// Pil yuzdesi (INA219, 0,1 Ohm sont):
//   Kumandanin cektigi akim saniye saniye toplanir, 2x2000 mAh (kullanilabilir 3800 mAh) uzerinden dusulur.
//   Sarjda: TP5000 akimi (CHG_MA, pil testinde olculecek) eksi kumandanin akimi eklenir, en fazla %99.
//   TP5000 "doldu" dediginde %100. Yuzde hafizaya yazilir, kapatip acinca kaldigi yerden devam eder.
//   Kapaliyken sarj edildiyse (acilista gerilim kayittaki yuzdeden cok yuksekse) gerilime gore baslar.
//   CHRG ve STDBY ikisi birden LOW okunursa (sarj karti beslemesiz) "pilde" sayilir.
//
// Baglanti uyarisi:
//   Panel guncellenirken (panel v11+ durum mesajinda bildirir) ya da kumandanin kendisi guncellenirken
//   baglanti kopsa da bip calmaz, ekranda "PANEL GUNCELLENIYOR" yazar. 2 dk icinde panel donmezse uyari calar.
// ============================================================================================
// (Asagidaki notlar eski kumandanin gecmisidir.)
// WAVEX Kumanda v22 = v21 + sarjdayken ekranda "SARJ %xx" (tahmini: sarja baslarkenki yuzde + gecen sure,
//   sarj sonunda 3,58 V ustunde %90'dan %100'e). Sarj disinda yuzde sadece azalir (gerilim oynamasi yuzdeyi artiramaz).
//   Bluetooth verici gucu en yuksek (+9 dBm).
// WAVEX Kumanda v21 = v20 + pil olcumu duzeltmesi: 64 okumanin ortasi + yavas ortalama, LiFePO4 egrisine gore yuzde,
//   ekrandaki yuzde en az 3 puan degisince guncellenir (24-34 arasi oynama biter). Sarjdayken ekranda "SARJ".
//   Pil %10 altinda: 4 kisa bip (10 dk'da bir), %5 altinda: 4 kisa bip (2 dk'da bir). Sarjdayken uyari yok.
//   (Eski pil uyarisi 2 uzun bipti ve "koruma kapandi" sesiyle karisiyordu.)
// WAVEX Kumanda v20 = v19 + panelden gelen susturma (T_SILENCE) her alarmi susturur; alarm bittikten sonra da.
// (v19 aciklamasi:) WAVEX Kumanda v19 = v18 + ortak susturma: kumandada susturunca panel ve telefon da susar,
//   telefondan susturulunca kumanda da susar (WAVEX Panel v4 ile).
// (v18 aciklamasi:) WAVEX Kumanda v18 = v17 + telefondan kablosuz yazilim guncelleme (OTA, Bluetooth). WAVEX Panel v3 ile birlikte.
//   Bluetooth adi: WAVEX-Kumanda. Bu surum USB ile BIR KERE yuklenir; sonraki surumler telefondan.
//   Arduino IDE: Araclar > Partition Scheme > "Minimal SPIFFS (1.9MB APP with OTA/190KB SPIFFS)"
// (v17 aciklamasi:)
//   Koruma kapaliyken ekranda HIZA 5 cubuk (panelin 5 guc kademesi olcumu).
//   Kurulurken hiza 1-2 ise "KURULDU - HIZA ZAYIF".
//   Baglanti koparsa: sinyal guclu iken birden kesildiyse "PANEL KAPANDI" (koruma aciksa ALARM gibi calar),
//   sinyal zayiflayarak kesildiyse "MENZIL DISI".
//   Kumanda her 3 sn'de panele nabiz + pil yuzdesi gonderir (telefon uygulamasi gosterir).
// (v16 aciklamasi:)
//   Iki ekran yongasini da destekler: SSD1306 ve SH1106. Varsayilan: SSD1306 (kumandadaki 1,3" ekran SSD1306 cikti).
//   Goruntu kaymis/karisiksa: kumandayi kapat, BUTONA BASILI TUTARAK ac (3 sn tut) -> ekran tipi degisir
//   ve hafizaya kaydedilir (2 kisa bip). Ayni islem tekrar yapilirsa eski tipe doner.
//   Baglanti (header soldan sagi: GND, VDD, SCK, SDA): GND-GND, VDD-3V3, SCK-D22, SDA-D21.
//   1,3" ekranda pin sirasi VCC-GND-SCK-SDA: ilk iki jumper caprazlanir (ekran VCC -> header 2, ekran GND -> header 1).
//   Gerekli kutuphaneler (Arduino IDE > Kutuphane Yoneticisi): "Adafruit SSD1306" ve "Adafruit GFX Library".
//   HC-12 yerinde durur ama kullanilmaz. Panel ile baglanti: ESP-NOW, kanal 1, imzali mesajlar.
//
// Ekranlar:
//   Acilis   : baykus + WAVEX logosu (2 sn)
//   Durum    : ust satir panel sinyali ve kumanda pili; ortada KORUMA ACIK/KAPALI; altta ISIN VAR/YOK
//   Alarm    : ters renkli tam ekran "ALARM", kac saniye once oldugu
//   Mesajlar : KORUMA ACILDI / KAPANDI / KURULAMADI / PANEL CEVAP VERMEDI / SUSTURULDU (3 sn)
//   Baglanti yok: tam ekran uyari, son baglantidan bu yana gecen sure
//   Bekleme  : 30 sn hicbir sey olmazsa baykus logosu ortada, dusuk parlaklik.
//              Kisa basis ya da herhangi bir olay ekrani uyandirir.
// Buton:
//   2 sn basili tut -> koruma AC / KAPAT
//   Alarm calarken kisa bas -> susturur (koruma acik kalir)
//   Bekleme ekraninda kisa bas -> durum ekranini acar
// Sesler v15 ile ayni (ekran bittikten sonra yeniden belirlenecek).
// Seri ekran: 115200 baud.

#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <esp_system.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Preferences.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

// ---- Pinler (XIAO ESP32-C6) ----
#define LED 15         // kart ustu sari LED, LOW = yanar
#define LED_ON LOW
#define LED_OFF HIGH
#define BUZ 2          // D2
#define BTN_S 21       // D3: koruma butonu, INPUT_PULLUP, basinca LOW (diger ucu GND)
#define CHG_PIN 0      // D0: BOS (v33: TP5000 CHRG baglanmadi, sarj gerilimden anlasilir)
#define FULL_PIN 1     // D1: BOS (v33: TP5000 STDBY baglanmadi)
#define RING 19        // D8: guc butonu halka isigi (kirmizi, ~1 mA, dogrudan pin), PWM, HIGH = yanar
#define ANT_RF_EN 3    // XIAO C6 anten anahtari beslemesi (LOW = acik)
#define ANT_SEL 14     // LOW = kart ustu seramik anten, HIGH = U.FL harici anten
#define OLED_SDA 22    // D4
#define OLED_SCL 23    // D5
#define OLED_ADDR 0x3C
#define INA_ADDR 0x40  // INA219 (A0, A1 lehimsiz)

Adafruit_SSD1306 oled(128, 64, &Wire, -1);
bool oledOk = false;
bool useSH1106 = false;    // hafizadan okunur
Preferences prefs;

// ---- SH1106 surucusu (cizim Adafruit tamponunda yapilir, ekrana burada gonderilir) ----
void shCmd(uint8_t c) {
  Wire.beginTransmission(OLED_ADDR);
  Wire.write(0x00);
  Wire.write(c);
  Wire.endTransmission();
}

void shInit() {
  const uint8_t seq[] = {0xAE, 0xD5, 0x80, 0xA8, 0x3F, 0xD3, 0x00, 0x40, 0xAD, 0x8B, 0xA1, 0xC8,
                         0xDA, 0x12, 0x81, 0xCF, 0xD9, 0x22, 0xDB, 0x40, 0xA4, 0xA6};
  for (uint8_t c : seq) shCmd(c);
  // ekrani temizle
  for (uint8_t p = 0; p < 8; p++) {
    shCmd(0xB0 | p); shCmd(0x00); shCmd(0x10);
    for (int i = 0; i < 132; i += 16) {
      Wire.beginTransmission(OLED_ADDR);
      Wire.write(0x40);
      for (int k = 0; k < 16 && i + k < 132; k++) Wire.write(0x00);
      Wire.endTransmission();
    }
  }
  shCmd(0xAF);
}

void shDisplay() {
  uint8_t *buf = oled.getBuffer();
  Wire.setClock(400000);
  for (uint8_t p = 0; p < 8; p++) {
    shCmd(0xB0 | p);
    shCmd(0x02);          // SH1106: 132 sutun, goruntu 2. sutundan baslar
    shCmd(0x10);
    for (int i = 0; i < 128; i += 16) {
      Wire.beginTransmission(OLED_ADDR);
      Wire.write(0x40);
      Wire.write(buf + p * 128 + i, 16);
      Wire.endTransmission();
    }
  }
}

void show() {
  if (useSH1106) shDisplay();
  else oled.display();
}

// ---- WAVEX logo bitmapleri ----
#define LOGO_ACILIS_W 128
#define LOGO_ACILIS_H 64
#define LOGO_BEKLEME_W 80
#define LOGO_BEKLEME_H 64

// LOGO_ACILIS: 128x64
const uint8_t LOGO_ACILIS[] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x0E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xA0, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x05, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x07, 0x20, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x02, 0x7C, 0x00, 0x00, 0x00, 0x00, 0x3E, 0x40, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x02, 0x3F, 0x00, 0x3F, 0xFE, 0x00, 0xFC, 0xC0, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x01, 0x8F, 0xC1, 0xFE, 0x7F, 0x83, 0xF1, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xE0, 0x18, 0x8C, 0x07, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x04, 0x01, 0xF2, 0x40, 0x82, 0x4F, 0x80, 0x60, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0xF9, 0x09, 0x10, 0x1F, 0x80, 0xC0, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x01, 0xC0, 0x7D, 0xC4, 0x93, 0x9E, 0x01, 0x80, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3C, 0x30, 0x4C, 0x3C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 0x8E, 0x11, 0x88, 0x39, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0x00, 0x04, 0x76, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x80, 0x49, 0xFC, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x22, 0x07, 0xE8, 0x13, 0xF0, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x66, 0x03, 0xE0, 0x07, 0xC0, 0x22, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x46, 0x00, 0xF0, 0x27, 0x80, 0x33, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xC7, 0x14, 0x78, 0x0F, 0x3C, 0x73, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xC7, 0x38, 0x18, 0x1C, 0x0E, 0x73, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xC7, 0x3C, 0x04, 0x10, 0x9E, 0x71, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xC7, 0x9F, 0xC0, 0x81, 0xFC, 0xF1, 0x80, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x01, 0xC7, 0x8F, 0x83, 0xE0, 0xF9, 0xE3, 0x80, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x01, 0xC7, 0xC0, 0x06, 0x30, 0x03, 0xF3, 0x80, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xE3, 0xF0, 0x05, 0xB0, 0x07, 0xE3, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xE1, 0xFE, 0x1D, 0x98, 0x3F, 0x87, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xB1, 0xFF, 0xFF, 0x9F, 0xFF, 0x87, 0x80, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x38, 0x7F, 0xDB, 0x9F, 0xFE, 0x0E, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x7E, 0x0F, 0x8B, 0x88, 0xF8, 0x3E, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x76, 0x00, 0x03, 0x90, 0x00, 0x33, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x4F, 0xE0, 0x01, 0x80, 0x03, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0xFF, 0xE9, 0x8B, 0xFF, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x09, 0xFF, 0xFD, 0x9F, 0xFF, 0x88, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0xFC, 0x9F, 0x90, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFC, 0x3F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x5E, 0x3A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x60, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x03, 0xFC, 0x02, 0x01, 0xF8, 0x00, 0x00, 0x00, 0xF1, 0xFF, 0xF1, 0xF8, 0x1E, 0x00, 0x00,
  0x00, 0x00, 0xF8, 0x02, 0x00, 0xF0, 0x10, 0x3E, 0x00, 0x70, 0xFF, 0xF0, 0xF8, 0x0C, 0x00, 0x00,
  0x00, 0x00, 0x70, 0x07, 0x00, 0x60, 0x38, 0x1C, 0x00, 0x60, 0xE0, 0x10, 0x78, 0x18, 0x00, 0x00,
  0x00, 0x00, 0x78, 0x07, 0x00, 0xC0, 0x38, 0x1E, 0x00, 0xC0, 0xE0, 0x00, 0x3C, 0x30, 0x00, 0x00,
  0x00, 0x00, 0x78, 0x0F, 0x80, 0xC0, 0x7C, 0x0E, 0x00, 0xC0, 0xE0, 0x00, 0x1E, 0x60, 0x00, 0x00,
  0x00, 0x00, 0x3C, 0x0F, 0x81, 0x80, 0x5C, 0x0F, 0x01, 0x80, 0xE0, 0x00, 0x0E, 0x60, 0x00, 0x00,
  0x00, 0x00, 0x3C, 0x1B, 0xC1, 0x80, 0xCE, 0x07, 0x01, 0x80, 0xE0, 0x00, 0x0F, 0xC0, 0x00, 0x00,
  0x00, 0x00, 0x1C, 0x19, 0xC1, 0x01, 0x8E, 0x07, 0x83, 0x00, 0xFF, 0xC0, 0x07, 0x80, 0x00, 0x00,
  0x00, 0x00, 0x1E, 0x31, 0xE3, 0x01, 0x8F, 0x03, 0x83, 0x00, 0xFF, 0xC0, 0x03, 0xC0, 0x00, 0x00,
  0x00, 0x00, 0x0E, 0x31, 0xE3, 0x03, 0x07, 0x03, 0xC6, 0x00, 0xE0, 0x40, 0x07, 0xE0, 0x00, 0x00,
  0x00, 0x00, 0x0F, 0x60, 0xF6, 0x03, 0xFF, 0x81, 0xC6, 0x00, 0xE0, 0x00, 0x0C, 0xE0, 0x00, 0x00,
  0x00, 0x00, 0x07, 0x60, 0xF6, 0x07, 0xFF, 0x81, 0xEC, 0x00, 0xE0, 0x00, 0x0C, 0xF0, 0x00, 0x00,
  0x00, 0x00, 0x07, 0xE0, 0x7C, 0x06, 0x03, 0xC0, 0xEC, 0x00, 0xE0, 0x00, 0x18, 0x78, 0x00, 0x00,
  0x00, 0x00, 0x07, 0xC0, 0x7C, 0x0C, 0x01, 0xC0, 0xF8, 0x00, 0xE0, 0x00, 0x30, 0x3C, 0x00, 0x00,
  0x00, 0x00, 0x03, 0xC0, 0x38, 0x0C, 0x01, 0xE0, 0x78, 0x00, 0xE0, 0x08, 0x60, 0x1C, 0x00, 0x00,
  0x00, 0x00, 0x03, 0x80, 0x38, 0x18, 0x00, 0xE0, 0x70, 0x00, 0xF0, 0x18, 0x60, 0x1E, 0x00, 0x00,
  0x00, 0x00, 0x01, 0x80, 0x18, 0x38, 0x00, 0xF0, 0x30, 0x01, 0xFF, 0xF1, 0xE0, 0x1F, 0x00, 0x00,
  0x00, 0x00, 0x01, 0x00, 0x10, 0x7C, 0x01, 0xF8, 0x20, 0x03, 0xFF, 0xF1, 0x00, 0x01, 0x80, 0x00,
};

// LOGO_BEKLEME: 80x64
const uint8_t LOGO_BEKLEME[] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x03, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xC0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x0E, 0xD8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1A, 0x5C, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x76, 0x6F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE4,
  0x27, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x13, 0xCC, 0x13, 0xF6, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x6F, 0x8A, 0x08, 0xFF, 0x00, 0x00, 0x3F, 0xFE, 0x00, 0x01, 0xFE, 0x14, 0x1C, 0x3F,
  0xC0, 0x03, 0xFF, 0xFF, 0xE0, 0x07, 0xFC, 0x30, 0x06, 0x0F, 0xF0, 0x1F, 0x3C, 0x3C, 0x3C, 0x0F,
  0xF0, 0x60, 0x01, 0x03, 0xF8, 0x30, 0xE1, 0x43, 0x02, 0x1F, 0xC0, 0x02, 0x40, 0x00, 0xFC, 0x02,
  0x71, 0x86, 0x40, 0x3F, 0x00, 0x04, 0x30, 0x00, 0x7E, 0x73, 0x00, 0x08, 0x9E, 0x7E, 0x00, 0x0C,
  0x18, 0x00, 0xFF, 0x08, 0x33, 0x04, 0x00, 0xFF, 0x80, 0x38, 0x0F, 0x00, 0x7F, 0x84, 0x09, 0x8C,
  0x3C, 0xFE, 0x0D, 0xF0, 0x06, 0x40, 0x1F, 0x9F, 0x19, 0x40, 0xC1, 0xFC, 0x00, 0x60, 0x03, 0x00,
  0x0F, 0xC1, 0xC0, 0x33, 0x91, 0xF0, 0x00, 0x80, 0x00, 0xC0, 0x03, 0xCC, 0xE3, 0x43, 0x31, 0xE0,
  0x03, 0xE0, 0x03, 0xC0, 0xF1, 0xE2, 0x03, 0x84, 0x43, 0xCF, 0x01, 0xC0, 0x00, 0x60, 0x1E, 0xF1,
  0xC0, 0x01, 0x87, 0xBC, 0x0E, 0x00, 0x00, 0x00, 0x0F, 0x7C, 0x31, 0x63, 0x1F, 0xF8, 0x00, 0x00,
  0x00, 0x00, 0x03, 0xFE, 0x00, 0x02, 0x3F, 0xE0, 0x03, 0x00, 0x00, 0xC1, 0x00, 0xFF, 0x38, 0x04,
  0xFF, 0x80, 0x63, 0x80, 0x01, 0xC7, 0x00, 0x3F, 0x82, 0x21, 0xFF, 0x00, 0x31, 0xC0, 0x00, 0x87,
  0x00, 0x1F, 0xC1, 0x41, 0xFC, 0x00, 0x31, 0x80, 0x01, 0x87, 0x00, 0x0F, 0xC4, 0x91, 0xF8, 0x00,
  0x30, 0xC0, 0x03, 0x87, 0x80, 0x43, 0xE0, 0x03, 0xE1, 0xA0, 0x70, 0xE0, 0x03, 0x8F, 0x87, 0x01,
  0xF0, 0x07, 0xC0, 0x78, 0x78, 0xE0, 0x01, 0x8F, 0x8F, 0x00, 0x70, 0x07, 0x00, 0x78, 0xF8, 0xC0,
  0x03, 0x87, 0x07, 0x80, 0x1C, 0x0C, 0x00, 0xF0, 0x70, 0xE0, 0x03, 0x0F, 0xC7, 0xFC, 0x00, 0x00,
  0x1F, 0xF1, 0xF8, 0x60, 0x07, 0x8F, 0xE7, 0xFE, 0x07, 0xE0, 0x3F, 0xE3, 0xF8, 0xF0, 0x07, 0x83,
  0xC7, 0xFC, 0x07, 0xF8, 0x0F, 0xD1, 0xE0, 0xF0, 0x07, 0x83, 0xF1, 0xF0, 0x0E, 0x38, 0x07, 0xC7,
  0xE0, 0xF0, 0x05, 0x87, 0xFC, 0x00, 0x0C, 0x98, 0x00, 0x1F, 0xF0, 0xD0, 0x03, 0xC3, 0xFC, 0x00,
  0x1D, 0x8C, 0x00, 0x3F, 0xE1, 0xE0, 0x03, 0xE0, 0xFF, 0xA2, 0x3D, 0x8E, 0x02, 0xFF, 0x81, 0xE0,
  0x03, 0xE0, 0xFF, 0xF4, 0xF9, 0x8F, 0x1B, 0x7F, 0x83, 0xE0, 0x02, 0x70, 0xFF, 0xFF, 0xFB, 0xA7,
  0xFD, 0xFF, 0x87, 0x20, 0x02, 0xF0, 0x1F, 0xFF, 0x77, 0x87, 0x7F, 0xF8, 0x07, 0x80, 0x00, 0xFC,
  0x3F, 0xFE, 0x77, 0x87, 0x3F, 0xFC, 0x1F, 0x80, 0x00, 0xFE, 0x01, 0xF8, 0x37, 0x86, 0x0F, 0xC0,
  0x7F, 0x80, 0x00, 0xB6, 0x00, 0x00, 0x0F, 0x84, 0x00, 0x00, 0x32, 0xC0, 0x01, 0x8F, 0xC0, 0x00,
  0x07, 0x80, 0x00, 0x03, 0xF8, 0x40, 0x01, 0x1F, 0xFE, 0x06, 0x03, 0x80, 0x24, 0x1F, 0xFC, 0x00,
  0x00, 0x1F, 0xFF, 0xFF, 0x63, 0x83, 0x7F, 0xFF, 0xFC, 0x00, 0x00, 0x1C, 0x7F, 0xFF, 0xB9, 0x86,
  0xFF, 0xFF, 0x1C, 0x00, 0x00, 0x10, 0xFF, 0x9F, 0xF9, 0x8D, 0xFE, 0xFF, 0x80, 0x00, 0x00, 0x00,
  0x01, 0xCF, 0xF0, 0x8F, 0xF9, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0xF8, 0x8F, 0xF2, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0xF8, 0x1F, 0xB0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01,
  0x3C, 0x1F, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x9E, 0x1E, 0x80, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x0E, 0x3C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0x38,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x70, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x03, 0x60, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xC0, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00,
};


// ---- Telsiz ----
#define MAGIC 0x57415658UL            // "WAVX"
const uint8_t CHANNEL = 1;
const uint8_t BCAST[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
const char* SECRET = "wavex-k1";      // panel ile ayni olmali

enum { T_STATUS = 1, T_CMD = 2, T_ACK = 3, T_HELLO = 4, T_SILENCE = 5, T_TIME = 6, T_TZ = 7,
       T_FWV = 8, T_WREQ = 9, T_WCFG = 10, T_CHG = 11 };   // v46

// v46: uzun mesaj (panelden Wi-Fi bilgisi)
struct __attribute__((packed)) MsgL {
  uint32_t magic;
  uint8_t type;
  uint8_t len;
  char txt[100];
  uint16_t sig;
};
volatile bool fwvPending = false, chgPending = false, wcfgPending = false;
volatile uint16_t fwvVer = 0;
volatile uint8_t chgCh = 0;
char wcfgTxt[101];

struct __attribute__((packed)) Msg {
  uint32_t magic;
  uint8_t type;
  uint8_t a;
  uint8_t b;
  uint16_t id;
  uint16_t sig;
};

// ---- Ayarlar ----
const unsigned long LONG_PRESS_MS = 2000;
const unsigned long STABLE_MS = 50;
const unsigned long BOOT_IGNORE_MS = 3000;
const unsigned long ACK_WAIT_MS = 700;
const int MAX_TRIES = 3;
const unsigned long LINK_LOST_MS = 15000;   // 5 Ara: 5 sn kisa kesintide yanlis sabotaj alarmi caldi
const unsigned long LINK_WARN_REPEAT_MS = 60000;   // v44: okunmamissa 1 dk sonra tek tekrar
const int LINK_WARN_MAX = 2;                       // v44: koruma acikken en fazla 2 uyari
const unsigned long ALARM_BEEP_MS = 1500;
const unsigned long SPLASH_MS = 2000;
const unsigned long MSG_SHOW_MS = 3000;
const unsigned long PAGE_BACK_MS = 20000;   // ana ekran disinda 20 sn bos kalirsa ana ekrana don
const unsigned long IDLE_OPTS[3] = {30000, 60000, 120000};
const uint8_t BRIGHT_OPTS[3] = {0xCF, 0x50, 0x10};
const unsigned long LOGO_MOVE_MS = 60000;
const unsigned long DRAW_MS = 250;
const unsigned long HELLO_MS = 3000;
const int STRONG_RSSI = -80;      // kopmadan once ortalama sinyal bundan gucluyse "PANEL KAPANDI"

// Kumandanin kendi pili (2x LiFePO4 paralel, INA219 ile olculur)
const float CAP_MAH = 1950.0f;                  // v54: OLCULDU (11-12 Aralik, tam dolu -> kapanma ~1950 mAh)
const float CHG_MA = 900.0f;                    // v54: TP5000 sarj akimi (olcum: bostan 3,56 V'a ~2,4 saat)
const float R_SHUNT = 0.1f;                     // INA219 modulundeki sont (R100)
const unsigned long INA_READ_MS = 500;          // yarim saniyede bir akim olc
const unsigned long KBAT_LOG_MS = 5000;         // seri ekrana 5 sn'de bir yaz
const int KBAT_LOW_PCT = 10;                    // bu yuzdenin altinda uyari
const int KBAT_CRIT_PCT = 5;                    // bu yuzdenin altinda sik uyari
const int KBAT_PCT_HYST = 5;                    // uyaridan cikis payi
const unsigned long KBAT_WARN_REPEAT_MS = 600000;   // %10 altinda 10 dk'da bir
const unsigned long KBAT_CRIT_REPEAT_MS = 120000;   // %5 altinda 2 dk'da bir
const int KBAT_EMPTY_MV = 2950;                 // pil bu gerilimin altina inerse yuzde en fazla %3
const int KBAT_BOOT_JUMP = 25;                  // acilista gerilim kayittan bu kadar yuksekse kapaliyken sarj edilmis say
// LiFePO4 hafif yuk altinda gerilim -> yuzde (sadece acilista, kayit yoksa kullanilir)
const int KB_MV[]  = {2900, 3000, 3100, 3150, 3200, 3230, 3250, 3260, 3280, 3300, 3320, 3350, 3400};
const int KB_PCT[] = {   0,    5,   10,   15,   25,   35,   45,   55,   65,   75,   85,   95,  100};
const int KB_N = 13;
// Panel guncellemesi: panel durum mesajinda 64 bitini yollar
const unsigned long PANEL_UPD_GRACE_MS = 120000;   // son "guncelleniyor" bilgisinden sonra 2 dk sessiz bekle

// ---- Buzzer (bloklamayan) ----
int bzLeft = 0;
bool bzOn = false;
unsigned long bzNext = 0;
int bzOnMs = 0, bzOffMs = 0;

// Sessiz mod: alarm disindaki butun bipler susar
extern bool alarming;
bool setSilent = false;

void buzStart(int n, int onMs, int offMs, bool force = false) {
  if (setSilent && !alarming && !force) return;   // force: sarj uyarisi sessizde de calar
  bzLeft = n;
  bzOnMs = onMs;
  bzOffMs = offMs;
  bzOn = true;
  digitalWrite(BUZ, HIGH);
  bzNext = millis() + onMs;
}

void buzUpdate() {
  if (bzLeft <= 0) return;
  if (millis() < bzNext) return;
  if (bzOn) {
    digitalWrite(BUZ, LOW);
    bzOn = false;
    bzLeft--;
    if (bzLeft > 0) bzNext = millis() + bzOffMs;
  } else {
    digitalWrite(BUZ, HIGH);
    bzOn = true;
    bzNext = millis() + bzOnMs;
  }
}

// ---- Telsizden gelenler (geri cagirmadan loop'a) ----
volatile bool stPending = false;
volatile uint8_t stArmed = 0, stFlags = 0;
volatile uint16_t stAlarmId = 0;
volatile int stRssi = 0;
volatile bool silPending = false;
volatile uint16_t silId = 0;
volatile bool ackPending = false;
volatile uint8_t ackResult = 0;
volatile uint16_t ackId = 0;

// ---- Durum ----
bool linkOk = false, everLinked = false;
unsigned long lastRx = 0, lastLinkWarn = 0, lastBlink = 0;
int linkWarnN = 0;         // v44: bu kopmada verilen uyari sayisi
bool blinkState = false;
bool panelArmed = false, panelBeamOk = false;
int lastRssi = 0, panelHiza = 0;
float rssiAvg = -60;
int lostKind = 0;          // 1 panel kapandi, 2 menzil disi
int alarmKind = 0;         // 0 isin kesildi, 1 panel kapandi
unsigned long lastHello = 0;
uint16_t helloSeq = 0;

bool alarming = false;
uint16_t alarmingId = 0, silencedId = 0;
unsigned long lastAlarmBeep = 0, alarmAt = 0;

// Buton (stable: HIGH = basili)
int rawLast = LOW, stable = LOW;
unsigned long rawChange = 0, pressStart = 0;
bool longFired = false, ignorePress = false;

// Komut
bool waitingCmd = false;
uint8_t cmdTarget = 1;
uint16_t cmdId = 0, nextId = 1;
int cmdTries = 0;
unsigned long lastCmdTry = 0;

// Kumanda pili
bool inaOk = false;
int inaFails = 0;
unsigned long lastInaTry = 0;
float socPct = -1;                 // pil yuzdesi (ondalikli); -1 = henuz bilinmiyor
int kbatState = 0, kbatMv = 0, kbatShown = -1, savedPct = -100;
int lowCount = 0;                    // v46: 3,10 V alti sayaci
float kbatMa = 0, kbatMaAvg = 0;
bool kbatCharging = false, kbatFull = false;
int chgRaw = -1, chgCount = 0, chgState = 0;   // 0 pilde, 1 sarjda, 2 doldu
unsigned long lastKbatRead = 0, lastKbatWarn = 0, lastKbatLog = 0;
int kbatWarnN = 0;         // v44: bu pil seviyesinde verilen uyari sayisi
unsigned long lastPanelUpd = 0;    // panelden son "guncelleniyor" bilgisi

// Ekran
unsigned long bootAt = 0, lastActivity = 0, lastDraw = 0, lastLogoMove = 0;
bool standby = false, dimmed = false;
int logoX = 24, logoStep = 8;
String msgLine1 = "", msgLine2 = "";
// Sayfalar
enum { PG_MAIN = 0, PG_HIST = 1, PG_SIG = 2, PG_BAT = 3, PG_SET = 4 };
const int PAGE_N = 5;
int page = 0;
unsigned long pageAt = 0;
int sigMin = 0, sigMax = -200;
// Ayarlar (hafizada saklanir)
int setSel = 0;                 // 0 parlaklik, 1 ekran suresi, 2 tus sesi, 3 ses, 4 halka, 5 anten, 6 cikis
bool setAntExt = true;          // true = U.FL harici anten, false = kart ustu seramik anten
int histOff = 0;                // Gecmis sayfasinda ilk gosterilen olay
uint8_t setBright = 0, setIdle = 0;
bool setClick = true;
bool setRing = true;            // guc butonu halka isigi durum gostersin mi (kapaliyken yalniz alarm)
unsigned long idleMs() { return IDLE_OPTS[setIdle]; }
unsigned long msgUntil = 0;

void applyContrast();
void startCmd(uint8_t target);

void click() {
  if (setClick && bzLeft <= 0) buzStart(1, 25, 0);
}

void goPage(int p) {
  page = p;
  pageAt = millis();
  if (p == PG_SIG) { sigMin = 0; sigMax = -200; }
  if (p == PG_SET) setSel = 0;
  if (p == PG_HIST) histOff = 0;
}

void wake() {
  lastActivity = millis();
  standby = false;
}

// ---- Olay gecmisi (bipli her olay) ----
enum { EV_ALARM = 1, EV_PANEL_OFF, EV_RANGE, EV_LINK_BACK, EV_BAT_LOW, EV_BAT_CRIT, EV_ARMED, EV_ARMED_WEAK,
       EV_DISARMED, EV_ARM_FAIL, EV_NO_REPLY, EV_UPD_FAIL, EV_REMOTE_ON, EV_REMOTE_OFF,
       EV_RST_POWER, EV_RST_BROWNOUT, EV_RST_PANIC, EV_RST_WDT, EV_RST_SW, EV_RST_OTHER, EV_CHG_FULL,
       EV_WUPD_FAIL };   // v56: sona eklendi (kayitli gecmis bozulmaz)
struct Ev { uint8_t type; uint8_t count; bool unread; uint8_t prev; unsigned long at, last; uint32_t ep; };   // prev=1: onceki acilistan; ep: gercek zaman (UTC, 0 = bilinmiyor)
const int EV_N = 20;
const unsigned long EV_MERGE_MS = 1800000UL;   // ayni olay 30 dk icinde tekrarlarsa tek satir (x2, x3...)
Ev evs[EV_N];          // evs[0] en yeni
int evCount = 0;
bool evDirty = false;            // gecmis degisti, kalici hafizaya yazilacak
unsigned long evDirtyAt = 0;
const uint8_t EV_STORE_VER = 2;   // v38: ep alani eklendi

void wake();

// ---- Gercek saat (v38) ----
#include <sys/time.h>
bool timeOk = false;               // saat telefondan/panelden alindi mi
int tzMin = 180;                   // saat dilimi (dk), Turkiye UTC+3; telefon/panel gonderir
volatile bool rxTimePending = false, rxTzPending = false;
volatile uint32_t rxEpoch = 0;
volatile int rxTz = 180;

uint32_t nowEpoch() { return timeOk ? (uint32_t)time(nullptr) : 0; }

void addEvent(uint8_t type, bool unread) {
  unsigned long now = millis();
  if (evCount > 0 && !evs[0].prev && evs[0].type == type && evs[0].unread == unread && now - evs[0].last < EV_MERGE_MS) {
    if (evs[0].count < 99) evs[0].count++;
    evs[0].last = now;
  } else {
    for (int i = (evCount < EV_N ? evCount : EV_N - 1); i > 0; i--) evs[i] = evs[i - 1];
    evs[0].type = type;
    evs[0].count = 1;
    evs[0].unread = unread;
    evs[0].prev = 0;
    evs[0].at = now;
    evs[0].last = now;
    evs[0].ep = nowEpoch();
    if (evCount < EV_N) evCount++;
  }
  if (unread) wake();
  evDirty = true;
  evDirtyAt = millis();
}

// Gecmisi kalici hafizaya yaz (loop icinden, en fazla 2 sn gecikmeyle; flash yazimi radyo islerini bolmesin)
void saveEvents() {
  evDirty = false;
  prefs.putUChar("evv", EV_STORE_VER);
  prefs.putUChar("evn", (uint8_t)evCount);
  if (evCount > 0) prefs.putBytes("evs", evs, sizeof(Ev) * evCount);
}

void handleEvStore() {
  if (!evDirty || millis() - evDirtyAt < 2000) return;
  saveEvents();
}

// v37: guncelleme ile yeniden baslarken gecen sure kaydedilir; acilista olaylarin "kac dk once" bilgisi korunur
void saveUptimeForRestart() {
  saveEvents();
  prefs.putULong("upt", millis());
  prefs.putULong("ep", nowEpoch());     // guncellemeden sonra saat kaldigi yerden devam eder
}

// Acilista: onceki gecmisi geri yukle, sonra yeniden baslama sebebini olay olarak ekle
void loadEvents() {
  int n = prefs.getUChar("evn", 0);
  if (prefs.getUChar("evv", 0) == EV_STORE_VER && n > 0 && n <= EV_N &&
      prefs.getBytesLength("evs") == sizeof(Ev) * n) {
    prefs.getBytes("evs", evs, sizeof(Ev) * n);
    evCount = n;
  }
  esp_reset_reason_t r = esp_reset_reason();
  unsigned long upt = prefs.getULong("upt", 0);
  prefs.putULong("upt", 0);
  uint32_t savedEp = prefs.getULong("ep", 0);
  prefs.putULong("ep", 0);
  tzMin = prefs.getInt("tz", 180);
  if (r == ESP_RST_SW && savedEp > 1700000000UL) {
    struct timeval tv = {(time_t)(savedEp + 3), 0};   // yeniden baslama ~3 sn
    settimeofday(&tv, nullptr);
    timeOk = true;
  }
  if (r == ESP_RST_SW && upt > 0) {
    // Guncelleme sonrasi: kapanma birkac saniye surdu; olay zamanlari yeni saate kaydirilir, "ONC" yazmaz
    for (int i = 0; i < evCount; i++) {
      if (!evs[i].prev) { evs[i].at -= upt; evs[i].last -= upt; }
    }
  } else {
    // Guc kapanip acildi: kapali kalinan sure bilinmez, eski olaylar "ONC" (onceki acilis)
    for (int i = 0; i < evCount; i++) evs[i].prev = 1;
  }
  uint8_t t; bool unread = true;
  switch (r) {
    case ESP_RST_POWERON:  t = EV_RST_POWER;    unread = false; break;   // dugmeyle acildi (normal)
    case ESP_RST_SW:       t = EV_RST_SW;       unread = false; break;   // guncelleme sonrasi
    case ESP_RST_BROWNOUT: t = EV_RST_BROWNOUT; break;
    case ESP_RST_PANIC:    t = EV_RST_PANIC;    break;
    case ESP_RST_INT_WDT: case ESP_RST_TASK_WDT: case ESP_RST_WDT: t = EV_RST_WDT; break;
    default:               t = EV_RST_OTHER;    break;
  }
  Serial.printf("Yeniden baslama sebebi: %d\n", (int)r);
  addEvent(t, unread);
}

int unreadCount() {
  int n = 0;
  for (int i = 0; i < evCount; i++) if (evs[i].unread) n++;
  return n;
}

int firstUnread() {   // en yeni okunmamis
  for (int i = 0; i < evCount; i++) if (evs[i].unread) return i;
  return -1;
}

bool hasUnreadType(uint8_t type) {   // v44: bu turden okunmamis olay var mi
  for (int i = 0; i < evCount; i++) if (evs[i].type == type && evs[i].unread) return true;
  return false;
}

void markRead(uint8_t type) {   // bu turdeki en yeni okunmamis olayi okundu say
  for (int i = 0; i < evCount; i++) if (evs[i].type == type && evs[i].unread) { evs[i].unread = false; evDirty = true; evDirtyAt = millis(); return; }
}

// Ekran yazilari: iki satir (buyuk/kucuk) ve gecmis icin kisa ad
void evText(uint8_t t, const char *&l1, const char *&l2, const char *&sh) {
  switch (t) {
    case EV_ALARM:      l1 = "ALARM";        l2 = "ISIN KESILDI";       sh = "ALARM"; break;
    case EV_PANEL_OFF:  l1 = "PANEL";        l2 = "DUYULMUYOR";         sh = "PANEL SESSIZ"; break;
    case EV_RANGE:      l1 = "MENZIL";       l2 = "DISI";               sh = "MENZIL DISI"; break;
    case EV_LINK_BACK:  l1 = "BAGLANTI";     l2 = "GERI GELDI";         sh = "BAGLANTI GELDI"; break;
    case EV_BAT_LOW:    l1 = "KUMANDA PILI"; l2 = "%10 ALTINDA";        sh = "PIL %10 ALTI"; break;
    case EV_BAT_CRIT:   l1 = "KUMANDA PILI"; l2 = "BITIYOR";            sh = "PIL BITIYOR"; break;
    case EV_ARMED:      l1 = "KORUMA";       l2 = "ACILDI";             sh = "KORUMA ACILDI"; break;
    case EV_ARMED_WEAK: l1 = "KURULDU";      l2 = "HIZA ZAYIF";         sh = "KURULDU ZAYIF"; break;
    case EV_DISARMED:   l1 = "KORUMA";       l2 = "KAPANDI";            sh = "KORUMA KAPANDI"; break;
    case EV_ARM_FAIL:   l1 = "KURULAMADI";   l2 = "ISIN YOK";           sh = "KURULAMADI"; break;
    case EV_NO_REPLY:   l1 = "PANEL CEVAP";  l2 = "VERMEDI";            sh = "CEVAP YOK"; break;
    case EV_UPD_FAIL:   l1 = "PANEL";        l2 = "DONMEDI";            sh = "PANEL DONMEDI"; break;
    case EV_REMOTE_ON:  l1 = "KORUMA ACILDI"; l2 = "(telefondan)";      sh = "TEL. ACTI"; break;
    case EV_REMOTE_OFF: l1 = "KORUMA KAPANDI"; l2 = "(telefondan)";     sh = "TEL. KAPATTI"; break;
    case EV_RST_POWER:    l1 = "KUMANDA";  l2 = "ACILDI";                sh = "ACILDI"; break;
    case EV_RST_SW:       l1 = "YENIDEN";  l2 = "BASLADI: GUNCELLEME";   sh = "RST:GUNCELLEME"; break;
    case EV_RST_BROWNOUT: l1 = "YENIDEN";  l2 = "BASLADI: GUC DUSTU";    sh = "RST:GUC DUSTU"; break;
    case EV_RST_PANIC:    l1 = "YENIDEN";  l2 = "BASLADI: YAZILIM HATA"; sh = "RST:YAZILIM"; break;
    case EV_RST_WDT:      l1 = "YENIDEN";  l2 = "BASLADI: DONMA";        sh = "RST:DONMA"; break;
    case EV_RST_OTHER:    l1 = "YENIDEN";  l2 = "BASLADI: SEBEP ?";      sh = "RST:DIGER"; break;
    case EV_CHG_FULL:     l1 = "SARJ";     l2 = "DOLDU";                 sh = "SARJ DOLDU"; break;
    case EV_WUPD_FAIL:    l1 = "GUNCELLEME"; l2 = "SONRA (WI-FI)";       sh = "WIFI GUNC YOK"; break;   // v56
    default:            l1 = "OLAY";         l2 = "";                   sh = "OLAY"; break;
  }
}

void agoText(unsigned long at, char *buf, int n, bool shortForm) {
  unsigned long s = (millis() - at) / 1000;
  if (shortForm) {
    if (s < 60) snprintf(buf, n, "%lusn", s);
    else if (s < 3600) snprintf(buf, n, "%ludk", s / 60);
    else if (s < 86400) snprintf(buf, n, "%lusa", s / 3600);
    else snprintf(buf, n, "%lugn", s / 86400);
  } else {
    if (s < 60) snprintf(buf, n, "%lu sn once", s);
    else if (s < 3600) snprintf(buf, n, "%lu dk once", s / 60);
    else if (s < 86400) snprintf(buf, n, "%lu sa %lu dk once", s / 3600, (s % 3600) / 60);
    else snprintf(buf, n, "%lu gun once", s / 86400);
  }
}

void showMsg(const char* l1, const char* l2) {
  msgLine1 = l1;
  msgLine2 = l2;
  msgUntil = millis() + MSG_SHOW_MS;
  wake();
}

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

uint16_t sigTxt(const char *t, int n) {
  uint32_t h = 2166136261u;
  for (int i = 0; i < n; i++) { h ^= (uint8_t)t[i]; h *= 16777619u; }
  for (int i = 0; SECRET[i]; i++) { h ^= (uint8_t)SECRET[i]; h *= 16777619u; }
  return (uint16_t)(h & 0xFFFF);
}

void storeMsg(const uint8_t *data, int len, int rssi) {
  if (len == (int)sizeof(MsgL)) {       // v46: panelden Wi-Fi bilgisi
    MsgL l;
    memcpy(&l, data, sizeof(MsgL));
    if (l.magic != MAGIC || l.type != T_WCFG || l.len > sizeof(l.txt)) return;
    if (l.sig != sigTxt(l.txt, l.len)) return;
    memcpy(wcfgTxt, l.txt, l.len);
    wcfgTxt[l.len] = 0;
    wcfgPending = true;
    return;
  }
  if (len != (int)sizeof(Msg)) return;
  Msg m;
  memcpy(&m, data, sizeof(Msg));
  if (m.magic != MAGIC) return;
  if (m.sig != sigOf(m.type, m.a, m.b, m.id)) return;
  if (m.type == T_STATUS) {
    stArmed = m.a;
    stFlags = m.b;
    stAlarmId = m.id;
    stRssi = rssi;
    stPending = true;
  } else if (m.type == T_ACK) {
    ackResult = m.a;
    ackId = m.id;
    ackPending = true;
  } else if (m.type == T_SILENCE) {
    silId = m.id;
    silPending = true;
  } else if (m.type == T_TIME) {
    rxEpoch = ((uint32_t)m.a << 24) | ((uint32_t)m.b << 16) | m.id;
    rxTimePending = true;
  } else if (m.type == T_TZ) {
    rxTz = (int)m.id - 1000;
    rxTzPending = true;
  } else if (m.type == T_FWV) {
    fwvVer = m.id;
    fwvPending = true;
  } else if (m.type == T_CHG) {
    chgCh = m.a;
    chgPending = true;
  }
}

#if ESP_ARDUINO_VERSION_MAJOR >= 3
void onRecv(const esp_now_recv_info_t *info, const uint8_t *data, int len) { storeMsg(data, len, info->rx_ctrl->rssi); }
#else
void onRecv(const uint8_t *mac, const uint8_t *data, int len) { storeMsg(data, len, 0); }
#endif

void sendCmd() {
  Msg m;
  m.magic = MAGIC;
  m.type = T_CMD;
  m.a = cmdTarget;
  m.b = 0;
  m.id = cmdId;
  m.sig = sigOf(m.type, m.a, m.b, m.id);
  esp_now_send(BCAST, (const uint8_t *)&m, sizeof(m));
  cmdTries++;
  lastCmdTry = millis();
  Serial.printf("Komut gonderildi: %s (no %u, deneme %d)\n", cmdTarget ? "KUR" : "KAPAT", cmdId, cmdTries);
}

void startCmd(uint8_t target) {
  cmdTarget = target;
  cmdId = nextId;
  nextId = nextId % 60000 + 1;
  cmdTries = 0;
  waitingCmd = true;
  sendCmd();
  showMsg(target ? "KURULUYOR" : "KAPATILIYOR", "...");
}

void handleRadio() {
  if (silPending) {
    noInterrupts();
    uint16_t id = silId;
    silPending = false;
    interrupts();
    lastRx = millis();
    if (alarming) {
      alarming = false;           // telefondan/panelden susturuldu (her alarm turu)
      silencedId = id;
      Serial.printf("Alarm susturuldu (panelden, #%u)\n", id);
      showMsg("ALARM", "SUSTURULDU");
    }
  }
  if (stPending) {
    noInterrupts();
    uint8_t a = stArmed, f = stFlags;
    uint16_t aid = stAlarmId;
    int rssi = stRssi;
    stPending = false;
    interrupts();

    bool hadLink = linkOk;
    lastRx = millis();
    lastRssi = rssi;
    if (rssi != 0) rssiAvg = rssiAvg * 0.7f + rssi * 0.3f;
    if (!linkOk) {
      if (everLinked) addEvent(EV_LINK_BACK, false);
      linkOk = true;
      everLinked = true;
      lostKind = 0;
      linkWarnN = 0;
      Serial.printf("Panel baglandi (sinyal %d dBm)\n", rssi);
      wake();
    }
    bool wasArmed = panelArmed;
    panelArmed = (a == 1);
    panelBeamOk = (f & 1);
    panelHiza = (f >> 2) & 7;
    bool panelAlarm = (f & 2);
    bool panelSilenced = (f & 32);
    if (f & 64) lastPanelUpd = millis();   // panel guncelleniyor
    if (wasArmed != panelArmed) {
      Serial.printf("Panel koruma: %s\n", panelArmed ? "ACIK" : "KAPALI");
      if (hadLink && !waitingCmd) addEvent(panelArmed ? EV_REMOTE_ON : EV_REMOTE_OFF, false);   // telefondan
      wake();
    }

    if (alarming && alarmKind == 0 && panelSilenced && aid == alarmingId) {
      alarming = false;            // baska yerden (telefon) susturuldu
      silencedId = aid;
      Serial.printf("Alarm #%u baska yerden susturuldu\n", aid);
      showMsg("ALARM", "SUSTURULDU");
    }
    if (panelAlarm && !panelSilenced && aid != silencedId && aid != alarmingId) {
      alarming = true;
      alarmKind = 0;
      alarmingId = aid;
      alarmAt = millis();
      lastAlarmBeep = 0;
      Serial.printf(">>> ALARM #%u (sinyal %d dBm)\n", aid, rssi);
      addEvent(EV_ALARM, true);
      wake();
    }
    if (!panelArmed && alarming && alarmKind == 0) alarming = false;
  }

  if (ackPending) {
    noInterrupts();
    uint8_t r = ackResult;
    uint16_t id = ackId;
    ackPending = false;
    interrupts();
    if (waitingCmd && id == cmdId) {
      waitingCmd = false;
      lastRx = millis();
      if (r == 1) {
        panelArmed = true;
        Serial.println("KORUMA ACILDI");
        buzStart(1, 800, 0);
        showMsg("KORUMA", "ACILDI");
        addEvent(EV_ARMED, false);
      } else if (r == 3) {
        panelArmed = true;
        Serial.println("KORUMA ACILDI - HIZA ZAYIF");
        buzStart(1, 800, 0);
        showMsg("KURULDU", "HIZA ZAYIF");
        addEvent(EV_ARMED_WEAK, false);
      } else if (r == 0) {
        panelArmed = false;
        alarming = false;
        Serial.println("KORUMA KAPANDI");
        buzStart(2, 800, 300);
        showMsg("KORUMA", "KAPANDI");
        addEvent(EV_DISARMED, false);
      } else {
        Serial.println("KURULAMADI: isin gorulmuyor");
        buzStart(1, 1500, 0);
        showMsg("KURULAMADI", "ISIN YOK");
        addEvent(EV_ARM_FAIL, false);
      }
    }
  }
}

void handleCmd() {
  if (!waitingCmd) return;
  if (millis() - lastCmdTry < ACK_WAIT_MS) return;
  if (cmdTries >= MAX_TRIES) {
    waitingCmd = false;
    Serial.println("Panel cevap vermedi");
    buzStart(6, 40, 40);
    showMsg("PANEL CEVAP", "VERMEDI");
    addEvent(EV_NO_REPLY, false);
  } else {
    sendCmd();
  }
}

void sendSilence(uint16_t id) {
  Msg m;
  m.magic = MAGIC;
  m.type = T_SILENCE;
  m.a = 0;
  m.b = 0;
  m.id = id;
  m.sig = sigOf(m.type, m.a, m.b, m.id);
  for (int i = 0; i < 3; i++) {       // onay beklemeden 3 kez yollanir; panel ayni id'yi bir kez isler
    esp_now_send(BCAST, (const uint8_t *)&m, sizeof(m));
    delay(20);
  }
}

void handleButton() {
  int raw = (digitalRead(BTN_S) == LOW) ? HIGH : LOW;
  if (raw != rawLast) {
    rawLast = raw;
    rawChange = millis();
  }
  if (millis() - rawChange >= STABLE_MS && stable != raw) {
    stable = raw;
    if (stable == HIGH) {
      // basildi
      pressStart = millis();
      longFired = false;
      ignorePress = (millis() - bootAt < BOOT_IGNORE_MS || waitingCmd);
      bool wasStandby = standby;
      wake();
      if (!ignorePress && alarming) {
        alarming = false;
        silencedId = alarmingId;
        ignorePress = true;
        if (alarmKind == 0) {
          Serial.printf("Alarm #%u susturuldu\n", alarmingId);
          sendSilence(alarmingId);
          markRead(EV_ALARM);
        } else {
          Serial.println("Panel kapandi alarmi susturuldu");
          markRead(EV_PANEL_OFF);
        }
        buzStart(1, 120, 0);
        showMsg("ALARM", "SUSTURULDU");
      } else if (wasStandby) {
        Serial.println("Ekran uyandi");
        ignorePress = true;          // uyandiran basis sayfa degistirmez
        goPage(0);
      }
    } else {
      // birakildi: kisa basis = sonraki sayfa (ayarlarda sonraki secenek)
      if (!ignorePress && !longFired && millis() >= msgUntil && firstUnread() >= 0) {
        // okunmamis olay ekranda: okundu say, siradakini goster
        int i = firstUnread();
        evs[i].unread = false;
        evDirty = true;
        evDirtyAt = millis();
        Serial.printf("Olay okundu (kalan %d)\n", unreadCount());
        click();
      } else if (!ignorePress && !longFired) {
        msgUntil = 0;
        if (page == PG_SET) {
          setSel++;
          if (setSel > 6) goPage(0);
        } else {
          goPage((page + 1) % PAGE_N);
        }
        pageAt = millis();
        click();
      }
    }
  }
  if (stable == HIGH) lastActivity = millis();
  if (stable == HIGH && !ignorePress && !longFired && millis() - pressStart >= LONG_PRESS_MS) {
    longFired = true;
    if (page == PG_MAIN) {
      Serial.println("Uzun basis: koruma komutu");
      startCmd(panelArmed ? 0 : 1);
    } else if (page == PG_SET) {
      changeSetting();
    } else if (page == PG_HIST) {
      histOff = (histOff + 4 < evCount) ? histOff + 4 : 0;   // sonraki 4 olay, sonda basa don
      pageAt = millis();
      click();
    } else {
      showMsg("KORUMA ICIN", "ANA EKRAN");
      goPage(0);
    }
  }
}

void saveSettings() {
  prefs.putUChar("bright", setBright);
  prefs.putUChar("idle", setIdle);
  prefs.putBool("click", setClick);
  prefs.putBool("silent", setSilent);
  prefs.putBool("ring", setRing);
  prefs.putBool("antext", setAntExt);
}

void changeSetting() {
  pageAt = millis();
  if (setSel == 0) { setBright = (setBright + 1) % 3; applyContrast(); }
  else if (setSel == 1) setIdle = (setIdle + 1) % 3;
  else if (setSel == 2) setClick = !setClick;
  else if (setSel == 3) setSilent = !setSilent;
  else if (setSel == 4) setRing = !setRing;
  else if (setSel == 5) {
    setAntExt = !setAntExt;
    digitalWrite(ANT_SEL, setAntExt ? HIGH : LOW);
    sigMin = 0; sigMax = -200;     // sinyal sayfasindaki en dusuk/en yuksek yeniden baslar
    Serial.printf("Anten: %s\n", setAntExt ? "HARICI (U.FL)" : "KART USTU");
  }
  else { goPage(0); return; }
  saveSettings();
  buzStart(1, 60, 0);
}

void handleAlarmSound() {
  if (!alarming) return;
  if (lastAlarmBeep == 0 || millis() - lastAlarmBeep >= ALARM_BEEP_MS) {
    lastAlarmBeep = millis();
    buzStart(3, 70, 50);
  }
}

extern bool otaActive;

// Guncelleme suruyor mu (kumandanin kendisi ya da panel): baglanti kopmasi bip caldirmaz
extern unsigned long radioResumedAt;
bool updateQuiet() {
  if (otaActive) return true;
  if (radioResumedAt != 0 && millis() - radioResumedAt < 20000) return true;   // telsiz yeni acildi, panel gelsin
  return lastPanelUpd != 0 && millis() - lastPanelUpd < PANEL_UPD_GRACE_MS;
}

void handleLink() {
  bool quiet = updateQuiet();
  if (linkOk && millis() - lastRx > LINK_LOST_MS) {
    linkOk = false;
    lastLinkWarn = millis();
    linkWarnN = 1;
    lostKind = quiet ? 3 : ((rssiAvg > STRONG_RSSI) ? 1 : 2);
    Serial.printf("Panel ile baglanti YOK: %s (son ort. sinyal %d dBm)\n",
                  lostKind == 3 ? "GUNCELLEME (sessiz)" : lostKind == 1 ? "PANEL DUYULMUYOR" : "MENZIL DISI", (int)rssiAvg);
    if (lostKind != 3) addEvent(lostKind == 1 ? EV_PANEL_OFF : EV_RANGE, true);
    if (lostKind == 3) {
      // guncelleme sirasinda kopma beklenir: ses yok
    } else if (lostKind == 1 && panelArmed) {
      alarming = true;            // koruma acikken panel birden sustu: alarm
      alarmKind = 1;
      alarmAt = millis();
      lastAlarmBeep = 0;
    } else if (bzLeft <= 0) {
      buzStart(3, 300, 200);
    }
    wake();
  }
  if (!linkOk && lostKind == 3 && !quiet) {
    // guncelleme suresi doldu, panel hala yok: artik normal uyari
    lostKind = 1;
    lastLinkWarn = millis();
    linkWarnN = 1;
    Serial.println("Guncellemeden sonra panel donmedi");
    addEvent(EV_UPD_FAIL, true);
    if (bzLeft <= 0) buzStart(3, 300, 200);
    wake();
  }
  // v44: tekrar yalniz uyari hala OKUNMAMISSA ve en fazla LINK_WARN_MAX kez
  uint8_t lostEv = (lostKind == 1) ? EV_PANEL_OFF : EV_RANGE;
  if (!linkOk && everLinked && panelArmed && !alarming && !quiet && linkWarnN < LINK_WARN_MAX &&
      hasUnreadType(lostEv) && millis() - lastLinkWarn >= LINK_WARN_REPEAT_MS) {
    lastLinkWarn = millis();
    linkWarnN++;
    Serial.println("Panel ile baglanti hala YOK");
    addEvent(lostEv, true);
    if (bzLeft <= 0) buzStart(3, 300, 200);
    wake();
  }
}

// ---- INA219 (dogrudan yazmac erisimi, ek kutuphane gerekmez) ----
bool inaWrite(uint8_t reg, uint16_t v) {
  Wire.beginTransmission(INA_ADDR);
  Wire.write(reg);
  Wire.write(v >> 8);
  Wire.write(v & 0xFF);
  return Wire.endTransmission() == 0;
}

bool inaRead(uint8_t reg, uint16_t &v) {
  Wire.beginTransmission(INA_ADDR);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((uint8_t)INA_ADDR, (uint8_t)2) != 2) return false;
  v = ((uint16_t)Wire.read() << 8) | Wire.read();
  return true;
}

bool inaInit() {
  // 16 V aralik, sont +-80 mV (0,1 Ohm ile 800 mA'e kadar), 128 ornek ortalama, surekli olcum
  inaOk = inaWrite(0x00, 0x0FFF);
  inaFails = 0;
  Serial.println(inaOk ? "INA219 bulundu" : "HATA: INA219 bulunamadi (SDA/SCL/VCC kontrol et)");
  return inaOk;
}

int mvToPct(int mv) {
  if (mv <= KB_MV[0]) return 0;
  if (mv >= KB_MV[KB_N - 1]) return 100;
  for (int i = 1; i < KB_N; i++) {
    if (mv <= KB_MV[i]) {
      return KB_PCT[i - 1] + (long)(mv - KB_MV[i - 1]) * (KB_PCT[i] - KB_PCT[i - 1]) / (KB_MV[i] - KB_MV[i - 1]);
    }
  }
  return 100;
}

int batPercent() {
  return kbatShown;
}

// TP5000 durumu: 0 pilde, 1 sarjda, 2 doldu. Ust uste 3 ayni okuma gerekir.
void readChargeState() {
  bool c = digitalRead(CHG_PIN) == LOW;
  bool d = digitalRead(FULL_PIN) == LOW;
  int s = 0;
  if (c && !d) s = 1;
  else if (d && !c) s = 2;          // ikisi birden LOW = sarj karti beslemesiz, pilde say
  if (s == chgRaw) {
    if (chgCount < 3) chgCount++;
  } else {
    chgRaw = s;
    chgCount = 1;
  }
  if (chgCount >= 3 && chgState != chgRaw) {
    chgState = chgRaw;
    Serial.printf("Sarj durumu: %s\n", chgState == 1 ? "SARJ OLUYOR" : chgState == 2 ? "DOLDU" : "PILDE");
    if (chgState != 0) wake();
  }
}

// ---- Sarj takibi gerilimle (v33) ----
// TP5000'in CHRG/STDBY uclari bagli degil ve modul 4,2 V ayarinda (LiFePO4 icin 3,6 V olmaliydi), kendi durmaz.
// Kumanda ACIKKEN pil gerilimi izlenir; dolunca kullanici USB'yi elle cikarir.
const int KCHG_ON_MV = 3430;        // dinlenen LiFePO4 bunu gecmez: ustu = USB'den sarj oluyor
const int KFULL_MV = 3540;          // v56: sarjda olculen bu degerin ustunde ... (tavan 3565-3580 mV, inisler 3535-3540)
const unsigned long KFULL_MS = 2400000UL;   // v48: ... 40 dk kalirsa pil DOLU
unsigned long fullSince = 0;        // v48
unsigned long fullHiAt = 0;         // v54: esigin ustundeki son okuma
const unsigned long KFULL_GAP_MS = 360000UL;   // v56: 6 dk hic esige cikmazsa sayac sifirlanir (inisler 1-4 dk)
bool chgDone = false;               // v48: bu sarjda dolu oldu
const int KCHG_ABS_MAX_MV = 3800;   // v42: olculen bu degerde her durumda uyari (guvenlik siniri)
const int KCHG_OFS_DEFAULT = 150;   // v42: fark bilinmiyorsa (sarjda acildi) varsayilan kablo/yay farki
int chgOffset = KCHG_OFS_DEFAULT;   // v42: fis takilinca olculen gerilim sicramasi (mV)
const int KCHG_DROP_MV = 30;        // uyaridan sonra tepe gerilimden bu kadar dusus = USB cikarildi
const int KUSB_DIRECT_MV = 4500;    // bunun ustu = XIAO dogrudan USB'den besleniyor (pil degil): uyari yok
const unsigned long KCHG_BEEP_MS = 10000;
bool chgStop = false;               // "USB'YI CIKAR" uyarisi suruyor
int chgHiCount = 0, chgDropCount = 0, chgPeakMv = 0;
unsigned long lastChgBeep = 0;
// v41: fis takma/cekme gerilim sicramasindan anlasilir
const int KCHG_JUMP_MV = 25;        // takinca gerilim bu kadar birden yukselir, cekince duser
float vBase = 0;                    // sarj yokken yavas ortalama (~10 sn)
float vChgAvg = 0;                  // sarjdayken yavas ortalama
int plugCount = 0, unplugCount = 0;
bool chgFirstRead = true;
unsigned long chgScreenUntil = 0;   // takinca 5 sn sarj ekrani
int emptyCount = 0;                 // 2,95 V alti ust uste okuma (0,5 sn'de bir)
int chgHiRest = 0;                  // v55: sarj yok sayilirken 3,43 V ustu ust uste okuma
unsigned long lastUnplugAt = 0;     // v55: son fis cekilme zamani
const unsigned long KCHG_UNPLUG_HOLD_MS = 600000UL;   // v55: cekildikten sonra 10 dk gerilim kurali yok
// v56: sabit gerilim evresinde dusus once supheli: sarj karti dolu pilde kesip yeniden baslar (12 Aralik kaydi)
const int KCV_MV = 3500;            // ortalama bunun ustundeyse sabit gerilim evresi
const unsigned long KSUSPECT_MS = 300000UL;   // 5 dk geri gelmezse fis cekildi
unsigned long suspectAt = 0;        // dusus ani (0 = yok)
float suspectSoc = -1;              // dusus anindaki yuzde
int dipCount = 0;                   // bu sarjda gecen dusus sayisi

void chargeUnplugged(unsigned long at) {
  kbatCharging = false;
  unplugCount = 0;
  vBase = kbatMv;
  chgScreenUntil = 0;
  chgDone = false;
  fullSince = 0;
  suspectAt = 0;
  dipCount = 0;
  lastUnplugAt = at;               // v55
  buzStart(1, 90, 0);
  Serial.printf("SARJ: fis cekildi (%d mV)\n", kbatMv);
}

void updateChargeByVoltage(unsigned long now) {
  bool usbDirect = kbatMv >= KUSB_DIRECT_MV;
  if (usbDirect) {
    kbatCharging = false;
    plugCount = unplugCount = 0;
  } else if (chgFirstRead) {
    kbatCharging = kbatMv >= KCHG_ON_MV;      // acilista: 3,43 V ustu = sarjda acildi
    chgOffset = KCHG_OFS_DEFAULT;
    vBase = vChgAvg = kbatMv;
  } else if (!kbatCharging) {
    if (kbatMv - vBase >= KCHG_JUMP_MV) plugCount++;
    else plugCount = 0;
    // v55: yavas yukselen sarj (bitmis pilde sarjla acilinca) -> 10 sn 3,43 V ustu = sarjda
    if (kbatMv >= KCHG_ON_MV && (lastUnplugAt == 0 || millis() - lastUnplugAt > KCHG_UNPLUG_HOLD_MS)) chgHiRest++;
    else chgHiRest = 0;
    if (chgHiRest >= 20 && !otaActive && plugCount < 2) {
      kbatCharging = true;
      chgHiRest = 0;
      chgOffset = KCHG_OFS_DEFAULT;
      vChgAvg = kbatMv;
      chgScreenUntil = millis() + 5000;
      buzStart(1, 90, 0);
      wake();
      Serial.printf("SARJ: gerilimden anlasildi (%d mV)\n", kbatMv);
    } else if (plugCount >= 2 && !otaActive) {       // fis takildi
      kbatCharging = true;
      plugCount = 0;
      chgOffset = constrain((int)(kbatMv - vBase), 20, 300);   // v42: kablo/yay farki
      vChgAvg = kbatMv;
      chgScreenUntil = millis() + 5000;
      buzStart(1, 90, 0);
      wake();
      Serial.printf("SARJ: fis takildi (%d mV, taban %.0f)\n", kbatMv, vBase);
    } else if (plugCount == 0) {
      vBase = vBase * 0.95f + kbatMv * 0.05f;
    }
  } else if (!chgStop) {
    if (vChgAvg - kbatMv >= KCHG_JUMP_MV) unplugCount++;
    else unplugCount = 0;
    if (suspectAt) {                            // v56: supheli dusus izleniyor
      if (kbatMv >= vChgAvg - KCHG_JUMP_MV) {   // gerilim geri geldi: fis takili, sarj karti kesip basladi
        suspectAt = 0;
        unplugCount = 0;
        if (dipCount < 999) dipCount++;
        Serial.printf("SARJ: dusus gecti, fis takili (%d mV, dusus %d)\n", kbatMv, dipCount);
      } else if (millis() - suspectAt >= KSUSPECT_MS) {   // 5 dk geri gelmedi: fis cekildi
        if (!chgDone && suspectSoc >= 0) socPct = suspectSoc;
        chargeUnplugged(suspectAt);
      }
    } else if (unplugCount >= 2 && !otaActive && vChgAvg >= KCV_MV) {   // v56: sabit gerilimde dusus -> supheli
      suspectAt = millis();
      suspectSoc = socPct;
      Serial.printf("SARJ: dusus (%d mV, ortalama %.0f): 5 dk izleniyor\n", kbatMv, vChgAvg);
    } else if (unplugCount >= 2 && !otaActive) {     // fis cekildi
      chargeUnplugged(millis());
    } else if (unplugCount == 0) {
      vChgAvg = vChgAvg * 0.9f + kbatMv * 0.1f;
    }
  }
  chgFirstRead = false;
  if (!chgStop) {
    // v48: sarj karti 3,6 V'ta kendisi durur; uyari yalniz guvenlik siniri asilirsa (yanlis/bozuk kart)
    if (!usbDirect && kbatMv >= KCHG_ABS_MAX_MV) chgHiCount++;
    else chgHiCount = 0;
    if (chgHiCount >= 3) {          // ust uste 3 okuma (1,5 sn)
      chgStop = true;
      chgPeakMv = kbatMv;
      chgDropCount = 0;
      lastChgBeep = 0;
      wake();
      Serial.printf("GUVENLIK: sarj gerilimi cok yuksek (%d mV) -> USB'yi cikar!\n", kbatMv);
    }
  } else {
    if (kbatMv > chgPeakMv) chgPeakMv = kbatMv;
    if (usbDirect || kbatMv <= chgPeakMv - KCHG_DROP_MV) chgDropCount++;
    else chgDropCount = 0;
    if (chgDropCount >= 3) {
      chgStop = false;
      chgHiCount = 0;
      kbatCharging = false;
      vBase = kbatMv;
      unplugCount = plugCount = 0;
      lastUnplugAt = millis();          // v55
      suspectAt = 0;                    // v56
      Serial.printf("SARJ: USB cikarildi (%d mV)\n", kbatMv);
      showMsg("USB", "CIKARILDI");
      buzStart(1, 120, 0);
    } else if (lastChgBeep == 0 || now - lastChgBeep >= KCHG_BEEP_MS) {
      lastChgBeep = now;
      if (!alarming && bzLeft <= 0) buzStart(3, 400, 200, true);   // sessiz modda da calar
      wake();
    }
  }
}

// v48: DOLU tespiti (sarjda 3,56 V ustu 40 dk = sabit gerilim evresinin sonu)
void updateFull(unsigned long now) {
  if (!kbatCharging || chgStop) { fullSince = 0; fullHiAt = 0; kbatFull = false; return; }
  if (kbatMv >= KFULL_MV) {
    fullHiAt = now;
    if (fullSince == 0) fullSince = now;
    if (!chgDone && now - fullSince >= KFULL_MS) {
      chgDone = true;
      socPct = 100;
      savedPct = -100;
      addEvent(EV_CHG_FULL, false);
      Serial.printf("SARJ DOLDU (%d mV, %lu dk)\n", kbatMv, (now - fullSince) / 60000UL);
    }
  } else if (!chgDone && fullSince != 0 && now - fullHiAt > KFULL_GAP_MS) {
    fullSince = 0;                  // v54: yalniz uzun dusus sifirlar (telsiz anlik dususu degil)
  }
  kbatFull = chgDone;
}

void handleOwnBattery() {
  if (millis() - lastKbatRead < INA_READ_MS) return;
  unsigned long now = millis();
  float dt = (lastKbatRead == 0) ? 0 : (now - lastKbatRead) / 1000.0f;
  lastKbatRead = now;


  if (!inaOk) {
    if (now - lastInaTry >= 10000) { lastInaTry = now; inaInit(); }
    if (!inaOk) return;
  }
  uint16_t sh, bus;
  if (!inaRead(0x01, sh) || !inaRead(0x02, bus)) {
    if (++inaFails >= 6) { inaOk = false; Serial.println("HATA: INA219 cevap vermiyor"); }
    return;
  }
  inaFails = 0;
  kbatMa = fabsf((int16_t)sh * 0.01f / R_SHUNT);   // 10 uV/bit; yon onemsiz (kablo ters de olsa dogru)
  kbatMv = (bus >> 3) * 4;                         // 4 mV/bit
  kbatMaAvg = (kbatMaAvg <= 0) ? kbatMa : kbatMaAvg * 0.95f + kbatMa * 0.05f;
  updateChargeByVoltage(now);
  updateFull(now);

  if (socPct < 0) {
    // Acilis: hafizadaki yuzde, gerekirse gerilimle duzeltilir
    float saved = prefs.getFloat("soc", -1);
    int vPct = mvToPct(kbatMv);
    if (kbatFull) socPct = 100;
    else if (kbatCharging) socPct = (saved >= 0) ? saved : 50;
    else if (saved < 0) socPct = vPct;
    else if (vPct >= saved + KBAT_BOOT_JUMP) socPct = vPct;   // kapaliyken sarj edilmis
    else socPct = saved;
    Serial.printf("Pil acilis: kayit %.1f, gerilim %d mV (%%%d) -> %%%.1f\n", saved, kbatMv, vPct, socPct);
  } else if (kbatFull) {
    socPct = 100;
  } else if (kbatCharging) {
    if (!chgStop) {
      socPct += (CHG_MA - kbatMa) * dt / 3600.0f / CAP_MAH * 100.0f;
      if (socPct > 95) socPct = 95;   // v48: tahmini; %100 yalniz DOLU ile
    }
    if (socPct > 99) socPct = 99;
  } else {
    socPct -= kbatMa * dt / 3600.0f / CAP_MAH * 100.0f;
  }
  // v41: dusuk gerilim ancak 30 sn surerse (guncellemedeki anlik dusus sayilmaz)
  if (!kbatCharging && !kbatFull && !otaActive && kbatMv > 1000 && kbatMv < KBAT_EMPTY_MV) emptyCount++;
  else emptyCount = 0;
  if (emptyCount >= 60 && socPct > 3) socPct = 3;
  // v46: pilde 3,10 V alti = bitmeye yakin; yuzde %10'u gecmez (30 sn surerse)
  if (!kbatCharging && !kbatFull && !otaActive && kbatMv > 1000 && kbatMv < 3100) lowCount++;
  else lowCount = 0;
  if (lowCount >= 60 && socPct > 10) socPct = 10;
  if (socPct < 0) socPct = 0;
  if (socPct > 100) socPct = 100;
  kbatShown = (int)(socPct + 0.5f);
  if (kbatShown >= 100 && !kbatFull && kbatCharging) kbatShown = 99;

  // Hafizaya yaz (her 1 puanlik degisimde)
  if (abs(kbatShown - savedPct) >= 1) {
    savedPct = kbatShown;
    prefs.putFloat("soc", socPct);
  }

  // Uyari durumu: 0 yok, 1 = %10 alti, 2 = %5 alti (geri donus icin pay)
  int newState = kbatState;
  if (kbatCharging || kbatFull) newState = 0;
  else if (kbatShown < KBAT_CRIT_PCT) newState = 2;
  else if (kbatShown < KBAT_LOW_PCT) newState = (kbatState == 2 && kbatShown < KBAT_CRIT_PCT + KBAT_PCT_HYST) ? 2 : 1;
  else if (kbatState >= 1 && kbatShown < KBAT_LOW_PCT + KBAT_PCT_HYST) newState = kbatState;
  else newState = 0;

  if (now - lastKbatLog >= KBAT_LOG_MS) {
    lastKbatLog = now;
    Serial.printf("Kumanda pil: %d mV, %.0f mA (ort %.0f), %%%.1f%s | panel sinyal: %d dBm%s\n", kbatMv, kbatMa,
                  kbatMaAvg, socPct, kbatCharging ? " SARJDA" : kbatFull ? " DOLU" : "", lastRssi,
                  linkOk ? "" : " (baglanti yok)");
  }

  bool changed = (newState != kbatState);
  kbatState = newState;
  if (changed) kbatWarnN = 0;
  unsigned long rep = (kbatState == 2) ? KBAT_CRIT_REPEAT_MS : KBAT_WARN_REPEAT_MS;
  int kbatMax = (kbatState == 2) ? 2 : 1;                       // v44: %5 alti 2 kez, %10 alti 1 kez
  uint8_t kbatEv = (kbatState == 1) ? EV_BAT_LOW : EV_BAT_CRIT;
  bool kbatRepeat = !changed && kbatWarnN < kbatMax && hasUnreadType(kbatEv) && now - lastKbatWarn >= rep;
  if (kbatState > 0 && !otaActive && (changed || kbatRepeat)) {
    lastKbatWarn = now;
    kbatWarnN++;
    if (bzLeft <= 0 && !alarming) buzStart(4, 120, 120);   // 4 kisa bip
    showMsg("KUMANDA PILI", kbatState == 1 ? "%10 ALTINDA" : "BITIYOR");
    addEvent(kbatState == 1 ? EV_BAT_LOW : EV_BAT_CRIT, true);
    Serial.println("UYARI: Kumanda pili azaliyor, sarj et");
  }
}

// Telefondan ya da panelden gelen saati uygula (v38)
void handleTimeMsg() {
  if (rxTzPending) {
    rxTzPending = false;
    int t = rxTz;
    if (t >= -720 && t <= 840 && t != tzMin) { tzMin = t; prefs.putInt("tz", tzMin); }
  }
  if (!rxTimePending) return;
  rxTimePending = false;
  uint32_t ep = rxEpoch;
  if (ep < 1700000000UL) return;
  long diff = timeOk ? (long)ep - (long)time(nullptr) : 0;
  if (!timeOk || diff > 2 || diff < -2) {
    struct timeval tv = {(time_t)ep, 0};
    settimeofday(&tv, nullptr);
  }
  if (!timeOk) {
    timeOk = true;
    // Saat gelmeden once (bu acilista) olan olaylar: geriye dogru hesapla
    unsigned long nowMs = millis();
    for (int i = 0; i < evCount; i++) {
      if (!evs[i].prev && evs[i].ep == 0) evs[i].ep = ep - (nowMs - evs[i].at) / 1000;
    }
    evDirty = true;
    evDirtyAt = millis();
    Serial.printf("Saat alindi: %lu (dilim %+d dk)\n", (unsigned long)ep, tzMin);
  }
}

// Olayin zamani: gercek saat varsa "22:15" (bugun) / "03.12" (eski) ya da uzun "3 Ara 22:15";
// yoksa eski usul "kac dk once" ya da "ONC"
void evWhen(int i, char *buf, int n, bool shortForm) {
  if (evs[i].ep > 1700000000UL) {
    static const char *AY[12] = {"Oca", "Sub", "Mar", "Nis", "May", "Haz", "Tem", "Agu", "Eyl", "Eki", "Kas", "Ara"};
    time_t lt = (time_t)evs[i].ep + tzMin * 60;
    struct tm e;
    gmtime_r(&lt, &e);
    if (shortForm) {
      bool today = false;
      if (timeOk) {
        time_t nl = time(nullptr) + tzMin * 60;
        struct tm nw;
        gmtime_r(&nl, &nw);
        today = (nw.tm_year == e.tm_year && nw.tm_yday == e.tm_yday);
      }
      if (today) snprintf(buf, n, "%02d:%02d", e.tm_hour, e.tm_min);
      else snprintf(buf, n, "%02d.%02d", e.tm_mday, e.tm_mon + 1);
    } else {
      snprintf(buf, n, "%d %s %02d:%02d", e.tm_mday, AY[e.tm_mon], e.tm_hour, e.tm_min);
    }
    return;
  }
  if (evs[i].prev) snprintf(buf, n, shortForm ? "ONC" : "onceki acilista");
  else agoText(evs[i].at, buf, n, shortForm);
}

void handleHello() {
  if (otaActive) return;   // guncellemede telsiz kapali
  if (millis() - lastHello < HELLO_MS) return;
  lastHello = millis();
  int p = batPercent();
  Msg m;
  m.magic = MAGIC;
  m.type = T_HELLO;
  m.a = (p < 0) ? 255 : (uint8_t)p;
  int mvc = (inaOk && kbatMv > 2500) ? (kbatMv - 2500) / 5 : 0;   // v45: pil voltaji
  m.b = (uint8_t)constrain(mvc, 0, 255);
  m.id = ++helloSeq;
  m.sig = sigOf(m.type, m.a, m.b, m.id);
  esp_now_send(BCAST, (const uint8_t *)&m, sizeof(m));
}

// LED parlakligi 0 (sonuk) .. 255 (tam). PWM ile surulur.
void ledOut(int lvl) {
  if (lvl < 0) lvl = 0;
  if (lvl > 255) lvl = 255;
  ledcWrite(LED, 255 - lvl);
}

// Koruma acikken: ruzgar turbini ikaz lambasi gibi. Sonuk bekler, 3 sn'de bir ~1 sn icinde parlayip soner.
const int BREATH_PERIOD_MS = 3000, BREATH_RISE_MS = 1000, BREATH_DIM = 6;
int breathLevel() {
  unsigned long t = millis() % BREATH_PERIOD_MS;
  if (t >= (unsigned long)BREATH_RISE_MS) return BREATH_DIM;
  float s = sinf(3.14159265f * (float)t / BREATH_RISE_MS);   // 0 -> 1 -> 0
  return BREATH_DIM + (int)((255 - BREATH_DIM) * s * s);
}

void handleLed() {
  if (alarming) {
    ledOut(255);
  } else if (firstUnread() >= 0) {
    unsigned long t = millis() % 2000;
    ledOut((t < 100 || (t >= 250 && t < 350)) ? 255 : 0);
  } else if (!linkOk) {
    if (millis() - lastBlink >= 500) {
      lastBlink = millis();
      blinkState = !blinkState;
    }
    ledOut(blinkState ? 255 : 0);
  } else if (!panelArmed) {
    ledOut((millis() % 3000) < 100 ? 255 : 0);
  } else {
    ledOut(breathLevel());
  }
}

// ---- Guc butonu halka isigi (D8, PWM) ----
// Acik: sonuk. Koruma acik: 5 sn'de bir 2 kez parlar. Baglanti yok: 5 sn'de bir 3 kez parlar.
// Pil %10 alti: yavas yanip soner. Sarjda: surekli yanar. ALARM / USB'YI CIKAR: hizli yanip soner.
// Ayarlarda kapaliysa yalniz ALARM ve USB'YI CIKAR'da yanar.
const int RING_DIM = 80;
void ringOut(int lvl) {
  if (lvl < 0) lvl = 0;
  if (lvl > 255) lvl = 255;
  ledcWrite(RING, lvl);
}

void handleRing() {
  unsigned long t = millis();
  if (alarming || chgStop) { ringOut((t % 300) < 150 ? 255 : 0); return; }
  if (!setRing) { ringOut(0); return; }
  if (kbatCharging) { ringOut(255); return; }
  if (kbatState > 0) { ringOut((t % 2000) < 1000 ? 255 : 0); return; }
  if (!linkOk) {
    unsigned long p = t % 5000;
    ringOut((p < 100 || (p >= 250 && p < 350) || (p >= 500 && p < 600)) ? 255 : RING_DIM);   // 3 parlama
    return;
  }
  if (panelArmed) {
    unsigned long p = t % 5000;
    ringOut((p < 150 || (p >= 350 && p < 500)) ? 255 : RING_DIM);   // 2 parlama
    return;
  }
  ringOut(RING_DIM);
}

const char *FW_NAME = "kumandac6";
const int FW_VER = 56;
bool otaBlocked() { return false; }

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
uint32_t otaSize = 0, otaWritten = 0, otaLastAck = 0;
unsigned long otaLastData = 0;

const int OTA_BUF = 16384;
uint8_t otaBuf[OTA_BUF];
volatile int obHead = 0, obTail = 0;
volatile bool obOverflow = false;
volatile uint32_t otaRxBytes = 0;   // v51: Bluetooth'tan gelen toplam bayt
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
    else if (s.startsWith("TIME ")) {          // telefondan: "TIME <epoch UTC> <saat dilimi dk>"
      int sp = s.indexOf(' ', 5);
      rxEpoch = (uint32_t)strtoul(s.substring(5, sp > 0 ? sp : s.length()).c_str(), nullptr, 10);
      rxTimePending = true;
      if (sp > 0) { rxTz = s.substring(sp + 1).toInt(); rxTzPending = true; }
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
    otaRxBytes += n;   // v51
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

// ---- Panel telsizi (ESP-NOW) acma / durdurma (v39) ----
// Guncelleme sirasinda radyo yalniz Bluetooth'a birakilir; boylece guncelleme kesilmez.
bool radioPaused = false;
unsigned long radioResumedAt = 0;

// ---- ESP-NOW uzun menzil (LR) modu (v40) ----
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

bool espNowStart() {
  if (esp_now_init() != ESP_OK) return false;
  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, BCAST, 6);
  peer.channel = 0;          // v45: telsiz hangi kanaldaysa
  peer.ifidx = WIFI_IF_STA;
  peer.encrypt = false;
  esp_now_add_peer(&peer);
  peerLongRange();
  esp_now_register_recv_cb(onRecv);
  return true;
}

void radioPause() {
  // v43: telsiz KAPATILMAZ (esp_wifi_stop C6'da Bluetooth guncellemesini bozuyordu); yalniz nabiz gonderimi durur
  if (radioPaused) return;
  radioPaused = true;
  // v47: panel mesaj alicisi KAPATILMAZ (v45'te kapatiliyordu; telefondan guncelleme bozuldu)
  // v49: guncellemede uzun menzil (LR) alma modu kapanir; telsiz Bluetooth'a daha cok zaman ayirir
  esp_wifi_set_protocol(WIFI_IF_STA, WIFI_PROTOCOL_11B | WIFI_PROTOCOL_11G | WIFI_PROTOCOL_11N);
  Serial.println("Guncelleme: kumanda nabzi ve panel mesajlari durduruldu");
}

void radioResume() {
  if (!radioPaused) return;
  radioPaused = false;
  radioLongRange();   // v49: uzun menzil geri
  esp_now_register_recv_cb(onRecv);
  radioResumedAt = millis();
  Serial.println("Panel telsizi yeniden acildi");
}

void otaStop(const char *why) {
  bool was = otaActive;
  if (otaActive) Update.abort();
  otaActive = false;
  radioResume();
  Serial.printf("Guncelleme durdu: %s\n", why);
  if (was) {   // v51: sebep ekranda ve hafizada
    String d = String(why) + " " + String(otaRxBytes / 1024) + "/" + String(otaWritten / 1024) + "KB";
    prefs.putString("otaWhy", d);
    showMsg("DURDU", d.c_str());
    msgUntil = millis() + 60000UL;
  }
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
      otaRxBytes = 0;   // v51
      if (otaSize > 0 && Update.begin(otaSize)) {
        otaActive = true;
        radioPause();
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
      saveUptimeForRestart();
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

class KSrvCb : public BLEServerCallbacks {
  void onConnect(BLEServer *s) { Serial.println("Telefon baglandi (guncelleme)"); }
  void onDisconnect(BLEServer *s) { BLEDevice::startAdvertising(); }
};

void setupBle() {
  BLEDevice::init("WAVEX-Kumanda");
  BLEDevice::setPower(ESP_PWR_LVL_P9, ESP_BLE_PWR_TYPE_DEFAULT);
  BLEDevice::setPower(ESP_PWR_LVL_P9, ESP_BLE_PWR_TYPE_ADV);
  BLEDevice::setPower(ESP_PWR_LVL_P9, ESP_BLE_PWR_TYPE_SCAN);
  BLEDevice::setMTU(517);
  BLEServer *srv = BLEDevice::createServer();
  srv->setCallbacks(new KSrvCb());
  setupOtaService(srv);
  BLEDevice::getAdvertising()->setScanResponse(true);
  BLEDevice::startAdvertising();
}

// ---- Ekran cizimi ----
void setDim(bool d) {
  if (d == dimmed) return;
  dimmed = d;
  applyContrast();
}

void applyContrast() {
  uint8_t c = dimmed ? 0x01 : BRIGHT_OPTS[setBright];
  if (useSH1106) { shCmd(0x81); shCmd(c); }
  else { oled.ssd1306_command(SSD1306_SETCONTRAST); oled.ssd1306_command(c); }
}

void centerText(const char* s, int y, int size) {
  oled.setTextSize(size);
  int w = strlen(s) * 6 * size;
  int x = (128 - w) / 2;
  if (x < 0) x = 0;
  oled.setCursor(x, y);
  oled.print(s);
}

// v41: kucuk simsek (6x8), ust satirda sarj isareti
void drawBoltSmall(int x, int y) {
  oled.drawLine(x + 4, y, x + 1, y + 4, SSD1306_WHITE);
  oled.drawLine(x + 1, y + 4, x + 4, y + 4, SSD1306_WHITE);
  oled.drawLine(x + 4, y + 4, x + 1, y + 8, SSD1306_WHITE);
  oled.drawPixel(x + 5, y, SSD1306_WHITE);
}

// v41: fis takilinca 5 sn sarj ekrani (telefondaki gibi): dolan pil + simsek + yuzde
void drawChargeScreen() {
  int p = batPercent();
  if (p < 0) p = 0;
  // pil govdesi
  oled.drawRoundRect(34, 4, 56, 28, 3, SSD1306_WHITE);
  oled.drawRoundRect(35, 5, 54, 26, 2, SSD1306_WHITE);
  oled.fillRect(90, 12, 4, 12, SSD1306_WHITE);
  // dolum: mevcut seviyeden doluya kadar yavasca dolup basa doner
  const int IW = 48;                                   // ic genislik
  int lvl = IW * p / 100;
  int step = (millis() / 300) % 6;                     // 6 adim, ~1,8 sn'de bir tur
  int w = lvl + (IW - lvl) * step / 5;
  if (w > 0) oled.fillRect(38, 8, w, 20, SSD1306_WHITE);
  // simsek: siyah dolgu + beyaz kenar (dolu ve bos kisimda gorunur)
  oled.fillTriangle(66, 6, 55, 19, 63, 19, SSD1306_BLACK);
  oled.fillTriangle(61, 17, 70, 17, 57, 30, SSD1306_BLACK);
  oled.drawLine(66, 6, 55, 19, SSD1306_WHITE);
  oled.drawLine(55, 19, 61, 19, SSD1306_WHITE);
  oled.drawLine(61, 17, 70, 17, SSD1306_WHITE);
  oled.drawLine(70, 17, 57, 30, SSD1306_WHITE);
  oled.drawLine(66, 6, 63, 17, SSD1306_WHITE);
  char buf[8];
  snprintf(buf, sizeof(buf), "%%%d", p);
  centerText(buf, 36, 2);
  centerText("Sarj oluyor", 56, 1);
}

void drawStatus() {
  char buf[24];
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  if (linkOk) snprintf(buf, sizeof(buf), "PANEL %ddBm", lastRssi);
  else snprintf(buf, sizeof(buf), "PANEL YOK");
  oled.print(buf);
  int p = batPercent();
  if (kbatFull) snprintf(buf, sizeof(buf), "DOLU %%100");
  else if (kbatCharging) snprintf(buf, sizeof(buf), "%%%d", p < 0 ? 0 : p);
  else if (p >= 0) snprintf(buf, sizeof(buf), "PIL %%%d", p);
  else snprintf(buf, sizeof(buf), "PIL --");
  int bx = 128 - strlen(buf) * 6;
  oled.setCursor(bx, 0);
  oled.print(buf);
  if (kbatCharging && !kbatFull) drawBoltSmall(bx - 8, 0);   // v41: sarjda simsek
  oled.drawFastHLine(0, 10, 128, SSD1306_WHITE);

  if (panelArmed) {
    centerText("KORUMA", 16, 2);
    centerText("ACIK", 34, 2);
    oled.drawFastHLine(0, 53, 128, SSD1306_WHITE);
    centerText(panelBeamOk ? "ISIN VAR" : "ISIN YOK", 56, 1);
    return;
  }
  // Koruma kapali: hizalama gostergesi
  centerText("KORUMA KAPALI", 13, 1);
  oled.setTextSize(1);
  oled.setCursor(0, 32);
  oled.print("HIZA");
  for (int i = 0; i < 5; i++) {
    int x = 32 + i * 19, h = 5 + i * 4, y = 46 - h;
    if (i < panelHiza) oled.fillRect(x, y, 15, h + 1, SSD1306_WHITE);
    else oled.drawRect(x, y, 15, h + 1, SSD1306_WHITE);
  }
  oled.drawFastHLine(0, 50, 128, SSD1306_WHITE);
  char lb[16];
  if (panelHiza >= 3) snprintf(lb, sizeof(lb), "%d/5 IYI", panelHiza);
  else if (panelHiza >= 1) snprintf(lb, sizeof(lb), "%d/5 ZAYIF", panelHiza);
  else snprintf(lb, sizeof(lb), "ISIN YOK");
  centerText(lb, 54, 1);
}

void pageDots() {
  for (int i = 0; i < PAGE_N; i++) {
    int x = 128 - (PAGE_N - i) * 7;
    if (i == page) oled.fillCircle(x, 60, 2, SSD1306_WHITE);
    else oled.drawCircle(x, 60, 2, SSD1306_WHITE);
  }
}

void drawSignal() {
  char buf[24];
  centerText("SINYAL", 0, 1);
  oled.drawFastHLine(0, 10, 128, SSD1306_WHITE);
  if (!linkOk) {
    centerText("PANEL YOK", 26, 2);
    pageDots();
    return;
  }
  int r = lastRssi;
  if (r != 0) {
    if (r < sigMin || sigMin == 0) sigMin = r;
    if (r > sigMax) sigMax = r;
  }
  snprintf(buf, sizeof(buf), "%d dBm", r);
  centerText(buf, 15, 2);
  const char* q = r >= -45 ? "MUKEMMEL" : r >= -60 ? "COK IYI" : r >= -70 ? "IYI" : r >= -80 ? "ZAYIF" : "KOPMA SINIRI";
  centerText(q, 33, 1);
  // cubuk: -95 bos, -35 dolu
  int w = constrain((r + 95) * 2, 0, 120);
  oled.drawRect(4, 43, 120, 6, SSD1306_WHITE);
  oled.fillRect(4, 43, w, 6, SSD1306_WHITE);
  oled.setTextSize(1);
  oled.setCursor(0, 56);
  if (sigMax > -200) { snprintf(buf, sizeof(buf), "%d/%d", sigMin, sigMax); oled.print(buf); }
  pageDots();
}

void drawBattery() {
  char buf[24];
  centerText("PIL", 0, 1);
  oled.drawFastHLine(0, 10, 128, SSD1306_WHITE);
  int p = batPercent();
  if (p >= 0) snprintf(buf, sizeof(buf), "%%%d", p);
  else snprintf(buf, sizeof(buf), "--");
  centerText(buf, 15, 2);
  oled.setTextSize(1);
  oled.setCursor(0, 34);
  if (inaOk) snprintf(buf, sizeof(buf), "%d.%02d V  %d mA", kbatMv / 1000, (kbatMv % 1000) / 10, (int)(kbatMaAvg + 0.5f));
  else snprintf(buf, sizeof(buf), "Olcum yok (INA219)");
  oled.print(buf);
  oled.setCursor(0, 44);
  oled.print(kbatFull ? "Durum: DOLDU" : kbatCharging ? "Durum: SARJ OLUYOR" : "Durum: PILDE");
  oled.setCursor(0, 56);
  if (inaOk && !kbatCharging && !kbatFull && kbatMaAvg > 5 && socPct >= 0) {
    int h = (int)(socPct / 100.0f * CAP_MAH / kbatMaAvg);
    snprintf(buf, sizeof(buf), "Kalan: ~%d sa", h);
    oled.print(buf);
  } else if (kbatCharging && !kbatFull) {   // v56: DOLU sayaci ve gecen dusus sayisi
    int m = fullSince ? (int)((millis() - fullSince) / 60000UL) : 0;
    snprintf(buf, sizeof(buf), "Dolu %d/40dk d%d", m, dipCount);
    oled.print(buf);
  }
  pageDots();
}

// Liste ekranlari (Ayarlar, Gecmis) icin ortak cizimler (v35)
void listHeader(const char *title, const char *right) {
  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(2, 1);
  oled.print(title);
  oled.setCursor(126 - (int)strlen(right) * 6, 1);
  oled.print(right);
  oled.drawFastHLine(0, 11, 128, SSD1306_WHITE);
}

// Sagda ince kaydirma cubugu: toplam satir, gorunen satir, ilk gorunen
void listScrollbar(int total, int visible, int top) {
  if (total <= visible) return;
  for (int y = 14; y < 62; y += 3) oled.drawPixel(125, y, SSD1306_WHITE);   // noktali yol
  int h = 48 * visible / total;
  if (h < 6) h = 6;
  int maxTop = total - visible;
  if (top > maxTop) top = maxTop;
  int y = 14 + (48 - h) * top / maxTop;
  oled.fillRect(124, y, 3, h, SSD1306_WHITE);
}

// Bir liste satiri: solda ad, sagda deger; secili satir yuvarlak koseli ters renk
void listRow(int r, const char *label, const char *value, bool sel) {
  int y = 14 + r * 12;
  if (sel) {
    oled.fillRoundRect(1, y, 120, 11, 2, SSD1306_WHITE);
    oled.setTextColor(SSD1306_BLACK);
  }
  oled.setCursor(4, y + 2);
  oled.print(label);
  if (value && value[0]) {
    oled.setCursor(118 - (int)strlen(value) * 6, y + 2);
    oled.print(value);
  }
  oled.setTextColor(SSD1306_WHITE);
}

void drawSettings() {
  char ver[8];
  snprintf(ver, sizeof(ver), "v%d", FW_VER);
  listHeader("AYARLAR", ver);
  const char* bn[3] = {"YUKSEK", "ORTA", "DUSUK"};
  const char* in[3] = {"30 SN", "1 DK", "2 DK"};
  const int N = 7;
  const char *lab[N] = {"Parlaklik", "Ekran suresi", "Tus sesi", "Ses", "Halka isigi", "Anten", "Cikis"};
  const char *val[N] = {bn[setBright], in[setIdle], setClick ? "ACIK" : "KAPALI", setSilent ? "SESSIZ" : "NORMAL",
                        setRing ? "ACIK" : "KAPALI", setAntExt ? "HARICI" : "KART", ">"};
  int top = (setSel <= 3) ? 0 : setSel - 3;   // secili satir hep gorunur, liste kayar
  for (int r = 0; r < 4 && top + r < N; r++) listRow(r, lab[top + r], val[top + r], top + r == setSel);
  listScrollbar(N, 4, top);
}

void drawChargeStop() {
  char buf[24];
  oled.fillRect(0, 0, 128, 64, SSD1306_WHITE);
  oled.setTextColor(SSD1306_BLACK);
  centerText("USB'YI", 2, 2);
  centerText("CIKAR", 20, 2);
  snprintf(buf, sizeof(buf), "Pil: %d.%02d V", kbatMv / 1000, (kbatMv % 1000) / 10);
  centerText(buf, 42, 1);
  centerText("Sarj gerilimi yuksek!", 54, 1);
  oled.setTextColor(SSD1306_WHITE);
}

void drawAlarm() {
  char buf[24];
  oled.fillRect(0, 0, 128, 64, SSD1306_WHITE);
  oled.setTextColor(SSD1306_BLACK);
  centerText("ALARM", 4, 3);
  centerText(alarmKind == 0 ? "ISIN KESILDI" : "PANEL DUYULMUYOR", 32, 1);
  unsigned long s = (millis() - alarmAt) / 1000;
  if (s < 60) snprintf(buf, sizeof(buf), "%lu sn once", s);
  else snprintf(buf, sizeof(buf), "%lu dk once", s / 60);
  centerText(buf, 43, 1);
  centerText("Susturmak: bas", 55, 1);
  oled.setTextColor(SSD1306_WHITE);
}

void drawLinkLost() {
  char buf[24];
  if (!everLinked) {
    centerText("BAGLANTI", 6, 2);
    centerText("YOK", 24, 2);
    centerText("Panel bekleniyor", 48, 1);
    return;
  }
  if (lostKind == 3) {
    centerText("GUNCELLEME", 4, 2);
    centerText("Panel bekleniyor", 30, 1);
    centerText("Bekleyin", 44, 1);
  } else if (lostKind == 1) {
    centerText("PANEL", 2, 2);
    centerText("DUYULMUYOR", 20, 2);
    centerText("Kapandi ya da sinyal?", 40, 1);
  } else {
    centerText("MENZIL", 2, 2);
    centerText("DISI", 20, 2);
    centerText("Panele yaklas", 40, 1);
  }
  unsigned long s = (millis() - lastRx) / 1000;
  if (s < 60) snprintf(buf, sizeof(buf), "Son: %lu sn once", s);
  else snprintf(buf, sizeof(buf), "Son: %lu dk once", s / 60);
  centerText(buf, 54, 1);
}

void drawMessage() {
  oled.drawRect(0, 0, 128, 64, SSD1306_WHITE);
  int s1 = (msgLine1.length() * 12 <= 124) ? 2 : 1;
  int s2 = (msgLine2.length() * 12 <= 124) ? 2 : 1;
  centerText(msgLine1.c_str(), 14, s1);
  centerText(msgLine2.c_str(), 36, s2);
}

void drawUnread() {
  int i = firstUnread();
  if (i < 0) return;
  const char *l1, *l2, *sh;
  evText(evs[i].type, l1, l2, sh);
  char buf[28];
  oled.fillRect(0, 0, 128, 10, SSD1306_WHITE);
  oled.setTextColor(SSD1306_BLACK);
  snprintf(buf, sizeof(buf), "OKUNMAMIS %d", unreadCount());
  centerText(buf, 1, 1);
  oled.setTextColor(SSD1306_WHITE);
  centerText(l1, 14, strlen(l1) * 12 <= 124 ? 2 : 1);
  centerText(l2, 32, 1);
  evWhen(i, buf, sizeof(buf), false);
  if (evs[i].count > 1) {
    char b2[32];
    snprintf(b2, sizeof(b2), "%s x%d", buf, evs[i].count);
    centerText(b2, 43, 1);
  } else {
    centerText(buf, 43, 1);
  }
  centerText("Bas: okundu", 55, 1);
}

void drawHistory() {
  char buf[28], ago[12], cnt[8];
  snprintf(cnt, sizeof(cnt), "%d", evCount);
  listHeader("GECMIS", cnt);
  if (evCount == 0) {
    centerText("Olay yok", 32, 1);
    return;
  }
  if (histOff >= evCount) histOff = 0;   // uzun basis 4 olay asagi iner, sonda basa doner
  for (int r = 0; r < 4 && histOff + r < evCount; r++) {
    int i = histOff + r;
    const char *l1, *l2, *sh;
    evText(evs[i].type, l1, l2, sh);
    evWhen(i, ago, sizeof(ago), true);
    if (evs[i].count > 1) snprintf(buf, sizeof(buf), "%c%-5s %s x%d", evs[i].unread ? '*' : ' ', ago, sh, evs[i].count);
    else snprintf(buf, sizeof(buf), "%c%-5s %s", evs[i].unread ? '*' : ' ', ago, sh);
    buf[20] = 0;                         // 20 karakter: kaydirma cubuguna degmez
    oled.setCursor(0, 14 + r * 12 + 2);
    oled.print(buf);
  }
  listScrollbar(evCount, 4, histOff);
}

void drawOta() {
  char buf[16];
  centerText("GUNCELLENIYOR", 6, 1);
  snprintf(buf, sizeof(buf), "%%%d", otaPercent());
  centerText(buf, 20, 2);
  oled.drawRect(4, 42, 120, 10, SSD1306_WHITE);
  oled.fillRect(6, 44, (116 * otaPercent()) / 100, 6, SSD1306_WHITE);
  centerText("Kapatma!", 55, 1);
}

void drawStandby() {
  // Logo her zaman ortada (kisik parlaklikta)
  oled.drawBitmap((128 - LOGO_BEKLEME_W) / 2, 0, LOGO_BEKLEME, LOGO_BEKLEME_W, LOGO_BEKLEME_H, SSD1306_WHITE);
}

void handleDisplay() {
  if (!oledOk) return;
  if (millis() - lastDraw < (otaActive ? 1000UL : DRAW_MS)) return;   // guncellemede ekran saniyede bir
  lastDraw = millis();

  if (millis() - bootAt < SPLASH_MS) return;   // acilis logosu ekranda

  bool hasUnread = firstUnread() >= 0;
  if (alarming || chgStop || !linkOk || waitingCmd || millis() < msgUntil) lastActivity = millis();
  if (page != 0 && millis() - pageAt >= PAGE_BACK_MS && stable != HIGH) goPage(0);
  if (hasUnread) standby = false;   // okunmamis olay varken logo ekranina gecme (sure dolunca sadece kisilir)
  else if (!standby && millis() - lastActivity >= idleMs()) {
    standby = true;
    lastLogoMove = millis();
  }

  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  if (otaActive) {
    setDim(false);
    standby = false;
    lastActivity = millis();
    drawOta();
  } else if (alarming) {
    setDim(false);
    drawAlarm();
  } else if (chgStop) {
    setDim(false);
    standby = false;
    drawChargeStop();
  } else if (millis() < chgScreenUntil) {   // v41: fis takilinca 5 sn
    setDim(false);
    standby = false;
    lastActivity = millis();
    drawChargeScreen();
  } else if (millis() < msgUntil) {
    setDim(false);
    drawMessage();
  } else if (hasUnread) {
    setDim(millis() - lastActivity >= idleMs());
    drawUnread();
  } else if (standby) {
    setDim(true);
    drawStandby();
  } else if (!linkOk && page == PG_MAIN) {   // v33: diger sayfalar baglanti yokken de acilir
    setDim(false);
    drawLinkLost();
  } else {
    setDim(false);
    if (page == PG_HIST) drawHistory();
    else if (page == PG_SIG) drawSignal();
    else if (page == PG_BAT) drawBattery();
    else if (page == PG_SET) drawSettings();
    else drawStatus();
  }
  show();
}

// ---- v45: kanal arama (panel Wi-Fi'a baglaninca modemin kanalina gecer) ----
const uint8_t CH_ORDER[] = {1, 6, 11, 2, 3, 4, 5, 7, 8, 9, 10, 12, 13};
const unsigned long CH_HUNT_AFTER_MS = 4000;   // bu kadar panel duyulmazsa aramaya basla
const unsigned long CH_DWELL_MS = 1100;        // her kanalda bekleme (panel saniyede bir yayinlar)
uint8_t curCh = CHANNEL, savedCh = CHANNEL;
int chIdx = -1;                                // -1 = once kayitli kanal
unsigned long chHopAt = 0;
bool chHunting = false;

void setRadioCh(uint8_t c) {
  if (c < 1 || c > 13) c = CHANNEL;
  esp_wifi_set_channel(c, WIFI_SECOND_CHAN_NONE);
  curCh = c;
}

void handleChannel() {
  if (otaActive || radioPaused) return;
  unsigned long now = millis();
  bool heard = lastRx != 0 && now - lastRx < CH_HUNT_AFTER_MS;
  if (heard) {
    if (chHunting) {
      chHunting = false;
      Serial.printf("Panel %d. kanalda bulundu\n", curCh);
    }
    if (curCh != savedCh) { savedCh = curCh; prefs.putUChar("ch", savedCh); }
    return;
  }
  if (now - bootAt < CH_HUNT_AFTER_MS) return;
  if (!chHunting) { chHunting = true; chIdx = -1; chHopAt = now; Serial.println("Panel duyulmuyor: kanal araniyor"); }
  if (now - chHopAt < CH_DWELL_MS) return;
  chHopAt = now;
  uint8_t next;
  do {
    chIdx++;
    if (chIdx >= (int)sizeof(CH_ORDER)) chIdx = -1;
    next = (chIdx < 0) ? savedCh : CH_ORDER[chIdx];
  } while (chIdx >= 0 && next == savedCh);     // kayitli kanal listede tekrar denenmez
  setRadioCh(next);
}

// ---- v46: Wi-Fi'dan kendini guncelleme ----
#include <HTTPUpdate.h>
#include <WiFiClientSecure.h>
const unsigned long WUPD_RETRY_MS = 1800000;   // olmazsa yarim saat sonra
unsigned long wupdLastTry = 0, wreqAt = 0;
unsigned long wupdDrawAt = 0;

void wupdProgress(int cur, int total) {
  otaSize = total;
  otaWritten = cur;
  if (oledOk && millis() - wupdDrawAt > 500) {
    wupdDrawAt = millis();
    oled.clearDisplay();
    drawOta();
    show();
  }
}

// v56: baglanti kopma sebebi (ESP-IDF kodu: 201 ag bulunamadi, 15/204 el sikisma, 2/202 kimlik, 200 isaret kayip...)
volatile uint8_t wDiscReason = 0;
void onWifiDisc(WiFiEvent_t e, WiFiEventInfo_t info) { wDiscReason = info.wifi_sta_disconnected.reason; }

// v56: verilen kanalda (0 = butun kanallar) baglanmayi dener
bool wifiTry(const String &ss, const String &pw, int ch, unsigned long ms) {
  wDiscReason = 0;
  WiFi.begin(ss.c_str(), pw.c_str(), ch);
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < ms) delay(200);
  bool ok = WiFi.status() == WL_CONNECTED;
  Serial.printf("Wi-Fi denemesi kanal %d: %s (%lu ms, sebep %u)\n", ch, ok ? "BAGLANDI" : "olmadi", millis() - t0, wDiscReason);
  return ok;
}

void doWifiUpdate() {
  String t = String(wcfgTxt);
  int tab = t.indexOf('\t');
  if (tab < 0) return;
  String ss = t.substring(0, tab), pw = t.substring(tab + 1);
  int ch = curCh;              // v56: panel modemin kanalinda; kumanda da o kanalda
  Serial.printf("Wi-Fi'dan guncelleme: v%d -> v%u, ag %s, kanal %d\n", FW_VER, fwvVer, ss.c_str(), ch);
  radioPause();
  otaActive = true;            // ekran "GUNCELLENIYOR", bip/uyari yok
  otaSize = 1; otaWritten = 0;
  wupdProgress(0, 1);
  wifi_event_id_t evId = WiFi.onEvent(onWifiDisc, ARDUINO_EVENT_WIFI_STA_DISCONNECTED);
  String why = "", where = "";   // v56: sebep / kanal ve sinyal
  bool ok = wifiTry(ss, pw, ch, 15000);
  uint8_t r1 = wDiscReason;
  if (!ok) {                   // kanal ipucuyla olmadiysa bir kez de tam taramayla
    WiFi.disconnect(false, false);
    delay(200);
    ok = wifiTry(ss, pw, 0, 15000);
  }
  if (ok) {
    int rs = WiFi.RSSI();
    WiFiClientSecure c;
    c.setInsecure();
    httpUpdate.rebootOnUpdate(false);
    httpUpdate.onProgress(wupdProgress);
    t_httpUpdate_return r = httpUpdate.update(c, "https://wavextrucks.github.io/wavex/fw/kumandac6.bin");
    if (r == HTTP_UPDATE_OK) {
      Serial.println("Wi-Fi guncellemesi tamam, yeniden basliyor");
      saveUptimeForRestart();
      delay(500);
      ESP.restart();
    }
    Serial.printf("Wi-Fi guncellemesi olmadi: %s\n", httpUpdate.getLastErrorString().c_str());
    why = "INDIRME " + String(httpUpdate.getLastError());
    where = "k" + String(WiFi.channel()) + " " + String(rs) + "dBm";
  } else {
    uint8_t r = wDiscReason ? wDiscReason : r1;
    // agi tek kanalda ara: gercekten yayinda mi, sinyali ne
    WiFi.disconnect(false, false);
    delay(200);
    int n = WiFi.scanNetworks(false, false, false, 300);
    int fr = 0, fc = 0;
    for (int i = 0; i < n; i++) if (WiFi.SSID(i) == ss && (fr == 0 || WiFi.RSSI(i) > fr)) { fr = WiFi.RSSI(i); fc = WiFi.channel(i); }
    WiFi.scanDelete();
    if (r == 201 || (fr == 0 && r == 0)) why = "AG YOK";
    else if (r == 2 || r == 15 || r == 202 || r == 203 || r == 204 || r == 205) why = "SIFRE/EL " + String(r);
    else if (r) why = "KOPTU " + String(r);
    else why = "ZAMAN ASIMI";
    where = "k" + String(ch);
    if (fr) where += " ag k" + String(fc) + " " + String(fr) + "dBm";
    else where += " ag gorulmedi";
    Serial.println("Wi-Fi'a baglanamadi");
  }
  WiFi.removeEvent(evId);
  WiFi.disconnect(false, false);
  delay(100);
  setRadioCh(savedCh);
  otaActive = false;
  radioResume();
  Serial.printf("Wi-Fi guncelleme sebebi: %s %s\n", why.c_str(), where.c_str());
  prefs.putString("wwhy", why + " " + where);   // v56: son sebep hafizada
  addEvent(EV_WUPD_FAIL, false);
  why = "GUNC: " + why;
  showMsg(why.c_str(), where.c_str());
  msgUntil = millis() + 60000UL;  // v56: sebep 60 sn ekranda
}

void handleWifiUpdate() {
  unsigned long now = millis();
  if (chgPending) {
    chgPending = false;
    uint8_t c = chgCh;
    if (c >= 1 && c <= 13 && c != curCh) {
      setRadioCh(c);
      savedCh = c;
      prefs.putUChar("ch", c);
      Serial.printf("Panel kanal degistirdi: %d\n", c);
    }
  }
  if (fwvPending) {
    fwvPending = false;
    bool batOk = kbatCharging || kbatFull || kbatShown >= 25 || !inaOk;
    if (fwvVer > FW_VER && !otaActive && !panelArmed && !alarming && !waitingCmd && batOk &&
        (wupdLastTry == 0 || now - wupdLastTry >= WUPD_RETRY_MS)) {
      wupdLastTry = now;
      wreqAt = now;
      wcfgPending = false;
      for (int i = 0; i < 3; i++) {
        Msg m;
        m.magic = MAGIC; m.type = T_WREQ; m.a = 0; m.b = 0; m.id = (uint16_t)FW_VER;
        m.sig = sigOf(m.type, m.a, m.b, m.id);
        esp_now_send(BCAST, (const uint8_t *)&m, sizeof(m));
        delay(30);
      }
      Serial.printf("Yeni surum v%u var: panelden Wi-Fi bilgisi istendi\n", fwvVer);
    }
  }
  if (wcfgPending) {
    wcfgPending = false;
    if (wreqAt && now - wreqAt < 15000 && !otaActive) { wreqAt = 0; doWifiUpdate(); }
  }
}

void setup() {
  Serial.begin(115200);
  // Harici U.FL anten: once anten anahtarini ac, sonra harici antene gec
  pinMode(ANT_RF_EN, OUTPUT);
  digitalWrite(ANT_RF_EN, LOW);
  delay(100);
  pinMode(ANT_SEL, OUTPUT);
  digitalWrite(ANT_SEL, HIGH);

  pinMode(LED, OUTPUT);
  ledcAttach(LED, 5000, 8);   // LED PWM ile (koruma acikken yavas parlama)
  ledOut(0);
  pinMode(RING, OUTPUT);
  ledcAttach(RING, 5000, 8);  // guc butonu halka isigi PWM ile
  ringOut(0);
  pinMode(BUZ, OUTPUT);
  digitalWrite(BUZ, LOW);
  pinMode(BTN_S, INPUT_PULLUP);
  pinMode(CHG_PIN, INPUT_PULLUP);
  pinMode(FULL_PIN, INPUT_PULLUP);

  // Ekran tipi: hafizadan oku; acilista buton 3 sn basili tutulursa degistir
  prefs.begin("wavex", false);
  useSH1106 = prefs.getBool("sh1106", false);
  setBright = prefs.getUChar("bright", 0) % 3;
  setIdle = prefs.getUChar("idle", 0) % 3;
  setClick = prefs.getBool("click", true);
  setSilent = prefs.getBool("silent", false);
  setRing = prefs.getBool("ring", true);
  setAntExt = prefs.getBool("antext", true);
  digitalWrite(ANT_SEL, setAntExt ? HIGH : LOW);
  loadEvents();
  if (digitalRead(BTN_S) == LOW) {
    unsigned long t0 = millis();
    while (digitalRead(BTN_S) == LOW && millis() - t0 < 3000) delay(10);
    if (millis() - t0 >= 3000) {
      useSH1106 = !useSH1106;
      prefs.putBool("sh1106", useSH1106);
      for (int i = 0; i < 2; i++) { digitalWrite(BUZ, HIGH); delay(120); digitalWrite(BUZ, LOW); delay(120); }
      Serial.printf("Ekran tipi degistirildi: %s\n", useSH1106 ? "SH1106" : "SSD1306");
    }
  }

  Wire.begin(OLED_SDA, OLED_SCL);
  oledOk = oled.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
  inaInit();
  lastInaTry = millis();
  if (oledOk) {
    if (useSH1106) shInit();
    oled.clearDisplay();
    oled.drawBitmap(0, 0, LOGO_ACILIS, LOGO_ACILIS_W, LOGO_ACILIS_H, SSD1306_WHITE);
    show();
  } else {
    Serial.println("HATA: ekran bulunamadi (baglantilari kontrol et)");
  }

  randomSeed(esp_random());
  nextId = 1 + random(50000);
  if (oledOk) applyContrast();

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  radioLongRange();
  savedCh = prefs.getUChar("ch", CHANNEL);     // v45: son bilinen panel kanali
  if (savedCh < 1 || savedCh > 13) savedCh = CHANNEL;
  setRadioCh(savedCh);
  if (!espNowStart()) {
    Serial.println("HATA: ESP-NOW baslatilamadi");
    bool e = false;
    while (true) { e = !e; ledOut(e ? 255 : 0); delay(100); }
  }
  setupBle();

  int8_t txGuc = 0;
  esp_wifi_get_max_tx_power(&txGuc);
  Serial.printf("ESP-NOW yayin gucu: %.1f dBm\n", txGuc / 4.0);

  bootAt = millis();
  lastActivity = millis();
  Serial.println();
  Serial.printf("WAVEX Kumanda C6 v%d hazir (ekran: %s, tip: %s, reset nedeni: %d). Panel bekleniyor...\n", FW_VER,
                oledOk ? "VAR" : "YOK", useSH1106 ? "SH1106" : "SSD1306", (int)esp_reset_reason());
}

void loop() {
  // v45: GUNCELLEMEDE YALNIZ GUNCELLEME: pil olcumu, buzzer, isik, kanal arama, panel mesajlari durur;
  // ekran saniyede bir yalniz ilerlemeyi gosterir. (Kullanici istegi, 9 Aralik.)
  // v47: v45'teki 'guncellemede yalniz guncelleme' kisa yolu kaldirildi (telefondan guncellemeyi bozuyordu)
  handleChannel();
  handleWifiUpdate();
  handleRadio();
  handleButton();
  handleCmd();
  handleAlarmSound();
  handleLink();
  handleHello();
  handleTimeMsg();
  handleOta();
  buzUpdate();
  handleOwnBattery();
  handleLed();
  handleRing();
  handleEvStore();
  handleDisplay();
}
