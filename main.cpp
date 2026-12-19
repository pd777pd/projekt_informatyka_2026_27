#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include "Menu.h"
#include "Game.h"
#include "GameState.h"

enum class GameState { Menu, Playing, Scores, Exiting };

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
    Game game;
    GameState currentState = GameState::Menu;
    sf::Clock deltaClock;

    bool isPaused = false;

    while (window.isOpen()) {
        sf::Time dt = deltaClock.restart();

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (currentState == GameState::Playing && keyPressed->code == sf::Keyboard::Key::F5) {
                    GameStateSnapshot state;
                    state.capture(game.getPaletka(), game.getPilka(), game.getBloki());

                    if (state.saveToFile("zapis.txt")) {
                        std::cout << "Gra zapisana!" << std::endl;
                    }
                }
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
                                isPaused = false;
                            } else if (menu.getSelectedItem() == 1) {
                                GameStateSnapshot state;
                                if (state.loadFromFile("zapis.txt")) {
                                    state.apply(game.getPaletka(), game.getPilka(), game.getBloki(), game.getBlockSize());
                                    currentState = GameState::Playing;
                                    isPaused = true;
                                    std::cout << "Gra wczytana!\n";
                                } else {
                                    std::cout << "Blad: nie udalo sie wczytac zapis.txt\n";
                                }
                            } else if (menu.getSelectedItem() == 2) {
                                std::cout << "Ostatnie wyniki...\n";
                                currentState = GameState::Scores;
                            } else if (menu.getSelectedItem() == 3) {
                                currentState = GameState::Exiting;
                                window.close();
                            }
                        }
                        break;

                    case GameState::Playing:
                        if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                            currentState = GameState::Menu;
                            isPaused = false;
                        } else if (keyPressed->code == sf::Keyboard::Key::P ||
                                keyPressed->code == sf::Keyboard::Key::Space) {
                            isPaused = !isPaused;
                        }
                        break;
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

        if (currentState == GameState::Playing && !isPaused) {
            game.update(dt);
            if (game.isGameOver()) {
                currentState = GameState::Menu;
                game = Game();
                isPaused = false;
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