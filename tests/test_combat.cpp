#include "combat.hpp"
#include <cstdio>
#include <cstdlib>
using namespace aema;
#define CHECK(c) do { if (!(c)) { std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c); std::exit(1);} } while (0)

void test_game();
void test_survival();
int main() {
    test_game();
    test_survival();
    Match m;
    int a = m.addPlayer(0, {0,0,0}), a2 = m.addPlayer(0, {1,0,0});
    int b = m.addPlayer(1, {10,0,0});
    m.giveWeapon(a, WeaponType::Rifle);
    // dost ateşi yok, menzil ve cooldown
    CHECK(m.attack(a, a2) == Result::FriendlyFire);
    CHECK(m.attack(a, b) == Result::Ok);
    CHECK(m.get(b)->hp == 70.f && m.get(a)->ammo == 29);
    CHECK(m.attack(a, b) == Result::Cooldown);
    m.tick(0.2f); CHECK(m.attack(a, b) == Result::Ok);
    CHECK(m.get(a)->damageDealt == 60.f);
    CHECK(m.attack(b, a) == Result::OutOfRange);       // balta menzili 2.5
    // düşürme -> takım wipe -> eleme -> kazanan
    m.tick(0.2f); m.attack(a, b); m.tick(0.2f); m.attack(a, b);
    CHECK(m.get(b)->state == PState::Eliminated);      // b'nin takımında tek kişi
    CHECK(m.get(a)->kills == 1 && m.winner() == 0);
    // kurtarma: kit şart, menzil şart, sadece takım arkadaşı
    Match r;
    int x = r.addPlayer(0, {0,0,0}), y = r.addPlayer(0, {1,0,0}), e = r.addPlayer(1, {2,0,0});
    r.giveWeapon(e, WeaponType::Axe);
    CHECK(r.attack(e, y) == Result::Ok); r.tick(1.f); CHECK(r.attack(e, y) == Result::Ok);
    CHECK(r.get(y)->state == PState::Alive);           // 90 hasar: 100 -> 10
    r.tick(1.f); CHECK(r.attack(e, y) == Result::Ok);
    CHECK(r.get(y)->state == PState::Downed);
    CHECK(r.revive(x, y) == Result::NoMedkit);
    r.giveMedkit(x); CHECK(r.revive(e, y) == Result::SameTeam);
    CHECK(r.revive(x, y) == Result::Ok && r.get(y)->state == PState::Alive && r.get(y)->hp == 30.f);
    CHECK(r.get(x)->inv.count(ItemType::Medkit) == 0);
    // kanayarak ölme
    r.tick(1.f); r.attack(e, y); r.tick(1.f); r.attack(e, y);
    CHECK(r.get(y)->state == PState::Downed);
    r.tick(31.f); CHECK(r.get(y)->state == PState::Eliminated);
    std::puts("combat OK");
}
