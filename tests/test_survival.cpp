#include "combat.hpp"
#include <cmath>
#include <cstdio>
#include <cstdlib>
using namespace aema;
#define CHECK(c) do { if (!(c)) { std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c); std::exit(1);} } while (0)
static bool near(float a, float b, float e = 1e-3f) { return std::fabs(a - b) < e; }

void test_survival() {
    // --- Envanter ---
    Inventory inv(10.f);
    CHECK(inv.add(ItemType::Rifle));                       // 4
    CHECK(inv.add(ItemType::Medkit, 10));                  // +5 = 9
    CHECK(near(inv.weight(), 9.f));
    CHECK(!inv.add(ItemType::Axe));                        // 11.5 > 10: sığmaz
    CHECK(!inv.add(ItemType::Medkit, 3) && inv.count(ItemType::Medkit) == 10);   // hep-ya-hiç
    CHECK(inv.add(ItemType::Medkit, 2) && near(inv.weight(), 10.f));             // tam dolu
    CHECK(!inv.remove(ItemType::Pistol) && inv.remove(ItemType::Medkit, 12));
    CHECK(!inv.add(ItemType::Pistol, 0) && !inv.add(ItemType::Pistol, -1));

    // --- Stamina: koşma, bitkinlik, yenilenme ---
    Match m;
    int a = m.addPlayer(0, {});
    Player* p = m.get(a);
    CHECK(near(p->stamina, 100.f) && p->inv.count(ItemType::Axe) == 1);
    CHECK(near(m.move(a, false, false, 0.1f), 0.f));       // duran: hız 0
    CHECK(near(m.move(a, true, false, 0.1f), 3.5f));       // yürüme
    float drain = 20.f * (1.f + 0.5f * (2.5f / 30.f));     // sadece balta: yük %8.3
    CHECK(near(m.move(a, true, true, 1.f), 6.f));          // koşma
    CHECK(near(p->stamina, 100.f - drain));
    for (int i = 0; i < 100 && !p->exhausted; ++i) m.move(a, true, true, 0.1f);
    CHECK(p->exhausted && near(p->stamina, 0.f));
    CHECK(near(m.move(a, true, true, 0.1f), 3.5f));        // bitkin: koşma isteği yürümeye döner
    for (int i = 0; i < 12; ++i) m.move(a, false, false, 0.1f);   // 1.2 sn: bekleme bitti, yenilenme başlıyor
    CHECK(p->stamina > 0.f && p->exhausted);
    for (int i = 0; i < 8; ++i) m.move(a, false, false, 0.1f);    // 2.0 sn toplam: ~15 stamina
    CHECK(p->exhausted);                                          // eşik (25) henüz yok
    for (int i = 0; i < 10; ++i) m.move(a, false, false, 0.1f);   // 3.0 sn toplam: ~30
    CHECK(!p->exhausted && near(m.move(a, true, true, 0.1f), 6.f));
    for (int i = 0; i < 400; ++i) m.move(a, false, false, 0.1f);
    CHECK(near(p->stamina, 100.f));                               // üst sınırı aşmaz

    // --- Ağırlık yavaşlatır, ağır çanta daha çabuk yorar ---
    Match h;
    int b = h.addPlayer(0, {});
    CHECK(h.giveWeapon(b, WeaponType::Rifle) == Result::Ok);      // 2.5 + 4 = 6.5 kg
    CHECK(near(h.move(b, true, false, 0.1f), 3.5f));              // %22: yavaşlama yok
    CHECK(h.give(b, ItemType::Medkit, 47) == Result::Ok);         // tam 30 kg
    CHECK(near(h.get(b)->inv.loadRatio(), 1.f));
    CHECK(h.give(b, ItemType::Battery) == Result::NoSpace);
    CHECK(near(h.move(b, true, false, 0.1f), 3.5f * 0.7f));       // %30 yavaş
    float before = h.get(b)->stamina;
    h.move(b, true, true, 1.f);
    CHECK(near(before - h.get(b)->stamina, 20.f * 1.5f));         // tam yükte %50 fazla yorulur
    h.drop(b, ItemType::Medkit, 47);
    CHECK(near(h.move(b, true, false, 0.1f), 3.5f));

    // --- Silah bırakma / kuşanma / yeniden doldurma ---
    CHECK(h.get(b)->weapon == WeaponType::Rifle && h.get(b)->ammo == 30);
    CHECK(h.equip(b, WeaponType::Pistol) == Result::NoItem);
    CHECK(h.drop(b, ItemType::Rifle) == Result::Ok && h.get(b)->weapon == WeaponType::Fists);
    CHECK(h.reload(b) == Result::NotFirearm);
    CHECK(h.giveWeapon(b, WeaponType::Pistol) == Result::Ok);
    int e = h.addPlayer(1, {5, 0, 0});
    CHECK(h.attack(b, e) == Result::Ok && h.get(b)->ammo == 11);
    CHECK(h.reload(b) == Result::NoItem);                         // kutu yok
    h.give(b, ItemType::AmmoBox);
    CHECK(h.reload(b) == Result::Ok && h.get(b)->ammo == 12 && h.get(b)->inv.count(ItemType::AmmoBox) == 0);
    h.give(b, ItemType::AmmoBox);
    CHECK(h.reload(b) == Result::AlreadyFull && h.get(b)->inv.count(ItemType::AmmoBox) == 1);

    // --- Düşen oyuncu hareket edemez ---
    h.get(b)->state = PState::Downed;
    CHECK(near(h.move(b, true, true, 0.1f), 0.f));
    std::puts("survival OK");
}
