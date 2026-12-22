#include <cassert>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "Game.h"
#include "GameState.h"
#include "Menu.h"
#include "Paletka.h"
#include "Pilka.h"
#include "ScoreHistory.h"
#include "Stone.h"

bool approx(float a, float b, float eps = 0.01f) {
    return std::fabs(a - b) < eps;
}

void testStone() {
    // Niebieski: 3 trafienia -> 5 pkt
    Stone blue({100.f, 50.f}, {50.f, 20.f}, 3);
    assert(blue.getHP() == 3);
    assert(blue.getScoreValue() == 5);
    assert(blue.getFillColor() == sf::Color::Blue);
    assert(blue.trafienie() == 0);
    assert(blue.getFillColor() == sf::Color::Yellow);
    assert(blue.trafienie() == 0);
    assert(blue.getFillColor() == sf::Color::Red);
    assert(blue.trafienie() == 5);
    assert(blue.isDestroyed());
    assert(blue.trafienie() == 0); // brak podwojnego naliczenia

    // Zolty: 2 trafienia -> 2 pkt
    Stone yellow({0.f, 0.f}, {50.f, 20.f}, 2);
    assert(yellow.trafienie() == 0);
    assert(yellow.trafienie() == 2);
    assert(yellow.isDestroyed());

    // Czerwony: 1 trafienie -> 1 pkt
    Stone red({0.f, 0.f}, {50.f, 20.f}, 1);
    assert(red.trafienie() == 1);
    assert(red.isDestroyed());

    // Uszkodzony niebieski po wczytaniu (HP = 2, poczatkowe = 3 -> nadal 5 pkt)
    Stone damagedBlue({0.f, 0.f}, {50.f, 20.f}, 2, 3);
    assert(damagedBlue.getFillColor() == sf::Color::Yellow);
    assert(damagedBlue.trafienie() == 0);
    assert(damagedBlue.trafienie() == 5);

    std::cout << "[OK] stone\n";
}

void testPaletka() {
    Paletka p(400.f, 550.f, 100.f, 20.f, 8.f);
    p.moveLeft();
    assert(approx(p.getX(), 392.f));
    p.moveRight();
    assert(approx(p.getX(), 400.f));

    p.setPosition({10.f, 540.f});
    p.clampToBounds(800.f);
    assert(approx(p.getX(), 50.f));

    p.setPosition({790.f, 540.f});
    p.clampToBounds(800.f);
    assert(approx(p.getX(), 750.f));

    std::cout << "[OK] paletka\n";
}

void testPilka() {
    Pilka b(200.f, 300.f, 4.f, -3.f, 8.f);
    b.move();
    assert(approx(b.getX(), 204.f));
    assert(approx(b.getY(), 297.f));

    b.setPosition({5.f, 100.f});
    b.setVelocity({-4.f, 0.f});
    b.collideWalls(800.f, 600.f);
    assert(approx(b.getVx(), 4.f));

    Paletka p(400.f, 550.f, 100.f, 20.f, 8.f);
    b.setPosition({400.f, 535.f});
    b.setVelocity({0.f, 5.f});
    assert(b.collidePaddle(p));
    assert(approx(b.getVy(), -5.f));

    std::cout << "[OK] pilka\n";
}

void testMenu() {
    Menu mainMenu(800.f, 600.f);
    assert(mainMenu.getItemCount() == 4);
    assert(mainMenu.getSelectedItem() == 0);
    mainMenu.przesunG();
    assert(mainMenu.getSelectedItem() == 3);
    mainMenu.przesunD();
    assert(mainMenu.getSelectedItem() == 0);

    Menu levelMenu(800.f, 600.f, {"Poziom 1", "Poziom 2", "Poziom 3"}, "Wybierz poziom");
    assert(levelMenu.getItemCount() == 3);
    levelMenu.przesunD();
    levelMenu.przesunD();
    assert(levelMenu.getSelectedItem() == 2);
    levelMenu.przesunD();
    assert(levelMenu.getSelectedItem() == 0);
    levelMenu.przesunD();
    levelMenu.resetSelection();
    assert(levelMenu.getSelectedItem() == 0);

    std::cout << "[OK] menu\n";
}

void testScoreHistory() {
    const std::string file = "test_wyniki_tmp.txt";
    ScoreHistory history;

    assert(!history.addResult(0, 10));
    assert(!history.addResult(4, 10));
    assert(!history.addResult(2, -1));
    assert(history.getEntries().empty());

    // Przechowuje maksymalnie 3 ostatnie wyniki (najnowszy na indeksie 0)
    assert(history.addResult(1, 10));
    assert(history.addResult(2, 20));
    assert(history.addResult(3, 30));
    assert(history.addResult(1, 45));

    const auto& entries = history.getEntries();
    assert(entries.size() == 3);
    assert(entries[0].level == 1 && entries[0].score == 45);
    assert(entries[1].level == 3 && entries[1].score == 30);
    assert(entries[2].level == 2 && entries[2].score == 20);

    assert(history.saveToFile(file));
    ScoreHistory loaded;
    assert(loaded.loadFromFile(file));
    assert(loaded.getEntries().size() == 3);
    assert(loaded.getEntries()[0].level == 1 && loaded.getEntries()[0].score == 45);
    assert(!loaded.loadFromFile("nie_ma_takiego_pliku.txt"));

    std::remove(file.c_str());
    std::cout << "[OK] wyniki\n";
}

