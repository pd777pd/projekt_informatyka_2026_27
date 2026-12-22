#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class Menu {
private:
    sf::Font m_font;
    bool m_fontLoaded = false;
    std::string m_title;
    std::vector<std::string> m_labels;
    std::vector<sf::Text> m_items;
    int m_selectedItem = 0;

    void updateSelectionStyle();

public:
    Menu(float width, float height);
    Menu(float width,
         float height,
         const std::vector<std::string>& options,
         const std::string& title = "");

    Menu(const Menu&) = delete;
    Menu& operator=(const Menu&) = delete;
    Menu(Menu&&) = delete;
    Menu& operator=(Menu&&) = delete;
    ~Menu() = default;

    void przesunG();
    void przesunD();
    int getSelectedItem() const { return m_selectedItem; }
    int getItemCount() const { return static_cast<int>(m_labels.size()); }
    void resetSelection();
    void draw(sf::RenderTarget& target) const;
};