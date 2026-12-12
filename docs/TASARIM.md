# A Wars of Terror – Tasarım Kararları

Oyun adı: **A Wars of Terror** (repo kodu: AEMA)

## Oyun
- Ormanda geçen çevrim içi korku PvP. Birinci şahıs 3D, gerçekçi (PBR) görünüm.
- Odada en az 10 oyuncu, takımlı. Takımları lobide oyuncular seçer. Canavar yok.
- Kazanmak için rakip takımı elemek gerekir. Maçlar 20+ dakika. Zehirli sis zamanla daralır.
- Takımlar sabit noktadan başlar. Haritada karma silahlar ve eşyalar bulunur. Dağılım mevsime/havaya bağlıdır.
- Ölen oyuncuyu takım arkadaşı, tıbbi eşya kullanarak kurtarabilir.
- Gece-gündüz ve hava durumu vardır. Fener açıkken rakipler seni uzaktan görür.
- Sınırlı stamina, ağırlık tabanlı geniş envanter. HUD minimal.
- Ses sohbeti yalnızca takım içi. Tam karakter özelleştirmesi. Maç sonunda detaylı istatistik.

## Teknoloji
- Vulkan, SDL2 (pencere, girdi, gamepad), Assimp (FBX/OBJ/glTF harita yükleme), Jolt Physics, OpenAL Soft.
- Arayüz kendi C++ kodumuzla çizilir (harici UI kütüphanesi yok).
- CMake + vcpkg, MSVC, hedef platform Windows. Klavye/fare + gamepad.
- Meshy: silah, eşya ve karakter modelleri üretmek için.
- Diller: Türkçe, İngilizce, Rusça, Fransızca, İspanyolca.

## Steam / ağ
- Steam P2P (host oyuncu), Steam lobileri, arkadaş listesinden davet. Host ayrılırsa host başka oyuncuya geçer.
- Lobiyi host yönetir (minimum oyuncu sayısını host belirler).
- Hile karşıtı: Valve VAC. Başarımlar Steam'de tutulur. Fiyat en az 10 dolar.
- AppID henüz yok. Test için 480 (Spacewar) kullanılır.

## Yol haritası
1. Silah ve savaş çekirdeği (ilk hedef)
2. Vulkan'da harita yükleme ve birinci şahıs yürüme
3. Steam lobi + P2P ağ
4. Takımlar, kurtarma, sis daralması
5. Hava/gece-gündüz, özelleştirme, istatistikler, yerelleştirme

## Uygulanan değerler (kodda `Config` ve `weaponDef`, değiştirilebilir)
**Stamina:** 100 puan. Koşarken saniyede 20 harcanır (dolu çantada %50'ye kadar daha hızlı). Koşuyu bıraktıktan 1 sn sonra saniyede 15 yenilenir. Sıfıra inince oyuncu bitkin düşer ve stamina 25'e çıkana kadar koşamaz. Yürüme 3,5 m/s, koşma 6 m/s.

**Envanter:** Yuva yok, 30 kg taşıma kapasitesi var. Çanta %70 doluluğu aşınca yavaşlama başlar ve tam doluyken hız %30 düşer. Sığmayan eşya hiç eklenmez. Elindeki son silahı bırakırsan yumruğa döner.

| Eşya | Ağırlık |
|---|---|
| Balta | 2,5 kg |
| Tabanca | 1,2 kg |
| Tüfek | 4,0 kg |
| Tıbbi malzeme | 0,5 kg |
| Cephane kutusu (şarjörü doldurur) | 0,3 kg |
| Pil | 0,1 kg |

Not: bu değerler benim başlangıç önerimdir, senin kararın değildir.
