#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <algorithm>
#include <random>
#include <cmath>
#include <map>

int opcja = 99;
int N = 0;
int M;
int liczba;
int koszt;
int opt_koszt;
int lowerbound;
int procent;
int przerwane;
int opt;
int algo = 1;
double blad;
double suma_bledow = 0;
double sredni_blad = 0;
double T = 1000;
double wspolczynnik = 0.95;
double limitCzasu = 10;
long min_row;
long long silnia = 1;
long long dzielnik;
bool bfirst = true;
bool btimeout = false;
bool brodzajwyzarzania = true;
std::string progress;
std::string Text;
std::string FileName;

std::vector<std::vector<long>> macierz;
std::vector<std::vector<long>> generowanamacierz;
std::vector<int> sciezka;
std::vector<int> opt_sciezka;
std::vector<bool> odwiedzone;

std::chrono::time_point<std::chrono::high_resolution_clock> timer_start;
std::chrono::nanoseconds dfs_time;
std::chrono::nanoseconds dfs_average_time;

std::map<std::string, int> optimum =
{
    {"br17.atsp",39},
    {"ft53.atsp",6905},
    {"ft70.atsp",38673},
    {"ftv33.atsp",1286},
    {"ftv35.atsp",1473},
    {"ftv38.atsp",1530},
    {"ftv44.atsp",1613},
    {"ftv47.atsp",1776},
    {"ftv55.atsp",1608},
    {"ftv64.atsp",1839},
    {"ftv70.atsp",1950},
    {"ftv90.atsp",1579},
    {"ftv100.atsp",1788},
    {"ftv110.atsp",1958},
    {"ftv120.atsp",2166},
    {"ftv130.atsp",2307},
    {"ftv140.atsp",2420},
    {"ftv150.atsp",2611},
    {"ftv160.atsp",2683},
    {"ftv170.atsp",2755},
    {"kro124p.atsp",36230},
    {"p43.atsp",5620},
    {"rbg323.atsp",1326},
    {"rbg358.atsp",1163},
    {"rbg403.atsp",2465},
    {"rbg443.atsp",2720},
    {"ry48p.atsp",14422}
};

void Losowy()
{
    sciezka.clear();

    for (int i = 0; i < N; i++)
    {
        sciezka.push_back(i);
    }

    std::random_device rd;
    std::mt19937 g(rd());

    std::shuffle(sciezka.begin(), sciezka.end(), g);
}

void NN()
{
    sciezka.clear();
    odwiedzone.assign(N, false);

    // losowy start, mozna zmienic na 0
    int aktualny = rand() % N;

    sciezka.push_back(aktualny);

    odwiedzone[aktualny] = true;

    for (int k = 1; k < N; k++)
    {
        int nastepny = -1;
        int najlepszy = INT_MAX;

        for (int i = 0; i < N; i++)
        {
            if (!odwiedzone[i] && macierz[aktualny][i] < najlepszy)
            {
                najlepszy = macierz[aktualny][i];
                nastepny = i;
            }
        }

        sciezka.push_back(nastepny);
        odwiedzone[nastepny] = true;
        aktualny = nastepny;
    }
}

int PoliczKoszt(std::vector<int> sciezka)
{
    int koszt = 0;

    for (int i = 0; i < N - 1; i++)
    {
        koszt += macierz[sciezka[i]][sciezka[i + 1]];
    }

    koszt += macierz[sciezka[N - 1]][sciezka[0]];

    return koszt;
}
std::vector<int> GenerujSasiada(std::vector<int> sciezka)
{
    int ile = rand() % 3 + 1;

    for (int i = 0; i < ile; i++)
    {
        int a = rand() % N;
        int b = rand() % N;

        while (a == b)
        {
            b = rand() % N;
        }

        std::swap(sciezka[a], sciezka[b]);
    }

    return sciezka;
}

