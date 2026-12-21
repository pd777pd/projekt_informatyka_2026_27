#pragma once
#include <SFML/Graphics.hpp>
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
    bool m_gameOver = false;
    sf::Vector2f m_blockSize;

public:
    Game();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);
    bool isGameOver() const { return m_gameOver; }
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