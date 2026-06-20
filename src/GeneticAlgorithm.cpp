#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <algorithm>
#include <random>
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
int rozmiarPopulacji = 100;
double wspMutacji = 0.01;
double wspKrzyzowania = 0.8;
double limitCzasu = 300;
double blad;
double suma_bledow = 0;
double sredni_blad = 0;
double czasNajlepszego = 0;
long min_row;
long long silnia = 1;
long long dzielnik;
bool bfirst = true;
bool btimeout = false;
std::string progress;
std::string Text;
std::string FileName;

std::vector<std::vector<long>> macierz;
std::vector<std::vector<long>> generowanamacierz;
std::vector<std::vector<int>> populacja;
std::vector<int> koszty;
std::vector<int> sciezka;
std::vector<int> opt_sciezka;
std::vector<bool> odwiedzone;

std::chrono::time_point<std::chrono::high_resolution_clock> timer_start;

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

void GenerujPopulacje()
{
    populacja.clear();
    koszty.clear();

    for (int i = 0; i < rozmiarPopulacji; i++)
    {
        // Tworzenie tablicy osobnik i wypelnienie go od 1 do N

        std::vector<int> osobnik;

        for (int j = 0; j < N; j++)
        {
            osobnik.push_back(j);
        }

        std::random_device rd;
        std::mt19937 g(rd());

        // Generowanie losowej permutacji miast
        std::shuffle(osobnik.begin(), osobnik.end(), g);

        // Dodanie osobnika i jego kosztu do tablic populacja i koszty (indexy: osobnik 1 w populacja[] odpwiada kosztowi 1 w koszty[])
        populacja.push_back(osobnik);
        koszty.push_back(PoliczKoszt(osobnik));
    }
}

int SelekcjaTurniejowa()
{
    int najlepszy = rand() % rozmiarPopulacji;

    // Losuje 3 indexy z popoulacji i zwraca najlepszy
    for (int i = 0; i < 3; i++)
    {
        int los = rand() % rozmiarPopulacji;

        if (koszty[los] < koszty[najlepszy])
        {
            najlepszy = los;
        }
    }

    return najlepszy;
}

std::vector<int> KrzyzowanieOX(std::vector<int> rodzic1, std::vector<int> rodzic2)
{
    double los = (double)rand() / RAND_MAX;

    if (los > wspKrzyzowania)
    {
        return rodzic1;
    }

    std::vector<int> dziecko(N, -1);
    // Losujemy dwa punkty w permutacji 
    int start = rand() % N;
    int koniec = rand() % N;

    if (start > koniec)
    {
        std::swap(start, koniec);
    }
    // Uzupleniamy dziecko wylosowanym fragmentem z rodzica1
    for (int i = start; i <= koniec; i++)
    {
        dziecko[i] = rodzic1[i];
    }
    // Pozycja gdzie wstawić liczbe w dziekcu
    int pozycja = (koniec + 1) % N;

    for (int i = 0; i < N; i++)
    {
        // Pozycja skąd czytać miasta z rodzica2
        int miasto = rodzic2[(koniec + 1 + i) % N];

        if (std::find(dziecko.begin(), dziecko.end(), miasto) == dziecko.end())
        {
            dziecko[pozycja] = miasto;
            pozycja++;

            if (pozycja == N) pozycja = 0;
        }
    }

    return dziecko;
}

void MutacjaInversion(std::vector<int>& osobnik)
{
    double los = (double)rand() / RAND_MAX;

    if (los > wspMutacji)
    {
        return;
    }
    // Z prezentacji inversion mutation
    // Losuje dwie liczby a jako początek i b jako koniec fragmentu osobnika ktory odwracamy
    int a = rand() % N;
    int b = rand() % N;

    if (a > b)
    {
        std::swap(a, b);
    }
    std::reverse(osobnik.begin() + a, osobnik.begin() + b + 1);
}

