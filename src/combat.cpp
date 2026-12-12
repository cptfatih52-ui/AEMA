#include "combat.hpp"
#include <algorithm>
#include <set>

namespace aema {

const WeaponDef& weaponDef(WeaponType t) {
    static const WeaponDef defs[] = {
        {"Balta",   45.f, 2.5f,  0.9f, -1},
        {"Tabanca", 22.f, 40.f,  0.4f, 12},
        {"Tüfek",   30.f, 90.f,  0.15f, 30},
        {"Yumruk",   8.f, 1.5f,  0.7f, -1},
    };
    return defs[static_cast<int>(t)];
}

int Match::addPlayer(int team, V3 pos) {
    Player p; p.id = static_cast<int>(ps.size()); p.team = team; p.pos = pos; p.hp = cfg.maxHp;
    p.stamina = cfg.maxStamina;
    p.inv = Inventory(cfg.weightCapacity);
    p.inv.add(ItemType::Axe);                 // herkes baltayla başlar
    ps.push_back(p);
    return p.id;
}
Player* Match::get(int id) { return (id >= 0 && id < (int)ps.size()) ? &ps[id] : nullptr; }

static ItemType weaponItem(WeaponType w) {
    switch (w) { case WeaponType::Axe: return ItemType::Axe; case WeaponType::Pistol: return ItemType::Pistol;
                 default: return ItemType::Rifle; }
}

Result Match::give(int id, ItemType t, int n) {
    Player* p = get(id);
    if (!p) return Result::BadId;
    return p->inv.add(t, n) ? Result::Ok : Result::NoSpace;
}

Result Match::equip(int id, WeaponType w) {
    Player* p = get(id);
    if (!p) return Result::BadId;
    if (w != WeaponType::Fists && p->inv.count(weaponItem(w)) == 0) return Result::NoItem;
    p->weapon = w; p->ammo = weaponDef(w).magSize;
    return Result::Ok;
}

Result Match::giveWeapon(int id, WeaponType w) {
    Result r = give(id, weaponItem(w));
    return r == Result::Ok ? equip(id, w) : r;
}

Result Match::drop(int id, ItemType t, int n) {
    Player* p = get(id);
    if (!p) return Result::BadId;
    if (!p->inv.remove(t, n)) return Result::NoItem;
    if (p->weapon != WeaponType::Fists && weaponItem(p->weapon) == t && p->inv.count(t) == 0)
        equip(id, WeaponType::Fists);          // elindeki son silahı bıraktı
    return Result::Ok;
}

Result Match::reload(int id) {
    Player* p = get(id);
    if (!p) return Result::BadId;
    if (p->state != PState::Alive) return Result::NotAlive;
    const WeaponDef& w = weaponDef(p->weapon);
    if (w.magSize < 0) return Result::NotFirearm;
    if (p->ammo >= w.magSize) return Result::AlreadyFull;
    if (!p->inv.remove(ItemType::AmmoBox)) return Result::NoItem;
    p->ammo = w.magSize;
    return Result::Ok;
}

float Match::move(int id, bool moving, bool sprint, float dt) {
    Player* p = get(id);
    if (!p || p->state != PState::Alive) return 0.f;
    float load = p->inv.loadRatio();
    bool sprinting = moving && sprint && !p->exhausted && p->stamina > 0.f;
    if (sprinting) {
        p->stamina -= cfg.sprintDrain * (1.f + 0.5f * load) * dt;   // ağır çanta daha çabuk yorar
        p->regenDelay = cfg.regenDelay;
        if (p->stamina <= 0.f) { p->stamina = 0.f; p->exhausted = true; }
    } else if (p->regenDelay > 0.f) {
        p->regenDelay = std::max(0.f, p->regenDelay - dt);
    } else {
        p->stamina = std::min(cfg.maxStamina, p->stamina + cfg.staminaRegen * dt);
        if (p->exhausted && p->stamina >= cfg.exhaustRecover) p->exhausted = false;
    }
    float speed = sprinting ? cfg.sprintSpeed : (moving ? cfg.walkSpeed : 0.f);
    if (load > cfg.heavyThreshold)   // ağırlık eşiğini aşınca doğrusal yavaşlama
        speed *= 1.f - cfg.maxWeightSlow * std::min(1.f, (load - cfg.heavyThreshold) / (1.f - cfg.heavyThreshold));
    return speed;
}

Result Match::attack(int attacker, int target) {
    Player* a = get(attacker); Player* t = get(target);
    if (!a || !t || attacker == target) return Result::BadId;
    if (a->state != PState::Alive) return Result::NotAlive;
    if (a->team == t->team) return Result::FriendlyFire;
    if (t->state != PState::Alive) return Result::NotAlive;
    const WeaponDef& w = weaponDef(a->weapon);
    if (a->cooldownLeft > 0.f) return Result::Cooldown;
    if (w.magSize >= 0 && a->ammo <= 0) return Result::NoAmmo;
    if (dist(a->pos, t->pos) > w.range) return Result::OutOfRange;

    a->cooldownLeft = w.cooldown;
    if (w.magSize >= 0) --a->ammo;
    float dealt = std::min(w.damage, t->hp);
    t->hp -= dealt; a->damageDealt += dealt;
    if (t->hp <= 0.f) {
        t->hp = 0.f; t->state = PState::Downed; t->bleedLeft = cfg.bleedOutTime; ++a->kills;
        checkTeamWipe();
    }
    return Result::Ok;
}

Result Match::revive(int healer, int target) {
    Player* h = get(healer); Player* t = get(target);
    if (!h || !t || healer == target) return Result::BadId;
    if (h->state != PState::Alive) return Result::NotAlive;
    if (h->team != t->team) return Result::SameTeam;     // sadece takım arkadaşı
    if (t->state != PState::Downed) return Result::NotDowned;
    if (h->inv.count(ItemType::Medkit) <= 0) return Result::NoMedkit;
    if (dist(h->pos, t->pos) > cfg.reviveRange) return Result::OutOfRange;
    h->inv.remove(ItemType::Medkit);
    t->state = PState::Alive; t->hp = cfg.reviveHp; t->bleedLeft = 0.f;
    return Result::Ok;
}

void Match::tick(float dt) {
    for (Player& p : ps) {
        p.cooldownLeft = std::max(0.f, p.cooldownLeft - dt);
        if (p.state == PState::Downed && (p.bleedLeft -= dt) <= 0.f) p.state = PState::Eliminated;
    }
    checkTeamWipe();
}

bool Match::teamAlive(int team) const {
    return std::any_of(ps.begin(), ps.end(), [&](const Player& p) { return p.team == team && p.state == PState::Alive; });
}

// Takımda Alive kimse kalmadıysa düşenleri kurtaracak kimse yoktur: hepsi elenir.
void Match::checkTeamWipe() {
    std::set<int> teams; for (auto& p : ps) teams.insert(p.team);
    for (int t : teams)
        if (!teamAlive(t))
            for (Player& p : ps) if (p.team == t && p.state == PState::Downed) p.state = PState::Eliminated;
}

int Match::winner() const {
    std::set<int> alive;
    for (auto& p : ps) if (p.state == PState::Alive) alive.insert(p.team);
    return alive.size() == 1 ? *alive.begin() : -1;
}

}  // namespace aema
