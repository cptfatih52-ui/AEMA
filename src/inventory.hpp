#pragma once
// Ağırlık tabanlı envanter: yuva sınırı yok, sadece toplam taşıma kapasitesi (kg) var.
#include <array>

namespace aema {

enum class ItemType { Axe, Pistol, Rifle, Medkit, AmmoBox, Battery, Count };
constexpr int kItemTypes = static_cast<int>(ItemType::Count);

const char* itemName(ItemType t);   // arayüz adı (Türkçe)
float itemWeight(ItemType t);       // kg

class Inventory {
public:
    explicit Inventory(float capacityKg = 30.f) : cap(capacityKg) {}

    float capacity() const { return cap; }
    float weight() const;
    float loadRatio() const { return weight() / cap; }     // 0..1
    int   count(ItemType t) const { return n[static_cast<int>(t)]; }

    bool canAdd(ItemType t, int qty = 1) const;
    bool add(ItemType t, int qty = 1);       // hep-ya-hiç: sığmazsa hiçbir şey eklenmez
    bool remove(ItemType t, int qty = 1);    // yeterli yoksa false, değişiklik yok
private:
    float cap;
    std::array<int, kItemTypes> n{};
};

}  // namespace aema
