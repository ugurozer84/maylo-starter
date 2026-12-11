# Maylo Voice Preview

[English](#english) · [Türkçe](#türkçe)

## English

Maylo Voice adds real speech-to-speech to the Maylo face on the **M5Stack CoreS3**. Ask a short question using the robot’s microphone and hear the answer through its speaker. The eyes indicate listening, waiting, and speaking. The original [offline Starter](README.md) remains unchanged.

**How it works:** CoreS3 streams captured audio to your laptop over USB after you end a turn. A local Python bridge sends mono PCM16 at 24 kHz to the [OpenAI Realtime API](https://developers.openai.com/api/docs/guides/realtime-conversations) over a TLS WebSocket. The bridge receives the model’s audio and sends it back over USB. The device itself needs no Wi-Fi or cloud credentials. Each turn is independent; this preview does not do continuous listening, interruptions, tools, or OpenClaw commands.

### Run it

1. Back up your existing firmware. Connect the CoreS3 over USB and close Arduino’s Serial Monitor. In Arduino IDE, use **esp32 3.3.12**, **M5Unified 0.2.25**, and **M5GFX 0.2.32** (the compile-tested versions). Select **M5Stack-CoreS3** and enable **USB CDC On Boot** if the IDE exposes that setting. Upload [MayloVoice.ino](MayloVoice/MayloVoice.ino) to the intended board.
2. On your computer, use Python **3.10+**. Run the following in the repository root; on Windows use `.venv\Scripts\python.exe` instead of `.venv/bin/python`.

   ```sh
   python3 -m venv .venv
   .venv/bin/python -m pip install -r voice-bridge/requirements.txt
   .venv/bin/python -m serial.tools.list_ports
   ```

3. Set `OPENAI_API_KEY` in the shell environment **locally** using your own API project. Do not put it into the sketch, README, or a commit. Then run (replace the port with your own, e.g. `COM3` on Windows):

   ```sh
   .venv/bin/python voice-bridge/bridge.py --port /dev/cu.usbmodem1234
   ```

   The default is `gpt-realtime-2.1`; use `--model` with a Realtime model enabled for your API project if needed. API usage can incur charges.
4. Tap **Talk/Konuş**, ask a short question, and tap **Send/Gönder**. Recording stops automatically after at most eight seconds. The device defaults to Turkish; use the language button to switch the UI and the reply language.

**Privacy:** There’s no always-on listening. Each submitted utterance is sent to OpenAI. The bridge does not save audio to disk or log it, and it opens no inbound network port. There are no bundled credentials, remote-control integrations, or compiled binaries.

**Preview status:** The sketch compiles for CoreS3. Automated tests exercise the host bridge’s USB framing and Realtime event handling with mocks, not a live API or hardware. An on-device microphone → API → speaker smoke test is still pending for this public build. The existing [prototype video](https://www.instagram.com/p/Dgq3Ph1IAJE/) shows the original robot, not a test of this preview.

```sh
python3 -m unittest discover -s tests -p 'test_voice_bridge.py'
```

## Türkçe

Maylo Voice, **M5Stack CoreS3** için ayrı bir sesli önizleme. Cihazın mikrofonuyla soru sorup hoparlöründen yanıt alırsın. Maylo’nun gözleri dinleme, bekleme ve konuşma durumlarına göre değişir. [Çevrimdışı Starter](README.tr.md) yerinde duruyor.

1. Mevcut yazılımını yedekle. CoreS3’ü USB’den bağla, seri monitörü kapat. Arduino IDE’de **esp32 3.3.12**, **M5Unified 0.2.25**, **M5GFX 0.2.32** ile **M5Stack-CoreS3** kartını seç. Seçenek varsa **USB CDC On Boot** açık olsun. [MayloVoice.ino](MayloVoice/MayloVoice.ino) dosyasını yükle.
2. Üstteki komutlarla Python 3.10+ ortamını ve USB köprüsünü kur. `OPENAI_API_KEY` anahtarını kendi bilgisayarının ortam değişkeninde tut; cihaz yazılımına ya da depoya koyma. USB portunu seçip köprüyü başlat. Varsayılan model `gpt-realtime-2.1`; API kullanımı ücret doğurabilir.
3. **Konuş**’a dokun, kısa bir soru sor, **Gönder**’e dokun. En çok sekiz saniye kaydedilir. Dil düğmesi hem arayüzü hem yanıt dilini değiştirir.

Cihaz sürekli dinlemez. Yalnızca başlattığın kaydı yerel USB köprüsü OpenAI’a iletir. Köprü sesi dosyaya yazmaz ve dışarıya bağlantı kabul etmez. OpenClaw, kişisel ayarlar ve hazır firmware dosyası yok.

**Test durumu:** CoreS3 derlemesi ve köprünün benzetim testleri geçti. Bu açık sürümün fiziksel cihazda mikrofon → Realtime → hoparlör testi henüz yapılmadı.

[MIT License](LICENSE)
