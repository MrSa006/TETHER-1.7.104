> **Tarihsel not:** Aşağıdaki metin ilk derleme adayı içindir. Sonraki sürüm doğrulanmış üçüncü taraf PlayerUpdateHook'larını zincirler; oyun içi başarılı yükleme logu mevcuttur. Güncel lisans ve derleme durumu için README.md ve BUILD-PORT.md'ye bakın.

# TETHER 1.1.0 — Skyrim 1.7.104.0 uyarlaması (ilk derleme adayı)

Orijinal proje: https://github.com/Kei-BWV997/TETHER — KEI997 / legitassmotion.
Kaynak temel commit: 999545af7d6473168895f2ae2f1fdb27bee635f7 (29 Eylül 2026).
Orijinal MIT lisansı ve üçüncü taraf bildirimleri korunmuştur.

## Derleme

1. Bu klasörü `SkyrimBuild` içine, `_toolchain` ile aynı seviyeye çıkarın.
2. `Build-1.7.104.bat` çalıştırın. Mevcut ortak XMake/MSVC/CommonLibSSE-NG araç zincirini kullanır.
3. Hata olursa `build-error-latest.log` dosyasını gönderin. Eski DLL'yi henüz değiştirmeyin.
4. Başarılı olursa hedef DLL `build/windows/x64/releasedbg/TETHER.dll`, PDB aynı klasördedir. Merkezi paketleme etkinse `dist/TETHER-1.1.0-Skyrim-1.7.104-DLL.zip` üretilir.

Bu kaynak, bu ortamda Windows MSVC ile henüz derlenmemiş ve oyun içinde test edilmemiştir. Orijinal paketinizdeki gerçek HKX animasyonları, OAR yapılandırmaları ve INI dosyalarını koruyup sadece yeni DLL'yi ayrı bir Vortex modu olarak yükleyin. Kaynak arşivindeki OAR klasörü yalnızca config dosyaları içerir; oynanabilir tam mod değildir. Eski 1.0.2 ESP/Papyrus dosyaları 1.1.0 için yeni gereksinim değildir. Mevcut save'den ESP kaldırmadan önce test profili/yedek kullanın.

## Neler değişti?

- SKSE bildirimi sürüm 1.1.0, yapıya bağımlı ve yalnızca Skyrim 1.7.104.0.
- Kaynak, yükleme sırasında ve hook kurulmadan önce CALL hedefi ve vtable hedefini doğrular. Başka bir mod bu iki konumu değiştirmişse TETHER devreye girmez; yanlış adresi zorla patch etmez. Log çakışmayı bildirir.
- Orijinal H tuşu, SkyPrompt, SKSE Menu Framework, OAR koşulları ve hand-holding kodu korunmuştur.
- Kaynakta CMake ve sürüm etiketleri 1.1.0 olarak güncellenmiş, ortak xmake derleme girişi eklenmiştir.

## İlk oyun testi (ayrı test kaydı)

- `Documents/My Games/Skyrim Special Edition/SKSE/TETHER.log` ve SKSE logu kontrol edilir.
- `SpeedHook verified`, `PlayerUpdateHook verified`, `TETHER ready` satırları beklenir.
- SkyPrompt ve SKSE Menu Framework'ün kurulu sürümlerinin 1.7.104 ile uyumlu olduğundan emin olun. SkyPrompt yoksa orijinal sistemde `Data/SKSE/Plugins/TETHER.ini` dosyasındaki `[General] bShowPrompt=false` ayarı doğrudan H tuşuyla başlatmayı sağlar.
- Takipçiyle el tutma, bırakma, hız farkı, hücre geçişi ve save yükleme ayrı ayrı test edilir. Hook doğrulaması yalnızca iki patch noktasını kapsar; tüm oyun yapılarına erişimin güvenli olduğu ve üçüncü taraf DLL API'lerinin uyumlu olduğu oyun testi olmadan garanti edilemez.
