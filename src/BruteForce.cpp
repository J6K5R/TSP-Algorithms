#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>

int opcja = 99;
int N = 0;
int M;
int Y;
int liczba;
int koszt = 0;
int nkoszt = 0;
int opt_koszt;
double blad;
double suma_bledow = 0;
double sredni_blad = 0;
long long silnia = 1;
long long dzielnik;
int procent;
long long j;
int p1;
int p2;
bool bfirst = true;
std::string progress;
std::string Text;
std::string FileName;

std::vector<std::vector<long>> macierz;
std::vector<std::vector<long>> generowanamacierz;
std::vector<int> perm;
std::vector<int> sciezka_start;
std::vector<int> sciezka;

std::chrono::nanoseconds bf_time;

void Generuj(int k)
{
    if (k == N)
    {
        koszt = 0;

        //sprawdzanie kosztu przejscia z miasta p1 do miasta p2 (z macierzy)
        for (int i = 0; i < N; i++)
        {
            p1 = perm[i];

            if (i == N - 1)
            {
                p2 = 0;
            }
            else
            {
                p2 = perm[i + 1];
            }

            koszt = koszt + macierz[p1][p2];
        }
        //progress bar, troche spowalnia algorytm
        /*
        j++;
        if (j % dzielnik == 0)
        {
            std::cout << "-%-";
        }
        */

        //jezeli koszt jest mniejszy od nkoszt to nadpisz i zapisz permutacje (ciag liczb/sciezkie miast)
        if (koszt < nkoszt || bfirst)
        {
            bfirst = false;
            nkoszt = koszt;
            sciezka = perm;
        }
        return;
    }

    for (int i = k; i < N; i++)
    {
        std::swap(perm[k], perm[i]);

        Generuj(k + 1);
        std::swap(perm[k], perm[i]);
    }

    //wypisanie permutacji
    /*
        for (int i = 0; i < N; i++)
        {
            std::cout << perm[i] << " ";
        }
        std::cout << "\n";
    */
}

void BruteForce()
{
    //resetowanie zmiennych
    perm.clear();
    sciezka_start.clear();
    sciezka.clear();

    nkoszt = 0;
    bfirst = true;
    j = 0;

    //tworzenie uporzadkowanego zbioru pod permutacje
    for (int i = 0; i < N; i++)
    {
        sciezka_start.push_back(i);
        perm.push_back(i);
    }

    auto start_time = std::chrono::high_resolution_clock::now();
    Generuj(1);
    auto end_time = std::chrono::high_resolution_clock::now();
    bf_time = end_time - start_time;

    opt_koszt = nkoszt;

    std::cout << "\n";
    std::cout << "Optymalna sciezka: ";
    for (int i = 0; i < N; i++)
    {
        std::cout << sciezka[i] << " ";
    }
    std::cout << "0" << " ";
    std::cout << "Koszt: " << nkoszt << " ";
    std::cout << "Czas: " << bf_time / std::chrono::milliseconds(1) << " ms";
    std::cout << std::endl;

}

void AlgLosowy(int Y)
{
    //resetowanie zmiennych
    perm.clear();
    sciezka_start.clear();
    sciezka.clear();
    bfirst = true;
    j = 0;
    suma_bledow = 0;

    for (int i = 0; i < N; i++)
    {
        perm.push_back(i);
        sciezka_start.push_back(i);
    }

    for (int i = 0; i < Y; i++)
    {
        perm = sciezka_start;
        koszt = 0;

        for (int j = 1; j < N; j++)
        {
            int r = 1 + (std::rand() % (N - 1));

            std::swap(perm[j], perm[r]);
        }

        //sprawdzanie kosztu przejscia z miasta p1 do miasta p2 (z macierzy)
        for (int i = 0; i < N; i++)
        {
            p1 = perm[i];

            if (i == N - 1)
            {
                p2 = 0;
            }
            else
            {
                p2 = perm[i + 1];
            }

            koszt = koszt + macierz[p1][p2];
        }

        blad = (double)(koszt - opt_koszt) / opt_koszt;
        suma_bledow += blad;

        //progress bar, troche spowalnia algorytm
        /*
        j++;
        if (j % dzielnik == 0)
        {
            std::cout << "-%-";
        }
        */

        //jezeli koszt jest mniejszy od nkoszt to nadpisz i zapisz permutacje (ciag liczb/sciezkie miast)
        if (koszt < nkoszt || bfirst)
        {
            bfirst = false;
            nkoszt = koszt;
            sciezka = perm;
        }
    }

    sredni_blad = suma_bledow / 100;

    std::cout << "\n";
    std::cout << "Optymalna sciezka: ";
    for (int i = 0; i < N; i++)
    {
        std::cout << sciezka[i] << " ";
    }
    std::cout << "0" << " ";
    std::cout << "Koszt: " << nkoszt << " ";
    std::cout << "Sredni blad: " << sredni_blad << " ";
    std::cout << "\n";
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
            int a = std::rand() % 100 + 1;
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
    while (opcja != 0)
    {
        std::cout << "==================================" << std::endl;
        std::cout << "0 - Wyjscie\n";
        std::cout << "1 - Wczytaj dane\n";
        std::cout << "2 - Wypisz dane\n";
        std::cout << "3 - Algorytm Brute Force\n";
        std::cout << "4 - Generuj macierz o wymiarze N\n";
        std::cout << "5 - Alogrytm losowy\n";
        std::cout << "==================================" << std::endl;
        std::cout << "Wybrana opcja: ";
        std::cin >> opcja;

        switch (opcja)
        {
        case 1:
            std::cout << "Podaj nazwe pliku: ";
            std::cin >> FileName;
            WczytajDane();
            break;
        case 2:
            WypiszDane();
            break;
        case 3:
            if (N == 0)
            {
                std::cout << "Najpierw wygeneruj lub wczytaj macierz." << "\n";
                break;
            }
            BruteForce();
            break;
        case 4:
            std::cout << "Podaj N: ";
            std::cin >> N;
            GenerujMacierz(N);
            break;
        case 5:
            if (N == 0)
            {
                std::cout << "Najpierw wygeneruj lub wczytaj macierz." << "\n";
                break;
            }
            std::cout << "Podaj liczbe prob: ";
            std::cin >> Y;
            AlgLosowy(Y);
            break;
        }
    }
}