void SymulowaneWyzarzanie(double temperaturaStart, double wspolczynnik, double limitCzasu, bool geometryczne)
{
    auto start = std::chrono::high_resolution_clock::now();

    std::vector<int> aktualna = sciezka;
    int aktualnyKoszt = PoliczKoszt(aktualna);
    opt_sciezka = aktualna;
    opt_koszt = aktualnyKoszt;

    double temperatura = temperaturaStart;

    long long iteracje = 0;

    while (true)
    {
        auto teraz = std::chrono::high_resolution_clock::now();
        double czas = std::chrono::duration<double>(teraz - start).count();

        if (czas >= limitCzasu) break;
        iteracje++;

        std::vector<int> nowa_sciezka = GenerujSasiada(aktualna);
        int nowyKoszt = PoliczKoszt(nowa_sciezka);
        int delta = nowyKoszt - aktualnyKoszt;

        if (delta < 0)
        {
            aktualna = nowa_sciezka;
            aktualnyKoszt = nowyKoszt;
        }
        else
        {
            double p = exp(-(double)delta / temperatura); //wzor na prawdopodobienstwo akcpetacji gorszego rozwiazania
            double los = (double)rand() / RAND_MAX; // losowanie liczby od 0 do 1

            if (los < p)
            {
                aktualna = nowa_sciezka;
                aktualnyKoszt = nowyKoszt;
            }
        }

        if (aktualnyKoszt < opt_koszt)
        {
            opt_sciezka = aktualna;
            opt_koszt = aktualnyKoszt;
        }

        if (iteracje % 5000 == 0)
        {
            if (geometryczne)
            {
                temperatura *= wspolczynnik;
            }
            else
            {
                temperatura -= wspolczynnik;
            }

            if (temperatura < 0.001)
            {
                temperatura = 0.001;
            }
        }
    }

    blad = ((double)(opt_koszt - opt) / opt) * 100; //liczenie bledu wzglednego
    std::cout << "Najlepszy koszt: " << opt_koszt << "\n";
    std::cout << "Sciezka: ";
    for (int x : opt_sciezka)
    {
        std::cout << x << " ";
    }
    std::cout << "\n" << "Iteracje: " << iteracje << "\n";
    std::cout << "Blad wzgledny: " << blad << "\n";
}

void GenerujMacierz(int M)
{
    silnia = 1;

    for (int i = 1; i < N; i++) silnia = silnia * i;

    dzielnik = silnia / 10;

    macierz.assign(N, std::vector<long>(N, 0));

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            int a = std::rand() % 90 + 10;
            macierz[i][j] = a;

            if (i == j)
            {
                macierz[i][j] = -1;
            }
        }
    }
}

void WczytajDane()
{
    silnia = 1;

    std::ifstream ReadFile(FileName);
    std::string word;

    if (!ReadFile.is_open())
    {
        std::cout << "Blad otwarcia pliku \n";
        return;
    }

    opt = optimum[FileName]; // wczytanie nazwy pliku i przypisanie optimum rozwiazania

    while (ReadFile >> word)
    {
        if (word == "DIMENSION:")
        {
            ReadFile >> N; // odczytanie rozmiaru
        }

        if (word == "EDGE_WEIGHT_SECTION")
        {
            break;
        }
    }

    macierz.assign(N, std::vector<long>(N, 0));

    for (int i = 1; i < N; i++) silnia = silnia * i;

    dzielnik = silnia / 10;

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            ReadFile >> liczba;
            macierz[i][j] = liczba;
        }
    }
    ReadFile.close();
}

void WypiszDane()
{
    for (int i = 0; i < N; i++)
    {
        std::cout << std::endl;

        for (int j = 0; j < N; j++)
        {
            std::cout << macierz[i][j] << " ";
        }
    }

    std::cout << std::endl;
}

