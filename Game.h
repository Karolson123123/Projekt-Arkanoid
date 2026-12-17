#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#include <array>
#include <vector>
#include <string>

struct BlockData {
    float x, y;
    int hp;
};

class Stone : public sf::RectangleShape
{
private:
    int m_punktyZycia;
    bool m_jestZniszczony;
    static const std::array<sf::Color, 4> m_colorLUT;

public:
    Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L);

    void trafienie();
    void aktualizujKolor();
    bool isDestroyed() const;
    void draw(sf::RenderTarget& target) const;
    int getHP() const { return m_punktyZycia; }
};

class Paletka
{
private:
    float x, y;
    float vx;
    float w, g;
    sf::RectangleShape shape;

public:
    Paletka(float sx = 400.f, float sy = 540.f, float svx = 8.f, float sw = 100.f, float sg = 20.f);
    void moveLeft();
    void moveRight();
    void clampToBounds(float width);
    void setPosition(sf::Vector2f pos);
    void draw(sf::RenderTarget& target) const;
    float getX() const { return x; }
    float getY() const { return y; }
    float getSzerokosc() const { return w; }
    float getWysokosc() const { return g; }
};

class Pilka
{
private:
    float x, y;
    float vx, vy;
    float r;
    sf::CircleShape shape;

public:
    Pilka(float sx = 400.f, float sy = 500.f, float svx = 4.f, float svy = -3.f, float sr = 8.f);
    void move();
    void bounceX();
    void bounceY();
    void reset(sf::Vector2f pos, sf::Vector2f vel);
    void draw(sf::RenderTarget& target) const;
    void collideWalls(float width, float height);
    bool collidePaddle(const Paletka& p);
    bool collideStone(Stone& s);
    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return r; }
};

class GameState
{
private:
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;

public:
    void capture(const Paletka& pal, const Pilka& pilka, const std::vector<Stone>& bloki);
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    void apply(Paletka& p, Pilka& b, std::vector<Stone>& stones, sf::Vector2f blockSize) const;
};

class Game {
private:
    const float WIDTH = 800.f;
    const float HEIGHT = 600.f;
    const float OFFSET_Y = 50.f;
    const float ODSTEP = 2.f;
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * ODSTEP) / ILOSC_KOLUMN;

    Paletka pal;
    Pilka pilka;
    std::vector<Stone> bloki;
    bool m_isGameOver = false;
    bool m_isWin = false;
    int m_score = 0;

    void initBlocks();

public:
    Game();
    void reset();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);
    bool isGameOver() const { return m_isGameOver; }
    bool isWin() const { return m_isWin; }
    int getScore() const { return m_score; }

    bool saveGame(const std::string& filename) const;
    bool loadGame(const std::string& filename);
};