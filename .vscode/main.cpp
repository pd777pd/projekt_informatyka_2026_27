#include <SFML/Graphics.hpp>

int main() {
    // 1. Utworzenie okna 800x600
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Zadanie 1 - Figury SFML");

    // 2. Czerwony prostokąt (budynek)
    sf::RectangleShape prostokat({200.f, 150.f});
    prostokat.setFillColor(sf::Color::Red);
    prostokat.setPosition({300.f, 350.f});
    prostokat.setOutlineThickness(5.f);
    prostokat.setOutlineColor(sf::Color::White);

    // 3. Zielony trójkąt (dach dopasowany do budynku)
    sf::ConvexShape trojkat(3);
    trojkat.setPoint(0, {280.f, 350.f}); // lewy dolny róg dachu
    trojkat.setPoint(1, {400.f, 230.f}); // szczyt dachu
    trojkat.setPoint(2, {520.f, 350.f}); // prawy dolny róg dachu
    trojkat.setFillColor(sf::Color::Green);
    trojkat.setOutlineThickness(4.f);
    trojkat.setOutlineColor(sf::Color(0, 100, 0)); // ciemnozielone obramowanie

    // 4. Niebieskie koło (słońce)
    sf::CircleShape kolo(50.f);
    kolo.setFillColor(sf::Color::Blue);
    kolo.setPosition({620.f, 50.f});
    kolo.setOutlineThickness(6.f);
    kolo.setOutlineColor(sf::Color::Cyan);

    // Główna pętla programu
    while (window.isOpen()) {
        // Obsługa zdarzeń (np. kliknięcie X w rogu okna)
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        // Czyszczenie okna, rysowanie figur i wyświetlanie klatki
        window.clear(sf::Color(30, 30, 40)); // ciemne tło
        window.draw(prostokat);
        window.draw(trojkat);
        window.draw(kolo);
        window.display();
    }

    return 0;
}