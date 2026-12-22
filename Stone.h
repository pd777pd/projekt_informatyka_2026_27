#pragma once
#include <SFML/Graphics.hpp>
#include <array>

class Stone : public sf::RectangleShape {
private:
    int m_punktyZycia;
    int m_poczatkoweZycie;
    bool m_jestZniszczony;
    static const std::array<sf::Color, 4> m_colorLUT;
    static const std::array<int, 4> m_scoreLUT;

public:
    Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L, int initialL = -1)
        : m_punktyZycia(L),
          m_poczatkoweZycie(initialL >= 0 ? initialL : L),
          m_jestZniszczony(L <= 0) {
        this->setPosition(startPos);
        this->setSize(rozmiar);
        this->setOutlineThickness(2.f);
        this->setOutlineColor(sf::Color::Black);
        aktualizujKolor();
    }

    // Zwraca punkty przyznane za zniszczenie bloku (0, jesli blok przetrwal lub byl juz zniszczony).
    int trafienie() {
        if (m_jestZniszczony) {
            return 0;
        }

        m_punktyZycia--;
        aktualizujKolor();

        if (m_punktyZycia <= 0) {
            m_jestZniszczony = true;
            return getScoreValue();
        }
        return 0;
    }

    void aktualizujKolor() {
        if (m_punktyZycia >= 0 && m_punktyZycia < static_cast<int>(m_colorLUT.size())) {
            this->setFillColor(m_colorLUT[m_punktyZycia]);
        }
    }

    bool isDestroyed() const {
        return m_jestZniszczony;
    }

    void draw(sf::RenderTarget& target) const {
        if (!m_jestZniszczony) {
            target.draw(*this);
        }
    }

    int getHP() const { return m_punktyZycia; }
    int getInitialHP() const { return m_poczatkoweZycie; }

    int getScoreValue() const {
        if (m_poczatkoweZycie >= 0 &&
            m_poczatkoweZycie < static_cast<int>(m_scoreLUT.size())) {
            return m_scoreLUT[m_poczatkoweZycie];
        }
        return 0;
    }
};

inline const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent, // L = 0
    sf::Color::Red,         // L = 1
    sf::Color::Yellow,      // L = 2
    sf::Color::Blue         // L = 3
};

inline const std::array<int, 4> Stone::m_scoreLUT = {
    0, // L = 0
    1, // L = 1 (czerwony)
    2, // L = 2 (zolty)
    5  // L = 3 (niebieski)
};