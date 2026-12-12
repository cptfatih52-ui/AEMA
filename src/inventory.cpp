#include "inventory.hpp"

namespace aema {

const char* itemName(ItemType t) {
    static const char* names[] = {"Balta", "Tabanca", "Tüfek", "Tıbbi Malzeme", "Cephane Kutusu", "Pil"};
    return names[static_cast<int>(t)];
}

float itemWeight(ItemType t) {
    static const float w[] = {2.5f, 1.2f, 4.0f, 0.5f, 0.3f, 0.1f};
    return w[static_cast<int>(t)];
}

float Inventory::weight() const {
    float s = 0.f;
    for (int i = 0; i < kItemTypes; ++i) s += n[i] * itemWeight(static_cast<ItemType>(i));
    return s;
}

bool Inventory::canAdd(ItemType t, int qty) const {
    return qty > 0 && weight() + qty * itemWeight(t) <= cap + 1e-4f;
}

bool Inventory::add(ItemType t, int qty) {
    if (!canAdd(t, qty)) return false;
    n[static_cast<int>(t)] += qty;
    return true;
}

bool Inventory::remove(ItemType t, int qty) {
    if (qty <= 0 || n[static_cast<int>(t)] < qty) return false;
    n[static_cast<int>(t)] -= qty;
    return true;
}

}  // namespace aema
