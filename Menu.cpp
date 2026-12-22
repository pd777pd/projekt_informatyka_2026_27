#include "Menu.h"
#include <iostream>
#include <filesystem>

Menu::Menu(float width, float height)
    : Menu(width,
           height,
           {"Nowa gra", "Wczytaj gre", "Ostatnie wyniki", "Wyjscie"}) {}

Menu::Menu(float width,
           float height,
           const std::vector<std::string>& options,
           const std::string& title)
    : m_title(title), m_labels(options) {
    for (const char* path : {"arial.ttf", "C:/Windows/Fonts/arial.ttf"}) {
        if (std::filesystem::exists(path) && m_font.openFromFile(path)) {
            m_fontLoaded = true;
            break;
        }
    }
    if (!m_fontLoaded) {
        return;
    }

    const float posX = m_title.empty() ? width / 3.f : width / 4.f;
    const float stepY = height / static_cast<float>(m_labels.size() + 1);

    m_items.reserve(m_labels.size());
    for (std::size_t i = 0; i < m_labels.size(); ++i) {
        sf::Text t(m_font);
        t.setCharacterSize(30);
        t.setString(m_labels[i]);
        t.setPosition({posX, stepY * static_cast<float>(i + 1)});
        m_items.push_back(t);
    }

    updateSelectionStyle();
}

void Menu::updateSelectionStyle() {
    if (m_items.size() != m_labels.size()) {
        return;
    }

    for (std::size_t i = 0; i < m_items.size(); ++i) {
        if (static_cast<int>(i) == m_selectedItem) {
            m_items[i].setFillColor(sf::Color::Cyan);
            m_items[i].setStyle(sf::Text::Bold);
        } else {
            m_items[i].setFillColor(sf::Color::White);
            m_items[i].setStyle(sf::Text::Regular);
        }
    }
}

void Menu::draw(sf::RenderTarget& target) const {
    if (m_fontLoaded && !m_title.empty()) {
        sf::Text titleText(m_font);
        titleText.setCharacterSize(32);
        titleText.setStyle(sf::Text::Bold);
        titleText.setFillColor(sf::Color::Yellow);
        titleText.setString(m_title);
        titleText.setPosition({200.f, 55.f});
        target.draw(titleText);
    }

    for (const auto& item : m_items) {
        target.draw(item);
    }
}

void Menu::przesunG() {
    if (m_labels.empty()) {
        return;
    }

    m_selectedItem--;
    if (m_selectedItem < 0) {
        m_selectedItem = static_cast<int>(m_labels.size()) - 1;
    }
    updateSelectionStyle();
}

void Menu::przesunD() {
    if (m_labels.empty()) {
        return;
    }

    m_selectedItem++;
    if (m_selectedItem >= static_cast<int>(m_labels.size())) {
        m_selectedItem = 0;
    }
    updateSelectionStyle();
}

void Menu::resetSelection() {
    m_selectedItem = 0;
    updateSelectionStyle();
}