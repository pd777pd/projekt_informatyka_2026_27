#include "Game.h"
#include <iostream>
#include <algorithm>
#include "GameState.h"

Game::Game()
    : m_paletka(400.f, 550.f, 100.f, 20.f, 8.f),
      m_pilka(400.f, 350.f, 4.f, 3.f, 8.f) {
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;
    m_blockSize = {ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y};
    
    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = 50.f + y * (ROZMIAR_BLOKU_Y + 2.f);
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            m_bloki.emplace_back(
                sf::Vector2f{posX, posY},
                sf::Vector2f{ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y},
                L
            );
        }
    }
}

void Game::update(sf::Time dt) {
    (void)dt;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_paletka.moveRight();
    }
    m_paletka.clampToBounds(WIDTH);

    m_pilka.move();
    m_pilka.collideWalls(WIDTH, HEIGHT);

    if (m_pilka.collidePaddle(m_paletka)) {
        std::cout << "HIT PADDLE\n";
    }

    for (auto& stone : m_bloki) {
        if (!stone.isDestroyed() &&
            m_pilka.getGlobalBounds().findIntersection(stone.getGlobalBounds()).has_value()) {
            stone.trafienie();
            m_pilka.bounceY();
            break;
        }
    }

    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(),
                       [](const Stone& s) { return s.isDestroyed(); }),
        m_bloki.end()
    );

    if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT) {
        std::cout << "MISS! KONIEC GRY\n";
        m_gameOver = true;
    }
}

void Game::render(sf::RenderTarget& target) {
    for (const auto& stone : m_bloki) {
        stone.draw(target);
    }
    m_paletka.draw(target);
    m_pilka.draw(target);
}

bool Game::saveGame(const std::string& filename) const {
    GameStateSnapshot state;
    state.capture(m_paletka, m_pilka, m_bloki);
    return state.saveToFile(filename);
}

bool Game::loadGame(const std::string& filename) {
    GameStateSnapshot state;
    if (!state.loadFromFile(filename)) {
        return false;
    }
    state.apply(m_paletka, m_pilka, m_bloki, m_blockSize);
    return true;
}