#pragma once
// A Wars of Terror - savaş çekirdeği (grafik/ağ bağımsız, sunucu-yetkili mantık).
#include <algorithm>
#include <cmath>
#include <vector>
#include "inventory.hpp"

namespace aema {

enum class WeaponType { Axe, Pistol, Rifle, Fists };   // Fists: elde silah yokken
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
    int ammo = -1;            // şarjördeki mermi
    Inventory inv;
    float stamina = 100.f;
    float regenDelay = 0.f;   // koşmayı bıraktıktan sonra yenilenme beklemesi
    bool exhausted = false;   // bitkin: stamina eşiğe çıkana kadar koşamaz
    int kills = 0;
    float damageDealt = 0.f;
};

enum class Result { Ok, BadId, NotAlive, FriendlyFire, OutOfRange, Cooldown, NoAmmo, NoMedkit, NotDowned, SameTeam,
                    NoItem, NoSpace, NotFirearm, AlreadyFull };

struct Config {
    float bleedOutTime = 30.f;   // düşen oyuncu bu sürede kurtarılmazsa elenir
    float reviveRange  = 2.f;
    float reviveHp     = 30.f;
    float maxHp        = 100.f;
    // Stamina ve hareket
    float maxStamina    = 100.f;
    float sprintDrain   = 20.f;   // stamina/sn (yük arttıkça %50'ye kadar artar)
    float staminaRegen  = 15.f;   // stamina/sn
    float regenDelay    = 1.f;    // koşuyu bıraktıktan sonra bekleme (sn)
    float exhaustRecover = 25.f;  // bitkinlik bu değerde biter
    float walkSpeed     = 3.5f;   // m/s
    float sprintSpeed   = 6.0f;
    // Envanter
    float weightCapacity = 30.f;  // kg
    float heavyThreshold = 0.7f;  // bu doluluktan sonra yavaşlama başlar
    float maxWeightSlow  = 0.3f;  // tam doluyken hız kaybı (%30)
};

class Match {
public:
    explicit Match(Config c = {}) : cfg(c) {}
    int addPlayer(int team, V3 pos);          // id döner
    Player* get(int id);
    const std::vector<Player>& players() const { return ps; }

    Result giveWeapon(int id, WeaponType w);  // envantere ekler (sığmazsa NoSpace), kuşanır, şarjör dolu
    Result give(int id, ItemType t, int n = 1);
    Result giveMedkit(int id, int n = 1) { return give(id, ItemType::Medkit, n); }
    Result drop(int id, ItemType t, int n = 1);   // elindeki son silahı bırakırsan yumruğa döner
    Result equip(int id, WeaponType w);           // envanterde olmalı
    Result reload(int id);                        // 1 Cephane Kutusu harcar

    // Her sunucu adımında oyuncu başına çağır. Anlık hızı (m/s) döner; konumu çağıran ilerletir.
    float move(int id, bool moving, bool sprint, float dt);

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
