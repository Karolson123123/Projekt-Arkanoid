#include <cassert>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <vector>
#include "Game.h"

void testStone()
{
    Stone blok({10.f, 20.f}, {50.f, 25.f}, 2);
    assert(blok.getHP() == 2);
    assert(!blok.isDestroyed());

    blok.trafienie();
    assert(blok.getHP() == 1);
    assert(!blok.isDestroyed());

    blok.trafienie();
    assert(blok.getHP() == 0);
    assert(blok.isDestroyed());
    blok.trafienie();
    assert(blok.getHP() == 0);
    assert(blok.isDestroyed());
}

void testPaletkaBounds()
{

    Paletka pal(10.f, 540.f, 10.f, 100.f, 20.f);
    pal.clampToBounds(800.f);
    assert(std::abs(pal.getX() - 50.f) < 0.001f);
    pal.setPosition({790.f, 540.f});
    pal.clampToBounds(800.f);
    assert(std::abs(pal.getX() - 750.f) < 0.001f);
}

void testPilkaCollideStone()
{
    Stone blok({100.f, 100.f}, {60.f, 25.f}, 2);
    Pilka pilka(130.f, 130.f, 0.f, -5.f, 8.f);

    bool hit = pilka.collideStone(blok);
    assert(hit);
    assert(blok.getHP() == 1);
    assert(pilka.getVy() > 0.f); 
}

void testGameStateSaveLoad()
{
    const std::string filename = "test_save_tmp.txt";

    Paletka palSave(300.f, 540.f, 8.f, 100.f, 20.f);
    Pilka pilkaSave(250.f, 400.f, 4.f, -3.f, 8.f);
    std::vector<Stone> blokiSave;
    blokiSave.emplace_back(sf::Vector2f{10.f, 50.f}, sf::Vector2f{80.f, 25.f}, 3);
    blokiSave.emplace_back(sf::Vector2f{100.f, 50.f}, sf::Vector2f{80.f, 25.f}, 1);

    GameState saved;
    saved.capture(palSave, pilkaSave, blokiSave);
    assert(saved.saveToFile(filename));

    GameState loaded;
    assert(loaded.loadFromFile(filename));

    Paletka palLoad;
    Pilka pilkaLoad;
    std::vector<Stone> blokiLoad;
    loaded.apply(palLoad, pilkaLoad, blokiLoad, {80.f, 25.f});

    assert(std::abs(palLoad.getX() - 300.f) < 0.001f);
    assert(std::abs(palLoad.getY() - 540.f) < 0.001f);
    assert(std::abs(pilkaLoad.getX() - 250.f) < 0.001f);
    assert(std::abs(pilkaLoad.getY() - 400.f) < 0.001f);
    assert(std::abs(pilkaLoad.getVx() - 4.f) < 0.001f);
    assert(std::abs(pilkaLoad.getVy() - (-3.f)) < 0.001f);
    assert(blokiLoad.size() == 2);
    assert(blokiLoad[0].getHP() == 3);
    assert(blokiLoad[1].getHP() == 1);

    std::remove(filename.c_str());
}

int main()
{
    testStone();
    testPaletkaBounds();
    testPilkaCollideStone();
    testGameStateSaveLoad();

    std::cout << "Wszystkie testy zaliczone pomyslnie!" << std::endl;
    return 0;
}
