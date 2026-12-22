#pragma once
#include <SFML/Graphics.hpp>
#include <cstddef>
#include <iostream>
#include <string>
#include "ScoreHistory.h"

class ScoresView {
private:
    sf::Font m_font;
    bool m_fontLoaded = false;

public:
    ScoresView() {
        m_fontLoaded = m_font.openFromFile("arial.ttf") ||
                       m_font.openFromFile("C:/Windows/Fonts/arial.ttf");
        if (!m_fontLoaded) {
            std::cerr << "Blad wczytania czcionki dla ekranu wynikow\n";
        }
    }

    void draw(sf::RenderTarget& target, const ScoreHistory& history) const {
        if (!m_fontLoaded) {
            return;
        }

        sf::Text title(m_font);
        title.setCharacterSize(34);
        title.setStyle(sf::Text::Bold);
        title.setFillColor(sf::Color::Cyan);
        title.setString("Ostatnie wyniki (3 gry)");
        title.setPosition({190.f, 80.f});
        target.draw(title);

        const auto& entries = history.getEntries();
        if (entries.empty()) {
            sf::Text emptyText(m_font);
            emptyText.setCharacterSize(26);
            emptyText.setFillColor(sf::Color::White);
            emptyText.setString("Brak zapisanych wynikow");
            emptyText.setPosition({230.f, 220.f});
            target.draw(emptyText);
        } else {
            for (std::size_t i = 0; i < entries.size(); ++i) {
                sf::Text line(m_font);
                line.setCharacterSize(28);
                line.setFillColor(i == 0 ? sf::Color::Yellow : sf::Color::White);
                line.setString(
                    std::to_string(i + 1) + ". Poziom " +
                    std::to_string(entries[i].level) + " - " +
                    std::to_string(entries[i].score) + " pkt"
                );
                line.setPosition({210.f, 190.f + static_cast<float>(i) * 60.f});
                target.draw(line);
            }
        }
    }
};