void testGameState() {
    const std::string file = "test_zapis_tmp.txt";
    const sf::Vector2f blockSize{131.667f, 25.f};

    Paletka p(321.5f, 540.f, 100.f, 20.f, 8.f);
    Pilka b(222.25f, 333.5f, 4.f, -3.f, 8.f);
    std::vector<Stone> blocks;
    blocks.emplace_back(sf::Vector2f{10.f, 50.f}, blockSize, 2, 3);

    GameStateSnapshot saved;
    saved.capture(p, b, blocks, 3, 7);
    assert(saved.saveToFile(file));

    p.setPosition({0.f, 0.f});
    b.setPosition({0.f, 0.f});
    b.setVelocity({0.f, 0.f});
    int level = 1;
    int score = 0;
    std::vector<Stone> out;

    GameStateSnapshot loaded;
    assert(loaded.loadFromFile(file));
    loaded.apply(p, b, out, blockSize, level, score);

    assert(level == 3 && score == 7);
    assert(approx(p.getX(), 321.5f) && approx(b.getX(), 222.25f));
    assert(out.size() == 1);
    assert(out[0].getHP() == 2 && out[0].getInitialHP() == 3);
    assert(out[0].getScoreValue() == 5);

    // Bledny plik nie psuje poprzedniego stanu
    {
        std::ofstream bad(file);
        bad << "ZLY_FORMAT\n";
    }
    assert(!loaded.loadFromFile(file));
    assert(loaded.getLevel() == 3 && loaded.getScore() == 7);

    std::remove(file.c_str());
    std::cout << "[OK] zapis\n";
}

void testGame() {
    // 1. Rozklad blokow na 3 poziomach
    Game g1(1);
    assert(g1.getLevel() == 1 && g1.getBloki().size() == 42);
    for (const auto& b : g1.getBloki()) {
        assert(b.getHP() != 3); // brak niebieskich
    }

    Game g2(2);
    assert(g2.getLevel() == 2 && g2.getBloki().size() == 42);

    Game g3(3);
    assert(g3.getLevel() == 3 && g3.getBloki().size() == 24); // co drugi rzad pusty

    // 2. Punktacja (5, 2, 1), zapis/odczyt poziomu i wygrana
    const std::string file = "test_gra_tmp.txt";
    Game game(3);
    auto& blocks = game.getBloki();
    blocks.clear();
    blocks.emplace_back(sf::Vector2f{50.f, 100.f}, game.getBlockSize(), 3);  // niebieski
    blocks.emplace_back(sf::Vector2f{250.f, 100.f}, game.getBlockSize(), 2); // zolty
    blocks.emplace_back(sf::Vector2f{450.f, 100.f}, game.getBlockSize(), 1); // czerwony

    // Pierwsze trafienie w niebieski + zapis w trakcie gry
    game.getPilka().setPosition({100.f, 136.f});
    game.getPilka().setVelocity({0.f, -4.f});
    game.step(false, false);
    assert(game.getScore() == 0);
    assert(game.saveGame(file));

    // Wczytanie do gry ustawionej na poziom 1 powinno przywrocic poziom 3
    Game loaded(1);
    assert(loaded.loadGame(file));
    assert(loaded.getLevel() == 3);
    assert(loaded.getBloki()[0].getHP() == 2);
    assert(loaded.getBloki()[0].getInitialHP() == 3);

    // Dwa kolejne trafienia w niebieski -> +5 pkt
    loaded.getPilka().setPosition({100.f, 136.f});
    loaded.getPilka().setVelocity({0.f, -4.f});
    loaded.step(false, false);
    loaded.getPilka().setPosition({100.f, 136.f});
    loaded.getPilka().setVelocity({0.f, -4.f});
    loaded.step(false, false);
    assert(loaded.getScore() == 5);

    // Dwa trafienia w zolty -> +2 pkt (razem 7)
    loaded.getPilka().setPosition({300.f, 136.f});
    loaded.getPilka().setVelocity({0.f, -4.f});
    loaded.step(false, false);
    loaded.getPilka().setPosition({300.f, 136.f});
    loaded.getPilka().setVelocity({0.f, -4.f});
    loaded.step(false, false);
    assert(loaded.getScore() == 7);

    // Czerwony (ostatni blok) -> +1 pkt (razem 8) i wygrana
    loaded.getPilka().setPosition({500.f, 136.f});
    loaded.getPilka().setVelocity({0.f, -4.f});
    loaded.step(false, false);
    assert(loaded.getScore() == 8);
    assert(loaded.isVictory() && loaded.isGameOver());

    // 3. Przegrana po wypadnieciu pilki
    Game lost(2);
    lost.getPilka().setPosition({400.f, 610.f});
    lost.getPilka().setVelocity({0.f, 5.f});
    lost.step(false, false);
    assert(lost.isGameOver() && !lost.isVictory());

    std::remove(file.c_str());
    std::cout << "[OK] gra\n";
}

int main(int argc, char* argv[]) {
    std::string wybor = (argc > 1) ? argv[1] : "all";
    int uruchomione = 0;

    if (wybor == "all" || wybor == "stone")   { testStone();        uruchomione++; }
    if (wybor == "all" || wybor == "paletka") { testPaletka();      uruchomione++; }
    if (wybor == "all" || wybor == "pilka")   { testPilka();        uruchomione++; }
    if (wybor == "all" || wybor == "menu")    { testMenu();         uruchomione++; }
    if (wybor == "all" || wybor == "wyniki")  { testScoreHistory(); uruchomione++; }
    if (wybor == "all" || wybor == "zapis")   { testGameState();    uruchomione++; }
    if (wybor == "all" || wybor == "gra")     { testGame();         uruchomione++; }

    if (uruchomione == 0) {
        std::cout << "Nieznany test: " << wybor << "\n";
        std::cout << "Dostepne: all, stone, paletka, pilka, menu, wyniki, zapis, gra\n";
        return 1;
    }

    std::cout << "\nZaliczono " << uruchomione << " zestaw(y) testow.\n";
    return 0;
}