void AlgorytmGenetyczny()
{
    GenerujPopulacje();

    opt_koszt = INT_MAX;
    czasNajlepszego = 0;

    auto start = std::chrono::high_resolution_clock::now();

    while (true)
    {
        // Czas dzialania petli
        auto teraz = std::chrono::high_resolution_clock::now();
        double czas = std::chrono::duration<double>(teraz - start).count();

        if (czas >= limitCzasu) break;

        std::vector<std::vector<int>> nowaPopulacja;

        int najlepszy = 0;

        for (int i = 1; i < rozmiarPopulacji; i++)
        {
            if (koszty[i] < koszty[najlepszy])
            {
                najlepszy = i;
            }
        }

        nowaPopulacja.push_back(populacja[najlepszy]);

        // Tworzenie dzieci
        while (nowaPopulacja.size() < rozmiarPopulacji)
        {
            int r1 = SelekcjaTurniejowa();
            int r2 = SelekcjaTurniejowa();

            std::vector<int> dziecko = KrzyzowanieOX(populacja[r1], populacja[r2]);

            MutacjaInversion(dziecko);

            nowaPopulacja.push_back(dziecko);
        }

        populacja = nowaPopulacja;
        koszty.clear();

        for (auto x : populacja)
        {
            int k = PoliczKoszt(x);

            koszty.push_back(k);

            if (k < opt_koszt)
            {
                opt_koszt = k;
                opt_sciezka = x;

                auto teraz = std::chrono::high_resolution_clock::now();

                czasNajlepszego = std::chrono::duration<double>(teraz - start).count();
            }
        }
    }

    blad = ((double)(opt_koszt - opt) / opt) * 100;
    std::cout << "Najlepszy koszt: " << opt_koszt << "\n";
    std::cout << "Blad: " << blad << "%\n";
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
        std::cout << "Blad otwarcia pliku \n" << FileName << "\n";
        exit(0);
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
    int populacja,
    double mutacja,
    double krzyzowanie,
    double czas
)
{
    FileName = nazwaPliku;

    WczytajDane();

    rozmiarPopulacji = populacja;
    wspMutacji = mutacja;
    wspKrzyzowania = krzyzowanie;
    limitCzasu = czas;

    std::cout << "WCZYTANO: " << FileName << "\n";
    auto start = std::chrono::high_resolution_clock::now();

    AlgorytmGenetyczny();

    auto stop = std::chrono::high_resolution_clock::now();
    double wykonanie = std::chrono::duration<double>(stop - start).count();

    std::ofstream zapis("wynikiGA.csv", std::ios::app);

    zapis
        << nazwaPliku << ";"
        << N << ";"
        << rozmiarPopulacji << ";"
        << wspMutacji << ";"
        << wspKrzyzowania << ";"
        << limitCzasu << ";"
        << opt_koszt << ";"
        << opt << ";"
        << blad << ";"
        << wykonanie << ";"
        << czasNajlepszego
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
        std::cout << "3 - Algorytm Genetyczny\n";
        std::cout << "4 - Generuj macierz o wymiarze N\n";
        std::cout << "5 - Testy GA\n";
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
            std::cout << "Populacja: ";
            std::cin >> rozmiarPopulacji;
            std::cout << "Mutacja: ";
            std::cin >> wspMutacji;
            std::cout << "Krzyzowanie: ";
            std::cin >> wspKrzyzowania;
            std::cout << "Czas: ";
            std::cin >> limitCzasu;
            AlgorytmGenetyczny();
            break;
        case 4:
            std::cout << "Podaj N: ";
            std::cin >> N;
            GenerujMacierz(N);
            std::cout << "Wygenerowano." << "\n";
            break;
        case 5:
        {
            std::ofstream zapis("wynikiGA.csv");

            zapis
                << "Plik;"
                << "Miasta;"
                << "Populacja;"
                << "Mutacja;"
                << "Krzyzowanie;"
                << "Limit;"
                << "Wynik;"
                << "Optimum;"
                << "Blad;"
                << "CzasWykonania;"
                << "CzasNajlepszego\n";

            zapis.close();
            // Badanie rozmiaru problemu
            std::vector<std::string> pliki =
            {
                "ftv44.atsp",
                "ftv70.atsp",
                "ftv170.atsp"
            };

            for (std::string plik : pliki)
            {
                for (int i = 0; i < 5; i++)
                {
                    Test(
                        plik,
                        100,    // populacja
                        0.05,   // mutacja
                        0.8,    // krzyzowanie
                        300     // czas
                    );
                }
            }
            // Badanie wielkosci populacji
            std::vector<int> populacje =
            {
                50,
                100,
                200,
                300
            };

            for (int pop : populacje)
            {
                for (int i = 0; i < 5; i++)
                {
                    Test(
                        "ftv170.atsp",
                        pop, 
                        0.05,
                        0.8, 
                        300
                    );
                }
            }
            std::cout << "Eksperyment zakonczony\n"
            break
        }
        }
    }
}
