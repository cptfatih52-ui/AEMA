#pragma once
#include <cstdint>
#include <random>
#include <string>
#include <vector>

namespace aema {

enum class Tile : char { Grass = '.', Tree = 'T', Exit = 'E' };
enum class Dir { Up, Down, Left, Right, None };
enum class State { Playing, Won, Dead };

struct Vec { int x = 0, y = 0; bool operator==(const Vec& o) const { return x == o.x && y == o.y; } };

// Ormanda geçen korku: 5 not topla, el fenerin biter, Gölge seni avlar, çıkışa kaç.
class Game {
public:
    static constexpr int W = 41, H = 21, NOTES_NEEDED = 5;

    explicit Game(std::uint32_t seed = 1);

    // Bir tur ilerlet. flashlight: feneri aç/kapa isteği.
    void step(Dir move, bool toggleFlashlight);

    Tile tile(Vec p) const;
    bool inBounds(Vec p) const { return p.x >= 0 && p.y >= 0 && p.x < W && p.y < H; }
    bool walkable(Vec p) const { return inBounds(p) && tile(p) != Tile::Tree; }
    // Oyuncunun görebildiği alan: fener açıkken 6, kapalıyken 2 kare yarıçap.
    int visionRadius() const { return flashlightOn ? 6 : 2; }

    const std::vector<Vec>& notes() const { return notesLeft; }
    Vec player{1, 1};
    Vec shadow{W - 3, H - 3};
    Vec exitPos{W - 2, H - 2};
    int battery = 100;       // 0..100
    int collected = 0;
    int turn = 0;
    bool flashlightOn = true;
    State state = State::Playing;
    std::string message;     // son olay metni

private:
    std::vector<Tile> grid;
    std::vector<Vec> notesLeft;
    std::mt19937 rng;
    int shadowCooldown = 0;

    Tile& at(Vec p) { return grid[p.y * W + p.x]; }
    void moveShadow();
    int distSq(Vec a, Vec b) const { return (a.x-b.x)*(a.x-b.x) + (a.y-b.y)*(a.y-b.y); }
};

}  // namespace aema
