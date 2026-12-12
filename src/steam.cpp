#include "steam.hpp"
#ifdef AEMA_STEAM
#include <steam/steam_api.h>
#endif

namespace aema::steam {
#ifdef AEMA_STEAM
static bool g_ok = false;
bool init() {
    // Uygulama Steam üzerinden başlatılmadıysa yeniden başlatma ister.
    if (SteamAPI_RestartAppIfNecessary(k_uAppIdInvalid)) return false;  // TODO: gerçek AppID
    g_ok = SteamAPI_Init();
    return g_ok;
}
void shutdown() { if (g_ok) SteamAPI_Shutdown(); g_ok = false; }
void runCallbacks() { if (g_ok) SteamAPI_RunCallbacks(); }
void unlockAchievement(const char* n) {
    if (!g_ok) return;
    SteamUserStats()->SetAchievement(n);
    SteamUserStats()->StoreStats();
}
bool enabled() { return g_ok; }
#else
bool init() { return false; }
void shutdown() {}
void runCallbacks() {}
void unlockAchievement(const char*) {}
bool enabled() { return false; }
#endif
}  // namespace aema::steam
