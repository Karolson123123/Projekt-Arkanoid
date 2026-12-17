#include "Game.h"
#include <algorithm>
#include <cmath>
#include <fstream>

const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent, // L = 0
    sf::Color::Red,         // L = 1
    sf::Color::Yellow,      // L = 2
    sf::Color::Blue         // L = 3
};

Stone::Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
    : m_punktyZycia(L), m_jestZniszczony(false)
{
    this->setPosition(startPos);
    this->setSize(rozmiar);
    setOutlineThickness(2.f);
    setOutlineColor(sf::Color::Black);
    aktualizujKolor();
}

void Stone::trafienie()
{
    if (m_jestZniszczony)
        return;

    m_punktyZycia--;
    aktualizujKolor();
    if (m_punktyZycia <= 0)
    {
        m_jestZniszczony = true;
    }
}

void Stone::aktualizujKolor()
{
    if (m_punktyZycia >= 0 && m_punktyZycia < static_cast<int>(m_colorLUT.size()))
    {
        this->setFillColor(m_colorLUT[m_punktyZycia]);
    }
}

bool Stone::isDestroyed() const
{
    return m_jestZniszczony;
}

void Stone::draw(sf::RenderTarget& target) const
{
    if (!m_jestZniszczony)
    {
        target.draw(*this);
    }
}

Pilka::Pilka(float sx, float sy, float svx, float svy, float sr)
{
    x = (sx < 0) ? 100.f : sx;
    y = (sy < 0) ? 100.f : sy;
    r = (sr < 0) ? 20.f : sr;
    vx = svx;
    vy = svy;

    shape.setRadius(r);
    shape.setOrigin({r, r});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::White);
}

void Pilka::move()
{
    x += vx;
    y += vy;
    shape.setPosition({x, y});
}

void Pilka::bounceX()
{
    vx = -vx;
}

void Pilka::bounceY()
{
    vy = -vy;
}

void Pilka::reset(sf::Vector2f pos, sf::Vector2f vel)
{
    x = pos.x;
    y = pos.y;
    vx = vel.x;
    vy = vel.y;
    shape.setPosition({x, y});
}

void Pilka::collideWalls(float width, float height)
{
    if (x - r <= 0 || x + r >= width) {
        bounceX();
    }
    if (y - r <= 0) {
        bounceY();
    }
}

bool Pilka::collidePaddle(const Paletka& p)
{
    float halfW = p.getSzerokosc() / 2.f;
    float halfH = p.getWysokosc() / 2.f;

    if (vy > 0 &&
        x + r >= p.getX() - halfW &&
        x - r <= p.getX() + halfW &&
        y + r >= p.getY() - halfH &&
        y - r <= p.getY() + halfH)
    {
        vy = -std::abs(vy);
        return true;
    }
    return false;
}

bool Pilka::collideStone(Stone& s)
{
    if (s.isDestroyed()) {
        return false;
    }

    sf::Vector2f pos = s.getPosition();
    sf::Vector2f size = s.getSize();

    float closestX = std::clamp(x, pos.x, pos.x + size.x);
    float closestY = std::clamp(y, pos.y, pos.y + size.y);

    float dx = x - closestX;
    float dy = y - closestY;

    if ((dx * dx + dy * dy) <= (r * r))
    {
        if (std::abs(dx) > std::abs(dy)) {
            bounceX();
        } else {
            bounceY();
        }

        s.trafienie();
        return true;
    }

    return false;
}

void Pilka::draw(sf::RenderTarget& target) const
{
    target.draw(shape);
}

Paletka::Paletka(float sx, float sy, float svx, float sw, float sg)
{
    x = (sx < 0) ? 400.f : sx;
    y = sy;
    vx = svx;
    w = sw;
    g = sg;

    shape.setSize({w, g});
    shape.setOrigin({w / 2.f, g / 2.f});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::Red);
}

void Paletka::moveLeft()
{
    x -= vx;
    shape.setPosition({x, y});
}

void Paletka::moveRight()
{
    x += vx;
    shape.setPosition({x, y});
}

void Paletka::clampToBounds(float width)
{
    if (x - w / 2.f < 0) {
        x = w / 2.f;
    }
    if (x + w / 2.f > width) {
        x = width - w / 2.f;
    }
    shape.setPosition({x, y});
}

void Paletka::setPosition(sf::Vector2f pos)
{
    x = pos.x;
    y = pos.y;
    shape.setPosition({x, y});
}

void Paletka::draw(sf::RenderTarget& target) const
{
    target.draw(shape);
}


