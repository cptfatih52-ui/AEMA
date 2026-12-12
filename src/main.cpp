// Terminal prototipi: WASD hareket, F fener, Q çıkış. (Sonra gerçek renderer ile değişecek.)
#include "game.hpp"
#include "steam.hpp"
#include <chrono>
#include <cstdio>
#include <iostream>
#include <unistd.h>
#include <termios.h>

using namespace aema;

static void draw(const Game& g) {
    std::printf("\033[2J\033[H");
    for (int y = 0; y < Game::H; ++y) {
        for (int x = 0; x < Game::W; ++x) {
            Vec p{x, y};
            int d2 = (x - g.player.x) * (x - g.player.x) + (y - g.player.y) * (y - g.player.y);
            int r = g.visionRadius();
            char c = ' ';
            if (p == g.player) c = '@';
            else if (d2 <= r * r) {
                c = static_cast<char>(g.tile(p));
                for (Vec n : g.notes()) if (n == p) c = '?';
                if (p == g.shadow) c = 'S';
            }
            std::putchar(c);
        }
        std::putchar('\n');
    }
    std::printf("Pil: %3d%%  Fener: %s  Notlar: %d/%d\n%s\n",
                g.battery, g.flashlightOn ? "AÇIK" : "KAPALI", g.collected, Game::NOTES_NEEDED,
                g.message.c_str());
}

int main() {
    steam::init();
    Game g(static_cast<std::uint32_t>(std::chrono::system_clock::now().time_since_epoch().count()));
    termios old{}; tcgetattr(STDIN_FILENO, &old);
    termios raw = old; raw.c_lflag &= ~(ICANON | ECHO); tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    while (g.state == State::Playing) {
        steam::runCallbacks();
        draw(g);
        int ch = std::getchar();
        if (ch == EOF || ch == 'q') break;
        Dir d = Dir::None;
        switch (ch) { case 'w': d = Dir::Up; break; case 's': d = Dir::Down; break;
                      case 'a': d = Dir::Left; break; case 'd': d = Dir::Right; break; }
        g.step(d, ch == 'f');
    }
    draw(g);
    if (g.state == State::Won) steam::unlockAchievement("ACH_ESCAPE");
    tcsetattr(STDIN_FILENO, TCSANOW, &old);
    steam::shutdown();
}
