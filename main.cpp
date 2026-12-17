#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <filesystem>
#include "Game.h"

#define MAX_LICZBA_POZIOMOW 4

enum class ScreenState { Menu, Playing, Scores, GameOver, Win, Exiting };

class Menu
{
private:
    sf::Font font;
    std::vector<sf::Text> menu;
    int selectedItem = 0;

public:
    Menu(float width, float height);
    ~Menu() {};
    void przesunG();
    void przesunD();
    int getSelectedItem() { return selectedItem; }
    const sf::Font& getFont() const { return font; }
    void draw(sf::RenderWindow& window);
};

Menu::Menu(float width, float height)
{
    const std::vector<std::filesystem::path> fontPaths = {
        "C:/Windows/Fonts/arial.ttf",
        "arial.ttf"
    };

    bool fontLoaded = false;
    for (const auto& fontPath : fontPaths)
    {
        if (std::filesystem::exists(fontPath) && font.openFromFile(fontPath))
        {
            fontLoaded = true;
            break;
        }
    }

    if (!fontLoaded)
    {
        std::cout << "Blad: nie udalo sie wczytac czcionki arial.ttf\n";
        return;
    }

    sf::Text t(font);
    t.setFillColor(sf::Color::Cyan);
    t.setStyle(sf::Text::Bold);
    t.setString("Nowa gra");
    t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 1.f));
    menu.push_back(t);

    t.setFillColor(sf::Color::White);
    t.setStyle(sf::Text::Regular);
    t.setString("Wczytaj gre");
    t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 2.f));
    menu.push_back(t);

    t.setFillColor(sf::Color::White);
    t.setStyle(sf::Text::Regular);
    t.setString("Ostatnie wyniki");
    t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 3.f));
    menu.push_back(t);

    t.setFillColor(sf::Color::White);
    t.setStyle(sf::Text::Regular);
    t.setString("Wyjscie");
    t.setPosition(sf::Vector2f(width / 3.f, height / (MAX_LICZBA_POZIOMOW + 1) * 4.f));
    menu.push_back(t);
}

void Menu::draw(sf::RenderWindow& window)
{
    for (const auto& item : menu)
    {
        window.draw(item);
    }
}

void Menu::przesunG()
{
    if (menu.empty()) return;
    if (selectedItem >= 0 && selectedItem < MAX_LICZBA_POZIOMOW)
    {
        menu[selectedItem].setFillColor(sf::Color::White);
        menu[selectedItem].setStyle(sf::Text::Regular);
        selectedItem--;
        if (selectedItem < 0)
            selectedItem = MAX_LICZBA_POZIOMOW - 1;
        menu[selectedItem].setFillColor(sf::Color::Cyan);
        menu[selectedItem].setStyle(sf::Text::Bold);
    }
}

void Menu::przesunD()
{
    if (menu.empty()) return;
    if (selectedItem >= 0 && selectedItem < MAX_LICZBA_POZIOMOW)
    {
        menu[selectedItem].setFillColor(sf::Color::White);
        menu[selectedItem].setStyle(sf::Text::Regular);
        selectedItem++;
        if (selectedItem >= MAX_LICZBA_POZIOMOW)
            selectedItem = 0;
        menu[selectedItem].setFillColor(sf::Color::Cyan);
        menu[selectedItem].setStyle(sf::Text::Bold);
    }
}

void saveScore(const std::string& filename, const std::string& result, int score)
{
    std::ofstream file(filename, std::ios::app);
    if (file.is_open())
    {
        file << result << " - " << score << " pkt\n";
        file.close();
    }
}

