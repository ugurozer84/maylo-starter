# Maylo Starter

[English README](README.md)

**Maylo ile konuşmak ister misin?** Ayrı [Realtime sesli önizlemeye](README.voice.md#türkçe) göz at. Aşağıdaki Starter çevrimdışı kalır.

**3D baskıyla yaptığım Maylo masaüstü robotunun, M5Stack CoreS3’te çalışan dokunmatik yüzü.**

▶ **[Orijinal Maylo’yu videoda izle](https://www.instagram.com/p/Dgq3Ph1IAJE/)** · Video tam prototipi gösteriyor. Bu depoda yalnızca bağımsız yüz yazılımı var.

## Maylo nasıl başladı?

Maylo’yu bir masaüstü robotu olarak yaptım ve gövdesini 3D yazıcıda bastım. Karakterini en çok gözleri veriyor: merakla bakıyor, göz kırpıyor, uykusu gelmiş gibi gözlerini kısıyor. SİGD’nin AI-06 atölyesinin açılış filminde de Maylo’ya yer verdim.

İlk açık kaynak sürümde yüz animasyonlarını ayrı bir projeye çıkardım. Böylece CoreS3’ü olan biri gövde basmadan, Wi-Fi’ye bağlanmadan veya hesap açmadan deneyebilir. Kendi ifadeni ya da dilini eklemek istersen kodun neresinden başlayacağın da aşağıda.

## Neler yapabiliyor?

- Yüzüne dokunarak yedi animasyon arasında geçiş yap: nötr, mutlu, meraklı, göz kırpan, uykulu, kalpli ve düşünen.
- Ekranın altındaki düğmeyle **Türkçe** ve **İngilizce** arasında geçiş yap. İlk açılış dili Türkçe; dil seçimi cihazda saklanır.
- Tamamen çevrimdışı çalışır. Ağ bağlantısı, mikrofon, hoparlör ve servo kullanılmaz.

3D baskı dosyaları ve tam robot yazılımı bu sürüme dahil değil.

## Kurulum

1. **M5Stack CoreS3** (StackChan K151’in kontrol kartı) ve bir USB veri kablosu kullan.
2. Arduino IDE’de Espressif **esp32** kart paketini kur (**3.3.12** ile derlendi). Kütüphane Yöneticisi’nden **M5Unified 0.2.25** ve **M5GFX 0.2.32** sürümlerini ekle.
3. [MayloStarter.ino](MayloStarter/MayloStarter.ino) dosyasını aç, **M5Stack-CoreS3** kartını seç ve derle. Cihazda denemek için mevcut yazılımını yedekle, USB portunu seç ve **Yükle**’ye bas.
4. Ekrana dokunup ifadeleri dene. Dili değiştirip cihazı yeniden başlatarak seçimin saklandığını kontrol edebilirsin.

Bağımlılıklar kuruluysa Arduino CLI ile derlemek için:

```sh
arduino-cli compile --fqbn esp32:esp32:m5stack_cores3 MayloStarter
```

## Kodu nereden değiştirebilirim?

- [MayloRobotEyes.h](MayloStarter/MayloRobotEyes.h): Göz çizimleri ve animasyonlar. Dokununca hangi sırayla gösterileceklerini ana dosyadaki ifade listesi belirler.
- [Language.h](MayloStarter/Language.h): Türkçe ve İngilizce metinler, dokunma alanlarının eşlemesi.
- [MayloStarter.ino](MayloStarter/MayloStarter.ino): Ekran, dokunma ve dil tercihini kaydetme işlemleri.

## Neleri doğruladık?

Kod CoreS3 hedefi için derlendi. Bilgisayardaki testler dil değiştirmeyi, seçimin saklanmasını, dokunma ve yeniden başlatma akışını benzetimle doğruladı. Bu sürümün fiziksel cihazda ekran ve dokunma testi henüz yapılmadı. Kararlı sürüm cihaz üzerinde test edilip yayın için onaylandığında bu dokümantasyon güncellenecek. Hazır firmware dosyası yok; kaynak kodu yayımlanıyor. Test komutları [İngilizce README’de](README.md#what-was-tested).

## Lisans

Maylo Starter [MIT Lisansı](LICENSE) ile yayımlanıyor. Göz animasyonları orijinal Maylo projesinden uyarlandı. M5Unified ve M5GFX ayrı MIT lisanslı bağımlılıklar; yazı tipi M5GFX’ten geliyor. Ayrı görsel, ses veya yazı tipi dosyası dağıtılmıyor.
