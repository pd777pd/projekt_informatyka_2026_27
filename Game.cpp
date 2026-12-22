#include "Game.h"
#include <algorithm>
#include <iostream>
#include "GameState.h"
#include <filesystem>

Game::Game(int level)
    : m_paletka(400.f, 550.f, 100.f, 20.f, 8.f),
      m_pilka(400.f, 350.f, 4.f, 3.f, 8.f),
      m_level(isValidLevel(level) ? level : 2),
      m_gameOver(false),
      m_victory(false),
      m_score(0),
      m_fontLoaded(false) {
    buildBlocks();
    for (const char* path : {"arial.ttf", "C:/Windows/Fonts/arial.ttf"}) {
        if (std::filesystem::exists(path) && m_font.openFromFile(path)) {
            m_fontLoaded = true;
            break;
        }
    }
}

int Game::getBlockHPForRow(int level, int row) {
    if (level == 1) {
        return (row < 3) ? 2 : 1;
    }
    if (level == 3 && row % 2 == 1) {
        return 0;
    }
    return (row < 1) ? 3 : (row < 3) ? 2 : 1;
}

void Game::buildBlocks() {
    m_bloki.clear();

    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;
    m_blockSize = {ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y};

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        const int L = getBlockHPForRow(m_level, y);
        if (L <= 0) {
            continue;
        }

        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            const float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            const float posY = 50.f + y * (ROZMIAR_BLOKU_Y + 2.f);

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
    const bool moveLeft = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
                          sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left);
    const bool moveRight = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
                           sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right);
    step(moveLeft, moveRight);
}

void Game::step(bool moveLeft, bool moveRight) {
    if (m_gameOver) {
        return;
    }

    if (moveLeft) {
        m_paletka.moveLeft();
    }
    if (moveRight) {
        m_paletka.moveRight();
    }
    m_paletka.clampToBounds(WIDTH);

    m_pilka.move();
    m_pilka.collideWalls(WIDTH, HEIGHT);

    if (m_pilka.collidePaddle(m_paletka)) {
        std::cout << "HIT PADDLE\n";
    }

    const bool hadBlocks = !m_bloki.empty();

    for (auto& stone : m_bloki) {
        if (!stone.isDestroyed() &&
            m_pilka.getGlobalBounds().findIntersection(stone.getGlobalBounds()).has_value()) {
            m_score += stone.trafienie();
            m_pilka.bounceY();
            break;
        }
    }

    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(),
                       [](const Stone& s) { return s.isDestroyed(); }),
        m_bloki.end()
    );

    if (hadBlocks && m_bloki.empty()) {
        std::cout << "WYGRANA! WSZYSTKIE BLOKI ZNISZCZONE\n";
        m_victory = true;
        m_gameOver = true;
        return;
    }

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

    if (m_fontLoaded) {
        sf::Text scoreText(m_font);
        scoreText.setCharacterSize(20);
        scoreText.setFillColor(sf::Color::White);
        scoreText.setPosition({10.f, 10.f});
        scoreText.setString(
            "Poziom: " + std::to_string(m_level) +
            "   Punkty: " + std::to_string(m_score)
        );
        target.draw(scoreText);
    }
}

bool Game::saveGame(const std::string& filename) const {
    GameStateSnapshot state;
    state.capture(m_paletka, m_pilka, m_bloki, m_level, m_score);
    return state.saveToFile(filename);
}

bool Game::loadGame(const std::string& filename) {
    GameStateSnapshot state;
    if (!state.loadFromFile(filename)) {
        return false;
    }
    state.apply(m_paletka, m_pilka, m_bloki, m_blockSize, m_level, m_score);
    m_gameOver = false;
    m_victory = false;
    return true;
}