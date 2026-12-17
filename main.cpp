#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include "Menu.h"
#include "Game.h"

enum class GameState { Menu, Playing, Scores, Exiting };

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
    Game game;
    GameState currentState = GameState::Menu;
    sf::Clock deltaClock;

    while (window.isOpen()) {
        sf::Time dt = deltaClock.restart();

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                switch (currentState) {
                    case GameState::Menu:
                        if (keyPressed->scancode == sf::Keyboard::Scancode::Up) {
                            menu.przesunG();
                        } else if (keyPressed->scancode == sf::Keyboard::Scancode::Down) {
                            menu.przesunD();
                        } else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                            if (menu.getSelectedItem() == 0) {
                                currentState = GameState::Playing;
                            } else if (menu.getSelectedItem() == 1) {
                                std::cout << "Ostatnie wyniki...\n";
                                currentState = GameState::Scores;
                            } else if (menu.getSelectedItem() == 2) {
                                currentState = GameState::Exiting;
                                window.close();
                            }
                        }
                        break;

                    case GameState::Playing:
                    case GameState::Scores:
                        if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                            currentState = GameState::Menu;
                        }
                        break;

                    case GameState::Exiting:
                        break;
                }
            }
        }

        if (currentState == GameState::Playing) {
            game.update(dt);
            if (game.isGameOver()) {
                currentState = GameState::Exiting;
                window.close();
            }
        }

        window.clear();

        if (currentState == GameState::Menu) {
            menu.draw(window);
        } else if (currentState == GameState::Playing) {
            game.render(window);
        }

        window.display();
    }

    return 0;
}