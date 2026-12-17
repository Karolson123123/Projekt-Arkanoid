Arkanoid C++ / SFML

Prosta gra typu Arkanoid napisana w C++ z wykorzystaniem bibliotek SFML3.1.

Sterowanie 
</> / A,D - ruch paletką lewo/prawo
Enter - zatweirdzenie wyboru w menu
F5 - zapisanie stanu gry
ESC - powrót

main.cpp - główna pętla, menu, stany ekranów
Game.h - odpowiada za klasy
Game.cpp - obsluguje fizyke rozgrywki, poruszanie, zderzenia
tests.cpp testy jednostrkowe klas
run.bat - skrypt do kompilacji gry 

Aby zrobic testy jednostkowe musimy wpisac w powerShellu nastepujące komendy
C:\Users\pc\Desktop\szpon\mingw64\bin\g++.exe -std=c++17 -c tests.cpp -I"C:\Users\pc\Desktop\szpon\SFML-3.1.0\include"
C:\Users\pc\Desktop\szpon\mingw64\bin\g++.exe -std=c++17 -c Game.cpp -I"C:\Users\pc\Desktop\szpon\SFML-3.1.0\include"
C:\Users\pc\Desktop\szpon\mingw64\bin\g++.exe tests.o Game.o -o tests -L"C:\Users\pc\Desktop\szpon\SFML-3.1.0\lib" -lsfml-graphics -lsfml-window -lsfml-system.\tests.exe
