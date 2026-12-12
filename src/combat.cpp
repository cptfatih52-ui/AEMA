#include "combat.hpp"
#include <algorithm>
#include <set>

namespace aema {

const WeaponDef& weaponDef(WeaponType t) {
    static const WeaponDef defs[] = {
        {"Balta",   45.f, 2.5f,  0.9f, -1},
        {"Tabanca", 22.f, 40.f,  0.4f, 12},
        {"Tüfek",   30.f, 90.f,  0.15f, 30},
    };
    return defs[static_cast<int>(t)];
}

int Match::addPlayer(int team, V3 pos) {
    Player p; p.id = static_cast<int>(ps.size()); p.team = team; p.pos = pos; p.hp = cfg.maxHp;
    ps.push_back(p);
    return p.id;
}
Player* Match::get(int id) { return (id >= 0 && id < (int)ps.size()) ? &ps[id] : nullptr; }

void Match::giveWeapon(int id, WeaponType w) {
    if (Player* p = get(id)) { p->weapon = w; p->ammo = weaponDef(w).magSize; }
}
void Match::giveMedkit(int id, int n) { if (Player* p = get(id)) p->medkits += n; }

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
    if (h->medkits <= 0) return Result::NoMedkit;
    if (dist(h->pos, t->pos) > cfg.reviveRange) return Result::OutOfRange;
    --h->medkits;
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