std::vector<std::string> loadScores(const std::string& filename)
{
    std::vector<std::string> scores;
    std::ifstream file(filename);
    if (!file.is_open()) return scores;

    std::string line;
    while (std::getline(file, line))
    {
        scores.push_back(line);
    }
    file.close();
    return scores;
}

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
    const sf::Font& font = menu.getFont();
    Game game;
    ScreenState currentState = ScreenState::Menu;
    sf::Clock deltaClock;
    std::vector<std::string> lastScores;

    while (window.isOpen())
    {
        sf::Time dt = deltaClock.restart();

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (currentState == ScreenState::Menu)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up)
                    {
                        menu.przesunG();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Down)
                    {
                        menu.przesunD();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter)
                    {
                        if (menu.getSelectedItem() == 0)
                        {
                            game.reset();
                            currentState = ScreenState::Playing;
                        }
                        else if (menu.getSelectedItem() == 1)
                        {
                            if (game.loadGame("zapis.txt"))
                            {
                                std::cout << "Gra wczytana!\n";
                                currentState = ScreenState::Playing;
                            }
                            else
                            {
                                std::cout << "Blad: nie znaleziono pliku zapis.txt\n";
                            }
                        }
                        else if (menu.getSelectedItem() == 2)
                        {
                            lastScores = loadScores("wyniki.txt");
                            currentState = ScreenState::Scores;
                        }
                        else if (menu.getSelectedItem() == 3)
                        {
                            currentState = ScreenState::Exiting;
                        }
                    }
                }
                else if (currentState == ScreenState::Playing)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = ScreenState::Menu;
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::F5)
                    {
                        if (game.saveGame("zapis.txt"))
                        {
                            std::cout << "Gra zapisana!\n";
                        }
                        else
                        {
                            std::cout << "Blad zapisu gry!\n";
                        }
                    }
                }
                else if (currentState == ScreenState::Scores)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape ||
                        keyPressed->scancode == sf::Keyboard::Scancode::Enter)
                    {
                        currentState = ScreenState::Menu;
                    }
                }
                else if (currentState == ScreenState::GameOver || currentState == ScreenState::Win)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter ||
                        keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = ScreenState::Menu;
                    }
                }
            }
        }

        if (currentState == ScreenState::Exiting)
        {
            window.close();
            break;
        }

        if (currentState == ScreenState::Playing)
        {
            game.update(dt);
            if (game.isGameOver())
            {
                saveScore("wyniki.txt", "Przegrana", game.getScore());
                currentState = ScreenState::GameOver;
            }
            else if (game.isWin())
            {
                saveScore("wyniki.txt", "Wygrana", game.getScore());
                currentState = ScreenState::Win;
            }
        }

        window.clear(sf::Color(20, 20, 30));

        if (currentState == ScreenState::Menu)
        {
            menu.draw(window);
        }
        else if (currentState == ScreenState::Playing)
        {
            game.render(window);
        }
        else if (currentState == ScreenState::Scores)
        {
            sf::Text title(font);
            title.setString("Ostatnie wyniki");
            title.setFillColor(sf::Color::Cyan);
            title.setCharacterSize(32);
            title.setPosition({260.f, 40.f});
            window.draw(title);

            if (lastScores.empty())
            {
                sf::Text emptyText(font);
                emptyText.setString("Brak zapisanych wynikow.");
                emptyText.setFillColor(sf::Color::White);
                emptyText.setCharacterSize(24);
                emptyText.setPosition({240.f, 150.f});
                window.draw(emptyText);
            }
            else
            {
                int startIdx = (lastScores.size() > 10) ? static_cast<int>(lastScores.size()) - 10 : 0;
                float yPos = 120.f;
                for (int i = startIdx; i < static_cast<int>(lastScores.size()); ++i)
                {
                    sf::Text lineText(font);
                    lineText.setString(lastScores[i]);
                    lineText.setFillColor(sf::Color::White);
                    lineText.setCharacterSize(22);
                    lineText.setPosition({260.f, yPos});
                    window.draw(lineText);
                    yPos += 35.f;
                }
            }

            sf::Text backText(font);
            backText.setString("[Enter / ESC] Powrot do menu");
            backText.setFillColor(sf::Color::Yellow);
            backText.setCharacterSize(20);
            backText.setPosition({240.f, 520.f});
            window.draw(backText);
        }
        else if (currentState == ScreenState::GameOver)
        {
            sf::Text title(font);
            title.setString("PRZEGRALES!");
            title.setFillColor(sf::Color::Red);
            title.setCharacterSize(42);
            title.setStyle(sf::Text::Bold);
            title.setPosition({250.f, 180.f});
            window.draw(title);

            sf::Text scoreText(font);
            scoreText.setString("Wynik: " + std::to_string(game.getScore()) + " pkt");
            scoreText.setFillColor(sf::Color::White);
            scoreText.setCharacterSize(26);
            scoreText.setPosition({300.f, 260.f});
            window.draw(scoreText);

            sf::Text backText(font);
            backText.setString("[Enter / ESC] Wyjdz do menu");
            backText.setFillColor(sf::Color::Cyan);
            backText.setCharacterSize(22);
            backText.setPosition({250.f, 350.f});
            window.draw(backText);
        }
        else if (currentState == ScreenState::Win)
        {
            sf::Text title(font);
            title.setString("WYGRALES!");
            title.setFillColor(sf::Color::Green);
            title.setCharacterSize(42);
            title.setStyle(sf::Text::Bold);
            title.setPosition({270.f, 180.f});
            window.draw(title);

            sf::Text scoreText(font);
            scoreText.setString("Wynik: " + std::to_string(game.getScore()) + " pkt");
            scoreText.setFillColor(sf::Color::White);
            scoreText.setCharacterSize(26);
            scoreText.setPosition({300.f, 260.f});
            window.draw(scoreText);

            sf::Text backText(font);
            backText.setString("[Enter / ESC] Wyjdz do menu");
            backText.setFillColor(sf::Color::Cyan);
            backText.setCharacterSize(22);
            backText.setPosition({250.f, 350.f});
            window.draw(backText);
        }

        window.display();
    }

    return 0;
}