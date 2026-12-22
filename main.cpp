#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include "Game.h"
#include "Menu.h"
#include "ScoreHistory.h"
#include "ScoresView.h"

enum class GameState { Menu, LevelSelect, Playing, Scores, Exiting };

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    const float winWidth = static_cast<float>(window.getSize().x);
    const float winHeight = static_cast<float>(window.getSize().y);

    Menu menu(winWidth, winHeight);
    Menu levelMenu(
        winWidth,
        winHeight,
        {
            "Poziom 1",
            "Poziom 2",
            "Poziom 3"
        },
        "Wybierz poziom trudnosci"
    );

    ScoreHistory scoreHistory;
    scoreHistory.loadFromFile("wyniki.txt");
    ScoresView scoresView;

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
                switch (currentState) {
                    case GameState::Menu:
                        if (keyPressed->scancode == sf::Keyboard::Scancode::Up) {
                            menu.przesunG();
                        } else if (keyPressed->scancode == sf::Keyboard::Scancode::Down) {
                            menu.przesunD();
                        } else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                            if (menu.getSelectedItem() == 0) {
                                levelMenu.resetSelection();
                                currentState = GameState::LevelSelect;
                            } else if (menu.getSelectedItem() == 1) {
                                if (game.loadGame("zapis.txt")) {
                                    currentState = GameState::Playing;
                                    isPaused = true;
                                    std::cout << "Gra wczytana (poziom " << game.getLevel()
                                              << ", wynik " << game.getScore() << ")!\n";
                                } else {
                                    std::cout << "Blad: nie udalo sie wczytac zapis.txt\n";
                                }
                            } else if (menu.getSelectedItem() == 2) {
                                currentState = GameState::Scores;
                            } else if (menu.getSelectedItem() == 3) {
                                currentState = GameState::Exiting;
                                window.close();
                            }
                        }
                        break;

                    case GameState::LevelSelect:
                        if (keyPressed->scancode == sf::Keyboard::Scancode::Up) {
                            levelMenu.przesunG();
                        } else if (keyPressed->scancode == sf::Keyboard::Scancode::Down) {
                            levelMenu.przesunD();
                        } else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                            const int chosenLevel = levelMenu.getSelectedItem() + 1;
                            game = Game(chosenLevel);
                            currentState = GameState::Playing;
                            isPaused = false;
                        } else if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                            currentState = GameState::Menu;
                        }
                        break;

                    case GameState::Playing:
                        if (keyPressed->code == sf::Keyboard::Key::F5) {
                            if (game.saveGame("zapis.txt")) {
                                std::cout << "Gra zapisana (poziom " << game.getLevel()
                                          << ", wynik " << game.getScore() << ")!\n";
                            }
                        } else if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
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
                const int finalLevel = game.getLevel();
                const int finalScore = game.getScore();
                scoreHistory.addResult(finalLevel, finalScore);
                if (!scoreHistory.saveToFile("wyniki.txt")) {
                    std::cerr << "Blad zapisu wynikow do wyniki.txt\n";
                }

                std::cout << (game.isVictory() ? "Wygrana! " : "Koniec gry! ")
                          << "Poziom: " << finalLevel
                          << ", Wynik: " << finalScore << "\n";

                currentState = GameState::Menu;
                game = Game();
                isPaused = false;
            }
        }

        window.clear();

        if (currentState == GameState::Menu) {
            menu.draw(window);
        } else if (currentState == GameState::LevelSelect) {
            levelMenu.draw(window);
        } else if (currentState == GameState::Playing) {
            game.render(window);
        } else if (currentState == GameState::Scores) {
            scoresView.draw(window, scoreHistory);
        }

        window.display();
    }

    return 0;
}