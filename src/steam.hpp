#pragma once

namespace aema::steam {
// AEMA_STEAM tanımlı değilse tüm çağrılar no-op'tur; oyun Steam'siz de çalışır.
bool init();                         // SteamAPI_Init
void shutdown();
void runCallbacks();                 // her karede çağır
void unlockAchievement(const char* apiName);   // Steamworks panelindeki API adı
bool enabled();
}  // namespace aema::steam
