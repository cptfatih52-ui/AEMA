#pragma once
// A Wars of Terror - savaş çekirdeği (grafik/ağ bağımsız, sunucu-yetkili mantık).
#include <cmath>
#include <vector>

namespace aema {

enum class WeaponType { Axe, Pistol, Rifle };
enum class PState { Alive, Downed, Eliminated };

struct WeaponDef {
    const char* name;
    float damage;
    float range;        // metre
    float cooldown;     // saniye
    int   magSize;      // -1 = yakın dövüş (cephanesiz)
};
const WeaponDef& weaponDef(WeaponType t);

struct V3 { float x = 0, y = 0, z = 0; };
inline float dist(V3 a, V3 b) { return std::sqrt((a.x-b.x)*(a.x-b.x) + (a.y-b.y)*(a.y-b.y) + (a.z-b.z)*(a.z-b.z)); }

struct Player {
    int id = 0, team = 0;
    PState state = PState::Alive;
    float hp = 100.f;
    float bleedLeft = 0.f;    // yere düşünce kalan süre
    float cooldownLeft = 0.f;
    V3 pos;
    WeaponType weapon = WeaponType::Axe;
    int ammo = -1;
    int medkits = 0;
    int kills = 0;
    float damageDealt = 0.f;
};

enum class Result { Ok, BadId, NotAlive, FriendlyFire, OutOfRange, Cooldown, NoAmmo, NoMedkit, NotDowned, SameTeam };

struct Config {
    float bleedOutTime = 30.f;   // düşen oyuncu bu sürede kurtarılmazsa elenir
    float reviveRange  = 2.f;
    float reviveHp     = 30.f;
    float maxHp        = 100.f;
};

class Match {
public:
    explicit Match(Config c = {}) : cfg(c) {}
    int addPlayer(int team, V3 pos);          // id döner
    Player* get(int id);
    const std::vector<Player>& players() const { return ps; }

    void giveWeapon(int id, WeaponType w);    // şarjörü dolu verir
    void giveMedkit(int id, int n = 1);

    Result attack(int attacker, int target);  // isabet/menzil kontrolü sunucuda
    Result revive(int healer, int target);    // sağlayıcı kit harcar
    void tick(float dt);                      // cooldown + kanama

    bool teamAlive(int team) const;           // en az bir Alive üyesi var mı
    int  winner() const;                      // -1: maç sürüyor, aksi halde kazanan takım
private:
    Config cfg;
    std::vector<Player> ps;
    void checkTeamWipe();
};

}  // namespace aema