void GameState::capture(const Paletka& pal, const Pilka& pilka, const std::vector<Stone>& bloki)
{
    paddlePosition = {pal.getX(), pal.getY()};
    ballPosition = {pilka.getX(), pilka.getY()};
    ballVelocity = {pilka.getVx(), pilka.getVy()};

    blocks.clear();
    for (const auto& blok : bloki)
    {
        if (!blok.isDestroyed())
        {
            sf::Vector2f pos = blok.getPosition();
            blocks.push_back({pos.x, pos.y, blok.getHP()});
        }
    }
}

bool GameState::saveToFile(const std::string& filename) const
{
    std::ofstream file(filename);
    if (!file.is_open())
        return false;

    file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
    file << "BALL " << ballPosition.x << " " << ballPosition.y << " "
         << ballVelocity.x << " " << ballVelocity.y << "\n";
    file << "BLOCKS_COUNT " << blocks.size() << "\n";

    for (const auto& block : blocks)
    {
        file << block.x << " " << block.y << " " << block.hp << "\n";
    }

    file.close();
    return true;
}

bool GameState::loadFromFile(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
        return false;

    std::string label;

    if (!(file >> label >> paddlePosition.x >> paddlePosition.y))
        return false;

    if (!(file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y))
        return false;

    int blocksCount = 0;
    if (!(file >> label >> blocksCount))
        return false;

    blocks.clear();
    for (int i = 0; i < blocksCount; ++i)
    {
        float x, y;
        int hp;
        if (!(file >> x >> y >> hp))
            return false;
        blocks.push_back({x, y, hp});
    }

    file.close();
    return true;
}

void GameState::apply(Paletka& p, Pilka& b, std::vector<Stone>& stones, sf::Vector2f blockSize) const
{
    p.setPosition(paddlePosition);
    b.reset(ballPosition, ballVelocity);

    stones.clear();
    for (const auto& data : blocks)
    {
        stones.emplace_back(sf::Vector2f(data.x, data.y), blockSize, data.hp);
    }
}

void Game::initBlocks()
{
    bloki.clear();
    for (int y = 0; y < ILOSC_WIERSZY; y++)
    {
        for (int x = 0; x < ILOSC_KOLUMN; x++)
        {
            float posX = x * (ROZMIAR_BLOKU_X + ODSTEP);
            float posY = OFFSET_Y + y * (ROZMIAR_BLOKU_Y + ODSTEP);
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
            bloki.emplace_back(sf::Vector2f{posX, posY}, sf::Vector2f{ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y}, L);
        }
    }
}

Game::Game()
    : pal(400.f, 540.f, 8.f, 100.f, 20.f)
    , pilka(400.f, 500.f, 4.f, -3.f, 8.f)
{
    initBlocks();
}

void Game::reset()
{
    pal.setPosition({400.f, 540.f});
    pilka.reset({400.f, 500.f}, {4.f, -3.f});
    initBlocks();
    m_isGameOver = false;
    m_isWin = false;
    m_score = 0;
}

void Game::update(sf::Time dt)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        pal.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        pal.moveRight();
    }
    pal.clampToBounds(WIDTH);

    pilka.move();
    pilka.collideWalls(WIDTH, HEIGHT);

    if (pilka.collidePaddle(pal)) {
        std::cout << "HIT PADDLE\n";
    }

    for (auto& blok : bloki) {
        if (pilka.collideStone(blok)) {
            m_score += 10;
            break;
        }
    }

    bool allDestroyed = true;
    for (const auto& blok : bloki) {
        if (!blok.isDestroyed()) {
            allDestroyed = false;
            break;
        }
    }
    if (allDestroyed) {
        std::cout << "WYGRANA!\n";
        m_isWin = true;
    }

    if (pilka.getY() - pilka.getRadius() > HEIGHT) {
        std::cout << "MISS! KONIEC GRY\n";
        m_isGameOver = true;
    }
}

void Game::render(sf::RenderTarget& target)
{
    pal.draw(target);
    pilka.draw(target);
    for (const auto& blok : bloki) {
        blok.draw(target);
    }
}

bool Game::saveGame(const std::string& filename) const
{
    GameState state;
    state.capture(pal, pilka, bloki);
    return state.saveToFile(filename);
}

bool Game::loadGame(const std::string& filename)
{
    GameState state;
    if (!state.loadFromFile(filename))
        return false;

    state.apply(pal, pilka, bloki, {ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y});
    m_isGameOver = false;
    m_isWin = false;
    return true;
}