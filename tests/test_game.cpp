#include "game.hpp"
#include <cstdio>
#include <cstdlib>
using namespace aema;
#define CHECK(c) do { if (!(c)) { std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c); std::exit(1);} } while (0)

void test_game() {
    Game g(42);
    CHECK(g.notes().size() == Game::NOTES_NEEDED);
    CHECK(g.walkable(g.player) && g.walkable(g.exitPos));
    // Pil fener açıkken azalır, kapalıyken azalmaz.
    int b = g.battery; g.step(Dir::None, false); CHECK(g.battery == b - 1);
    g.step(Dir::None, true); b = g.battery; g.step(Dir::None, false); CHECK(g.battery == b);
    // Notlar toplanmadan çıkış kazandırmaz.
    Game h(7); h.player = h.exitPos; h.shadow = {1, 1}; h.step(Dir::None, false);
    CHECK(h.state == State::Playing);
    // Tüm notlar toplandıysa çıkış kazandırır.
    h.collected = Game::NOTES_NEEDED; h.step(Dir::None, false); CHECK(h.state == State::Won);
    // Gölge yakalarsa ölürsün.
    Game k(3); k.shadow = {k.player.x + 1, k.player.y}; k.step(Dir::None, false);
    CHECK(k.state == State::Dead);
    std::puts("game OK");
}
