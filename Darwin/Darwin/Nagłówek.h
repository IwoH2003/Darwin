/** @file */
#pragma once
#ifndef NAGLOWEK_H
#define NAGLOWEK_H

#include <iostream>
#include <random>
#include <chrono>
#include <cmath>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>

/** Funkcja odczytaj_plik sluzy do odczytania osobnikow z pliku
*   @param nazwa_pliku oznacza nazwe pliku do odczytanie
*   @return zwraca odczytany plik w potaci wektora wektorow
*/
std::vector<std::vector<int>> odczytaj_plik(const std::string& nazwa_pliku);
/** Funkcja funkcja dopasowania sluzy do obliczenia wartosci dopasowania osobnika do spoleczenstwa
*   @param osobnikint oznacza osobnika, dla ktorego sprawdzana jest funkcja dopasowania
*   @return zwraca wartosc funkcji dopasowania w postaci double
*/
double funkcja_dopasowania(std::vector <int> osobnikint);
/** Funkcja zapisz_plik sluzy do zapisania populacji w pliku docelowym
*   @param nazwa_pliku oznacza nazwe pliku do zapisania
*   @param populacja oznacza populacje postaci wektora wektorow do zapisania
*   @return nie zwraca niczego
*/
void zapisz_plik(const std::string& nazwa_pliku, std::vector<std::vector<int>> populacja);
/** Funkcja symulacja dana liczbe razy (parmetr p) losuje dwoch osobnikow i krzyzuje ich dana liczbe razy (parametr k) oraz porownuje funkcje dopasowania wszystkich osobnikow z wskaznikami wymierania (parametr w) i rozmnazania (parametr r) 
*   @param odczytany_plik oznacza populacje w postaci wektora wektorow
*   @param p oznacza przekazana przez uzytkownika liczbe pokolen symulacji
*   @param k oznacza przekazana przez uzytkownika liczbe krzyzowan w jednym pokoleniu
*   @param w oznacza przekazana przez uzytkownika wartosc wskaznika wymierania
*   @param r oznacza przekazana przez uzytkownika wartosc wskaznika rozmnazania
*   @return zwraca postac populacji w formie wektora wektorow
*/
std::vector<std::vector<int>> symulacja(std::vector<std::vector<int>>& odczytany_plik, int& p, int& k, double& w, double& r);

#endif
