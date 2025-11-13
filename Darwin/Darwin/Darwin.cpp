/** @file */
#include "Nagłówek.h"

int main(int argc, char* argv[])
{
	std::string plik_wejsciowy, plik_wyjsciowy;
	double w = NULL, r = NULL;
	int p = NULL, k = NULL;
	for (int i = 1; i < argc; i++)
	{
		if (std::string(argv[i]) == "-i")
		{
			if (i == argc - 1)
			{
				std::cout << "Brakuje pliku wejściowego!" << std::endl;
				return 0;
			}
			plik_wejsciowy = argv[i + 1];
		}
		else if (std::string(argv[i]) == "-o")
		{
			if (i == argc - 1)
			{
				std::cout << "Brakuje pliku wyjściowego!" << std::endl;
				return 0;
			}
			plik_wyjsciowy = argv[i + 1];
		}	
		else if (std::string(argv[i]) == "-w")
		{
			if (i == argc - 1)
			{
				std::cout << "Brakuje współczynnika wymierania w!" << std::endl;
				return 0;
			}
			w = atof(argv[i + 1]);
		}	
		else if (std::string(argv[i]) == "-r")
		{
			if (i == argc - 1)
			{
				std::cout << "Brakuje współczynnika rozmnażania r!" << std::endl;
				return 0;
			}
			r = atof(argv[i + 1]);
		}	
		else if (std::string(argv[i]) == "-p")
		{
			if (i == argc - 1)
			{
				std::cout << "Brakuje liczby pokoleń p!" << std::endl;
				return 0;
			}
			p = atoi(argv[i + 1]);
		}	
		else if (std::string(argv[i]) == "-k")
		{
			if (i == argc - 1)
			{
				std::cout << "Brakuje liczby k par osobników losowanych do krzyżowania!" << std::endl;
				return 0;
			}
			k = atoi(argv[i + 1]);
		}
	}
	if (plik_wejsciowy.empty())
	{
		std::cout << "Brakuje pliku wejściowego!" << std::endl;
		return 0;
	}
	if (plik_wyjsciowy.empty())
	{
		std::cout << "Brakuje pliku wyjściowego!" << std::endl;
		return 0;
	}
	if (w == NULL)
	{
		std::cout << "Brakuje współczynnika wymierania w!" << std::endl;
		return 0;
	}
	if (r == NULL)
	{
		std::cout << "Brakuje współczynnika rozmnażania r!" << std::endl;
		return 0;
	}
	if (p == NULL)
	{
		std::cout << "Brakuje liczby pokoleń p!" << std::endl;
		return 0;
	}
	if (k == NULL)
	{
		std::cout << "Brakuje liczby k par osobników losowanych do krzyżowania!" << std::endl;
		return 0;
	}

	if (r < w)
	{
		std::cout << "Wspolczynnik wymierania jest wiekszy od wspolczynnika rozmnazania!" << std::endl;
		return 0;
	}

	std::vector<std::vector<int>> odczytany_plik = odczytaj_plik(plik_wejsciowy);

	if (odczytany_plik.empty())
	{
		std::cout << "PLik z osobnikami populacji jest pusty lub nie zawiera danych w postaci ciągów liczb naturalnych!" << std::endl;
		return 0;
	}

	/*std::cout << "Populacja poczatkowa" << std::endl;
	for (const auto& osobnikint : odczytany_plik)
	{
		for (const int skladnik_chromosomu : osobnikint)
			std::cout << skladnik_chromosomu << " ";
		std::cout << std::endl;
	}
	std::cout << odczytany_plik.size() << std::endl;*/
	odczytany_plik = symulacja(odczytany_plik, p, k, w, r);


	/*std::cout << "Populacja po symulacji" << std::endl;
	for (const auto& osobnikint : odczytany_plik)
	{
		for (const int skladnik_chromosomu : osobnikint)
			std::cout << skladnik_chromosomu << " ";
		std::cout << std::endl;
	}
	std::cout << "Rozmiar populacji po symulacji: " << odczytany_plik.size() << std::endl;*/

	zapisz_plik(plik_wyjsciowy, odczytany_plik);

	return 0;

}


