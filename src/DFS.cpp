#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <algorithm>

int opcja = 99;
int N = 0;
int M;
int liczba;
int koszt;
int opt_koszt;
int lowerbound;
int procent;
int time_limit_MS = 300000; // Limit czasu wykonywania sie algorytmu w MS 
int przerwane;
double blad;
double suma_bledow = 0;
double sredni_blad = 0;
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
std::vector<int> sciezka;
std::vector<int> opt_sciezka;
std::vector<bool> odwiedzone;

std::chrono::time_point<std::chrono::high_resolution_clock> timer_start;
std::chrono::nanoseconds dfs_time;
std::chrono::nanoseconds dfs_average_time;

void DFS(int M, int count)
{
    // M = 0 (zaczynamy od pierwszego miasta)
    // Count = liczba odwiedzonych miast, jezeli odwiedzimy N miast, konczymy petle

    auto now = std::chrono::high_resolution_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - timer_start).count();

    if (elapsed > time_limit_MS)
    {
        btimeout = true;
    }

    if (btimeout) return;

    if (!bfirst)
    {
        if (lowerbound >= opt_koszt)
        {
            /*
            std::cout << "Biezacy koszt: " << koszt << "\n";
            std::cout << "Lowerbound: " << lowerbound << "\n";
            std::cout << "Uciecie! \n";
            */
            return;
        }
    }

    if (count == N)
    {
        sciezka.push_back(0);
        koszt += macierz[M][0];

        if (opt_koszt > koszt || bfirst)
        {
            opt_koszt = koszt;
            bfirst = false;

            for (int j = 0; j <= N; j++)
            {
                opt_sciezka[j] = sciezka[j];
            }
        }

        //std::cout << "Koniec trasy \n";

        sciezka.pop_back();
        koszt -= macierz[M][0];

        return;
    }

    for (int i = 0; i < N; i++)
    {
        if (M == i || macierz[M][i] == -1 || odwiedzone[i]) continue;

        // wypisanie krokow z ktorego miasta do ktorego
         //std::cout << "Z " << M << " do " << i << "\n";

        sciezka.push_back(i);
        koszt += macierz[M][i];
        odwiedzone[i] = true;

        // Liczenie lowerbound - branie dotychczasowego kosztu i dodawanie do niego minimalnej wartosci w nieodwiedzonym rzedzie
        lowerbound = koszt;
        for (int j = 0; j < N; j++)
        {
            if (!odwiedzone[j])
            {
                min_row = 99999999;

                for (int i = 0; i < N; i++)
                {
                    if (j != i) min_row = std::min(min_row, macierz[j][i]);
                }

                lowerbound += min_row;
            }
        }

        DFS(i, count + 1);

        // backtracking - po zakonczeniu rekurencji sciezka i koszt sa cofane do poprzedniego stanu (noda)
        sciezka.pop_back();
        koszt -= macierz[M][i];
        odwiedzone[i] = false;
    }
}

void DFSPomocnicza(int N)
{
    koszt = 0;
    opt_koszt = INT_MAX;
    lowerbound = 0;
    przerwane = 0;
    sciezka.clear();
    sciezka.push_back(0);
    opt_sciezka.clear();
    opt_sciezka.assign(N + 1, 0);
    odwiedzone.assign(N, false);
    odwiedzone[0] = true; // Pierwsze miasto jest ustawione manualnie jako odwiedzone, bo w petli jest nieoznaczane przez warunek M == i
    bfirst = true;
    btimeout = false;
    dfs_time = std::chrono::nanoseconds(0);

    auto start_time = std::chrono::high_resolution_clock::now();
    timer_start = start_time;
    DFS(0, 1);
    auto end_time = std::chrono::high_resolution_clock::now();
    dfs_time = end_time - start_time;

    std::cout << "Optymalna sciezka: ";
    for (int j = 0; j <= N; j++) std::cout << opt_sciezka[j] << " ";
    std::cout << "Optymalny koszt: " << opt_koszt << "\n";
    std::cout << "Czas dzialania algorytmu: " << dfs_time / std::chrono::milliseconds(1) << " ms \n";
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

void TestDFS(int N)
{
    przerwane = 0;
    dfs_average_time = std::chrono::nanoseconds(0);

    for (int i = 0; i < 100; i++)
    {
        //Skopiowane resetowanie wartosci przed startem algorytmu z funkcji DFSPomocnicza
        koszt = 0;
        opt_koszt = INT_MAX;
        lowerbound = 0;
        sciezka.clear();
        sciezka.push_back(0);
        opt_sciezka.clear();
        opt_sciezka.assign(N + 1, 0);
        odwiedzone.assign(N, false);
        odwiedzone[0] = true;
        bfirst = true;
        btimeout = false;

        GenerujMacierz(N);

        auto start_time = std::chrono::high_resolution_clock::now();
        timer_start = start_time;
        DFS(0, 1);
        auto end_time = std::chrono::high_resolution_clock::now();

        // Jezeli algorytm zostal przerwany to nie liczymy czasu do sredniej wykonywania
        if (btimeout)
        {
            przerwane++;
        }
        else
        {
            dfs_time = end_time - start_time;
            dfs_average_time += dfs_time;
        }
    }

    // Od 100 odejmujemy przerwane przypadki, zeby miec liczbe wykonan alogrytmu, z tego liczymy srednia czasu

    int wykonane = 100 - przerwane;
    if (wykonane > 0)
    {
        dfs_average_time /= wykonane;
    }
    else dfs_average_time = std::chrono::nanoseconds(0);

    std::cout << "Sredni DFS dla N: " << N << " to: " << std::chrono::duration_cast<std::chrono::milliseconds>(dfs_average_time).count() << " ms \n";
    std::cout << "Przerwania algorytmu ze wgledu na limit: " << przerwane << "\n";
}

void WczytajDane()
{
    silnia = 1;

    std::ifstream ReadFile(FileName);

    getline(ReadFile, Text);
    N = std::stoi(Text);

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

int main()
{
    srand(time(NULL));

    while (opcja != 0)
    {
        std::cout << "===========================================" << std::endl;
        std::cout << "0 - Wyjscie\n";
        std::cout << "1 - Wczytaj dane\n";
        std::cout << "2 - Wypisz dane\n";
        std::cout << "3 - Depth First Search\n";
        std::cout << "4 - Generuj macierz o wymiarze N\n";
        std::cout << "5 - Przeprowadz test DFS - 100 razy dla N\n";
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
            DFSPomocnicza(N);
            break;
        case 4:
            std::cout << "Podaj N: ";
            std::cin >> N;
            GenerujMacierz(N);
            std::cout << "Wygenerowano." << "\n";
            break;
        case 5:
            std::cout << "Podaj N: ";
            std::cin >> N;
            TestDFS(N);
            break;
        }
    }
}
