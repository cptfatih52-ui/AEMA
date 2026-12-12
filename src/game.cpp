#include "game.hpp"
#include <algorithm>

namespace aema {

Game::Game(std::uint32_t seed) : grid(W * H, Tile::Grass), rng(seed) {
    std::uniform_int_distribution<int> px(1, W - 2), py(1, H - 2), pct(0, 99);
    for (int y = 0; y < H; ++y)
        for (int x = 0; x < W; ++x)
            if (x == 0 || y == 0 || x == W - 1 || y == H - 1 || pct(rng) < 18)
                at({x, y}) = Tile::Tree;
    // Başlangıç, çıkış ve Gölge'nin etrafını temizle.
    for (Vec c : {player, exitPos, shadow})
        for (int dy = -1; dy <= 1; ++dy)
            for (int dx = -1; dx <= 1; ++dx) {
                Vec p{c.x + dx, c.y + dy};
                if (p.x > 0 && p.y > 0 && p.x < W - 1 && p.y < H - 1) at(p) = Tile::Grass;
            }
    at(exitPos) = Tile::Exit;
    while ((int)notesLeft.size() < NOTES_NEEDED) {
        Vec p{px(rng), py(rng)};
        if (walkable(p) && tile(p) == Tile::Grass && distSq(p, player) > 25 &&
            std::find(notesLeft.begin(), notesLeft.end(), p) == notesLeft.end())
            notesLeft.push_back(p);
    }
    message = "Karanlık bir ormandasın. 5 notu bul ve çıkışa (E) ulaş.";
}

Tile Game::tile(Vec p) const { return grid[p.y * W + p.x]; }

void Game::moveShadow() {
    // Gölge her 2 turda bir hareket eder; fener kapalıyken ve notlar azaldıkça daha hızlı.
    int speedBonus = collected >= 3 ? 1 : 0;
    if (shadowCooldown > 0 && !(speedBonus && !flashlightOn)) { --shadowCooldown; return; }
    shadowCooldown = 1;
    // Fener ışığı Gölge'yi yavaşlatır: yakında ve fener açıksa ara sıra donar.
    if (flashlightOn && battery > 0 && distSq(shadow, player) <= 16 && turn % 3 == 0) return;
    Vec best = shadow;
    int bestD = distSq(shadow, player);
    for (Vec d : {Vec{1,0}, Vec{-1,0}, Vec{0,1}, Vec{0,-1}}) {
        Vec n{shadow.x + d.x, shadow.y + d.y};
        if (!inBounds(n) || tile(n) == Tile::Tree) continue;
        int nd = distSq(n, player);
        if (nd < bestD) { bestD = nd; best = n; }
    }
    shadow = best;
}

void Game::step(Dir move, bool toggleFlashlight) {
    if (state != State::Playing) return;
    ++turn;
    message.clear();
    if (toggleFlashlight && battery > 0) flashlightOn = !flashlightOn;

    Vec n = player;
    switch (move) {
        case Dir::Up: --n.y; break;
        case Dir::Down: ++n.y; break;
        case Dir::Left: --n.x; break;
        case Dir::Right: ++n.x; break;
        case Dir::None: break;
    }
    if (walkable(n)) player = n; else if (!(n == player)) message = "Bir ağaç yolunu kesiyor.";

    if (flashlightOn && --battery <= 0) { battery = 0; flashlightOn = false; message = "Fenerin söndü!"; }

    auto it = std::find(notesLeft.begin(), notesLeft.end(), player);
    if (it != notesLeft.end()) {
        notesLeft.erase(it);
        ++collected;
        battery = std::min(100, battery + 15);   // her not bir miktar pil verir
        message = "Bir not buldun (" + std::to_string(collected) + "/" + std::to_string(NOTES_NEEDED) + "). Fısıltılar yaklaşıyor...";
    }
    if (tile(player) == Tile::Exit) {
        if (collected >= NOTES_NEEDED) { state = State::Won; message = "Ormandan kaçtın!"; return; }
        message = "Çıkış kapalı. Önce tüm notları bulmalısın.";
    }
    moveShadow();
    if (shadow == player) { state = State::Dead; message = "Gölge seni yakaladı."; }
}

}  // namespace aema
