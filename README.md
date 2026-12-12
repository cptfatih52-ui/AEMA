# A Wars of Terror (AEMA)
Steam oyun projesi: C++ ile yazılmış, ormanda geçen bir korku oyunu.

**Hedef:** Karanlık ormanda 5 notu topla, fenerin pilini idareli kullan, seni avlayan *Gölge*'den kaç ve çıkışa (`E`) ulaş.

## Derleme
```bash
cmake -S . -B build && cmake --build build
./build/aema_tests   # testler
./build/aema         # oyun (terminal prototipi): WASD hareket, F fener, Q çıkış
```

## Steam
`src/steam.*` Steamworks sarmalayıcısıdır; varsayılan kapalıdır. SDK'yı indirdikten sonra:
```bash
cmake -S . -B build -DAEMA_STEAM=ON -DSTEAMWORKS_SDK=/yol/steamworks_sdk
```
`src/steam.cpp` içindeki `k_uAppIdInvalid` yerine kendi AppID'ni yaz.

## Yapı
- `src/game.*` – grafikten bağımsız oyun çekirdeği
- `src/main.cpp` – terminal ön yüzü (sonra SDL/OpenGL/Vulkan ile değişecek)
- `tests/` – çekirdek testleri

Tasarım kararları: [docs/TASARIM.md](docs/TASARIM.md)