void Test(
    std::string nazwaPliku,
    bool czyNN,
    bool geometryczne,
    double temperatura,
    double wspolczynnik,
    double czas
)
{
    FileName = nazwaPliku;
    WczytajDane();
    sciezka.clear();

    std::cout << "WCZYTANO: " << FileName << "\n";

    if (czyNN)
    {
        NN();
    }
    else
    {
        Losowy();
    }

    auto start = std::chrono::high_resolution_clock::now();

    SymulowaneWyzarzanie(temperatura, wspolczynnik, czas, geometryczne);

    auto stop = std::chrono::high_resolution_clock::now();

    double wykonanie = std::chrono::duration<double>(stop - start).count();

    std::ofstream zapis("wyniki.csv", std::ios::app);

    zapis
        << nazwaPliku << ";"
        << N << ";"
        << (czyNN ? "NN" : "LOSOWY") << ";"
        << (geometryczne ? "GEO" : "LIN") << ";"
        << temperatura << ";"
        << wspolczynnik << ";"
        << limitCzasu << ";"
        << opt_koszt << ";"
        << opt << ";"
        << blad << ";"
        << wykonanie
        << "\n";

    zapis.close();
}

int main()
{
    srand(time(NULL));

    while (opcja != 0)
    {
        std::cout << "===========================================" << std::endl;
        std::cout << "0 - Wyjscie\n";
        std::cout << "1 - Wczytaj dane\n";
        std::cout << "2 - Wypisz dane\n";
        std::cout << "3 - Algorytm symulowanego Wyzarzania\n";
        std::cout << "4 - Generuj macierz o wymiarze N\n";
        std::cout << "===========================================" << std::endl;
        std::cout << "Wybrana opcja: ";
        std::cin >> opcja;

        switch (opcja)
        {
        case 0:
            std::exit;
            break;
        case 1:
            std::cout << "Podaj nazwe pliku: ";
            std::cin >> FileName;
            WczytajDane();
            break;
        case 2:
            if (N == 0)
            {
                std::cout << "Najpierw wygeneruj lub wczytaj macierz." << "\n";
                break;
            }
            WypiszDane();
            break;
        case 3:
            if (N == 0)
            {
                std::cout << "Najpierw wygeneruj lub wczytaj macierz." << "\n";
                break;
            }
            std::cout << "Ktory algorytm wlaczyc na start: 1 - NN, 2 - Losowy ";
            std::cin >> algo;
            if (algo == 1) NN();
            else Losowy();
            std::cout << "Koszt startowy: " << PoliczKoszt(sciezka) << "\n";
            std::cout << "Podaj temperature T: ";
            std::cin >> T;
            std::cout << "Podaj wspolczynnik wyzarzania: ";
            std::cin >> wspolczynnik;
            std::cout << "Podaj limit czasu dzialania w sekundach: ";
            std::cin >> limitCzasu;
            std::cout << "Podaj rodzaj wyrzazania: 0 - liniowe, 1 - geometryczne ";
            std::cin >> brodzajwyzarzania;
            SymulowaneWyzarzanie(T, wspolczynnik, limitCzasu, brodzajwyzarzania);
            break;
        case 4:
            std::cout << "Podaj N: ";
            std::cin >> N;
            GenerujMacierz(N);
            std::cout << "Wygenerowano." << "\n";
            break;
        case 5:
        {
            std::ofstream zapis("wyniki40.csv");

            zapis
                << "Plik;"
                << "Miasta;"
                << "Start;"
                << "Chlodzenie;"
                << "T;"
                << "Wsp;"
                << "Limit;"
                << "Wynik;"
                << "Optimum;"
                << "Blad;"
                << "Czas\n";

            zapis.close();

            std::vector<std::string> pliki =
            {
                "ftv44.atsp",
                "ftv70.atsp",
                "kro124p.atsp",
                "ftv170.atsp"
            };

            for (std::string plik : pliki)
            {
                // Testy dla wyzarzania geometrycznego
                for (int i = 0; i < 3; i++)
                {
                    Test(
                        plik,
                        true,   // NN
                        true,   // geometryczne
                        5000,
                        0.98,
                        10
                    );
                }
                // Testy dla wyzarzania liniowego
                for (int i = 0; i < 3; i++)
                {
                    Test(
                        plik,
                        true,   // NN
                        false,  // liniowe
                        5000,
                        5.0,
                        10
                    );
                }
                std::cout << "Zakonczono: " << plik << "\n";
            }
            std::cout << "Eksperyment zakonczony.\n";
            break;
        }
        }
    }
}
