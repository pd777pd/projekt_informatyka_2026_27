#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

class Game {
private:
    static constexpr float WIDTH = 800.f;
    static constexpr float HEIGHT = 600.f;

    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    int m_level = 2;
    bool m_gameOver = false;
    bool m_victory = false;
    int m_score = 0;
    sf::Vector2f m_blockSize;
    sf::Font m_font;
    bool m_fontLoaded = false;

    static int getBlockHPForRow(int level, int row);
    void buildBlocks();

public:
    explicit Game(int level = 2);
    void update(sf::Time dt);
    void step(bool moveLeft, bool moveRight);
    void render(sf::RenderTarget& target);

    static bool isValidLevel(int level) { return level >= 1 && level <= 3; }

    bool isGameOver() const { return m_gameOver; }
    bool isVictory() const { return m_victory; }
    int getLevel() const { return m_level; }
    int getScore() const { return m_score; }
    bool saveGame(const std::string& filename) const;
    bool loadGame(const std::string& filename);

    const Paletka& getPaletka() const { return m_paletka; }
    const Pilka& getPilka() const { return m_pilka; }
    const std::vector<Stone>& getBloki() const { return m_bloki; }

    Paletka& getPaletka() { return m_paletka; }
    Pilka& getPilka() { return m_pilka; }
    std::vector<Stone>& getBloki() { return m_bloki; }

    sf::Vector2f getBlockSize() const { return m_blockSize; }
};