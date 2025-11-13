/** @file */

#include "Nag³ówek.h"

std::vector<std::vector<int>> odczytaj_plik(const std::string& nazwa_pliku)
{
	std::vector<std::vector<int>> populacja;
	std::ifstream plik_z_osobnikami(nazwa_pliku);
	std::string osobnik;
	while (std::getline(plik_z_osobnikami, osobnik))
	{
		std::stringstream chromosom;
		chromosom << osobnik;
		std::vector<int> osobnikint;
		int skladnik_chromosomu;
		while (chromosom >> skladnik_chromosomu)
			osobnikint.push_back(skladnik_chromosomu);
		populacja.push_back(osobnikint);
	}

	std::vector<std::vector<int>> populacja_koncowa;

	for (int i = 0; i < populacja.size(); i++)
		if (populacja[i].size() != 0)
			populacja_koncowa.push_back(populacja[i]);

	return populacja_koncowa;
}
double funkcja_dopasowania(std::vector<int> osobnikint)
{
	double wynik = 0;
	for (int i = 0; i < osobnikint.size(); i++)
		wynik += osobnikint[i];

	return wynik;
}
void zapisz_plik(const std::string& nazwa_pliku, std::vector<std::vector<int>> populacja)
{
	std::ofstream plik(nazwa_pliku);
	std::vector<int> osobnik;
	if (plik)
	{
		for (int i = 0; i < populacja.size(); i++)
		{
			osobnik = populacja[i];
			for (int j = 0; j < osobnik.size(); j++)
			{
				plik << osobnik[j] << ' ';
			}
			plik << std::endl;
		}

		plik.close();
	}
}
std::vector<std::vector<int>> symulacja(std::vector<std::vector<int>>& odczytany_plik, int & p, int & k, double & w, double & r)
{
	for (int i = 0; i < p; i++)
	{
		std::vector<std::vector<int>> wielkosc_populacji = odczytany_plik;

		for (int i = 0; i < k; i++)
		{
			std::default_random_engine silnik(std::chrono::system_clock::now().time_since_epoch().count());
			std::uniform_int_distribution<int> losowy_osobnik1(0, wielkosc_populacji.size() - 1);

			int wylosowany_osobnik1 = losowy_osobnik1(silnik);
			std::vector<int> pomocniczy1 = odczytany_plik[wylosowany_osobnik1];

			/*std::cout << "Pomocniczy1: ";
			for (int i = 0; i < pomocniczy1.size(); i++)
				std::cout << pomocniczy1[i] << " ";
			std::cout << std::endl;*/

			int wylosowany_osobnik2;
			do
			{
				std::uniform_int_distribution<int> losowy_osobnik2(0, wielkosc_populacji.size() - 1);
				wylosowany_osobnik2 = losowy_osobnik2(silnik);
			} while (wylosowany_osobnik2 == wylosowany_osobnik1);

			std::vector<int> pomocniczy2 = odczytany_plik[wylosowany_osobnik2];

			/*std::cout << "Pomocniczy2: ";
			for (int i = 0; i < pomocniczy2.size(); i++)
				std::cout << pomocniczy2[i] << " ";
			std::cout << std::endl;*/



			std::vector<int> krzy¿owanie1;
			std::vector<int> krzy¿owanie2;


			std::uniform_int_distribution<int> losowe_miejsce1(0, pomocniczy1.size() - 1);
			int wylosowane_miejsce1 = losowe_miejsce1(silnik);
			for (int i = 0; i < wylosowane_miejsce1; i++)
				krzy¿owanie1.push_back(pomocniczy1[i]);

			std::uniform_int_distribution<int> losowe_miejsce2(0, pomocniczy2.size() - 1);
			int wylosowane_miejsce2 = losowe_miejsce2(silnik);
			for (int i = wylosowane_miejsce2; i < pomocniczy2.size(); i++)
				krzy¿owanie1.push_back(pomocniczy2[i]);

			for (int i = 0; i < wylosowane_miejsce2; i++)
				krzy¿owanie2.push_back(pomocniczy2[i]);

			for (int i = wylosowane_miejsce1; i < pomocniczy1.size(); i++)
				krzy¿owanie2.push_back(pomocniczy1[i]);

			/*for (int i = 0; i < krzy¿owanie1.size(); i++)
				std::cout << krzy¿owanie1[i] << " ";
			std::cout << std::endl;

			for (int i = 0; i < krzy¿owanie2.size(); i++)
				std::cout << krzy¿owanie2[i] << " ";
			std::cout << std::endl;*/

			odczytany_plik.push_back(krzy¿owanie1);
			odczytany_plik.push_back(krzy¿owanie2);

		}

		/*std::cout << "Populacja po krzyzownaniu" << std::endl;
		for (const auto& osobnikint : odczytany_plik)
		{
			for (const int skladnik_chromosomu : osobnikint)
				std::cout << skladnik_chromosomu << " ";
			std::cout << std::endl;
		}
		std::cout << "Rozmiar populacji po krzyzowaniu: " << odczytany_plik.size() << std::endl;*/

		std::vector<std::vector<int>> odczytany_plik_po_dopasowaniu;
		for (int i = 0; i < odczytany_plik.size(); i++)
		{
			double wynik = funkcja_dopasowania(odczytany_plik[i]);
			if (wynik > r)
			{
				odczytany_plik_po_dopasowaniu.push_back(odczytany_plik[i]);
				odczytany_plik_po_dopasowaniu.push_back(odczytany_plik[i]);
			}
			else if (wynik > w)
				odczytany_plik_po_dopasowaniu.push_back(odczytany_plik[i]);
		}

		odczytany_plik = odczytany_plik_po_dopasowaniu;

		/*std::cout << "Populacja po funkcji dopasowania" << std::endl;
		for (const auto& osobnikint : odczytany_plik)
		{
			for (const int skladnik_chromosomu : osobnikint)
				std::cout << skladnik_chromosomu << " ";
			std::cout << std::endl;
		}
		std::cout << "Rozmiar populacji po funkcji dopasowania: " << odczytany_plik.size() << std::endl;*/

	}

	return odczytany_plik;
}