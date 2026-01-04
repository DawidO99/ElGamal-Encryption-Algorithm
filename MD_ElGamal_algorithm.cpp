#include <iostream>
#include <cmath>
#include <vector>
#include <unordered_set>
#include <string>
#include <fstream>

void print_menu();     // drukowanie opcji
void menu(int choice); // wybor

bool is_prime(long long n);                                          // sprawdzanie pierwszosci wygenerowanej losowo liczby prime
long long exp(long long base, long long exponent, long long modulo); // algorytm szybkiego potegowania do policzenia (a^b)%p
std::unordered_set<long long> prime_factors(long long n); // szukamy wszystkich czynnikow pierwszych liczby prime-1
std::vector<long long> primitive_roots(long long p);      // szukamy pierwiastkow pierwotnych modulo prime
void str_to_int(std::string& m, std::vector<int>& w); //zamiana tekstu na liczby, aby umozliwic szyfrowanie algorytmem ElGamala
void int_to_str(std::vector<int>& w); //operacja odwrotna, aby uzyskac odszyfrowany tekst

std::pair<std::tuple<long long, long long, long long>, long long> key_generation(); // funkcja generujaca klucz
std::pair<long long, long long> encryption(long long message, std::tuple<long long, long long, long long> public_key); // szyfrowanie
long long decryption(std::tuple<long long, long long, long long> public_key, long long private_key, std::pair<long long, long long> encrypted); // deszyfrowanie

int main()
{
    srand(time(NULL));
    std::ios::sync_with_stdio(false);
    std::cout.tie(NULL);
    std::cin.tie(NULL);
    std::cout << "Algorytm Kryptograficzny ElGamala" << std::endl;
    while (true)
    {
        print_menu();
        int choose;
        std::cin >> choose;
        menu(choose);
    }
}

void print_menu()
{
    std::cout << "Wybierz opcje : " << std::endl;
    std::cout << "1. Szyfrowanie" << std::endl;
    std::cout << "2. Deszyfrowanie" << std::endl;
    std::cout << "0. Zakonczenie Pracy Programu" << std::endl;
}
void menu(int choice)
{
    switch (choice)
    {
    case 1:
    {
        std::string message;
        std::vector<int> message_int;

        std::cout << "Podaj wiadomosc do zaszyfrowania : " << std::endl;
        std::cin.ignore();
        std::getline(std::cin, message);

        str_to_int(message, message_int);

        std::pair<std::tuple<long long, long long, long long>, long long> key = key_generation();
        std::cout << "Zaszyfrowana wiadomosc : " << std::endl;
        std::fstream plik("plik.txt", std::ios::app);
        for (auto el : message_int)
        {
            std::cout << "(";
            std::pair<long long, long long> ans = encryption(el, key.first);
            std::cout << ans.first << ", " << ans.second;
            std::cout << "), ";
            std::cout << std::endl;
            if (plik.good())
                plik << ans.first << " " << ans.second << " ";
            else
                std::cout << "Blad otwarcia pliku." << std::endl;
        }
        plik << std::endl;
        plik.close();
        break;
    }
    case 2:
    {
        long long prime, primitive_root, beta, private_key;
        long long c1, c2;
        std::vector<int> message_int;
        std::cout << "Podaj klucz publiczny (prime, primitive_root, beta) : " << std::endl;
        std::cin >> prime >> primitive_root >> beta;
        std::cout << "Podaj klucz prywatny : " << std::endl;
        std::cin >> private_key;
        std::cout << "Podaj zaszyfrowana wiadomosc : (c1, c2), (c3, c4), ... Zakoncz wpisywanie cyfra 0." << std::endl;
        while (true)
        {
            std::cin >> c1 >> c2;
            if (c1 == 0 && c2 == 0)
                break;
            message_int.push_back(decryption({ prime, primitive_root, beta }, private_key, { c1, c2 }));
        }
        int_to_str(message_int);
        break;
    }
    case 0:
    {
        std::cout << "Zakonczenie dzialania programu..." << std::endl;
        exit(0);
        break;
    }
    }
}

bool is_prime(long long n)
{
    if (n < 2)
        return false;
    for (int i = 2; i * i <= n; i++)
        if (n % i == 0)
            return false;
    return true;
}

std::unordered_set<long long> prime_factors(long long n)
{
    std::unordered_set<long long> s;
    while (n % 2 == 0)
    {
        s.insert(2);
        n /= 2;
    }
    for (int i = 3; i * i <= n; i += 2)
    {
        while (n % i == 0)
        {
            s.insert(i);
            n /= i;
        }
    }
    if (n > 2)
        s.insert(n);

    return s;
}

std::vector<long long> primitive_roots(long long p)
{
    std::vector<long long> roots;
    std::unordered_set<long long> s = prime_factors(p - 1);

    for (long long i = 2; i < p; i++)
    {
        bool is_primitive = true;
        for (long long div : s)
        {
            if (exp(i, (p - 1) / div, p) == 1)
            {
                is_primitive = false;
                break;
            }
        }
        if (is_primitive)
            roots.push_back(i);
    }
    return roots;
}

long long exp(long long base, long long exponent, long long modulo)
{
    if (modulo == 1)
        return 0;

    long long result = 1;
    base %= modulo;

    while (exponent > 0)
    {
        if (exponent % 2 == 1)
            result = (result * base) % modulo;
        exponent /= 2;
        base = (base * base) % modulo;
    }
    return result;
}

std::pair<std::tuple<long long, long long, long long>, long long> key_generation()
{
    long long prime, primitive_root, k;

    do
    {
        prime = rand() % 1000000 + 130;
    } while (!is_prime(prime));

    std::vector<long long> roots = primitive_roots(prime);
    primitive_root = roots[rand() % roots.size()];

    k = rand() % prime + 1;

    long long beta = exp(primitive_root, k, prime);

    std::cout << "klucz publiczny : (" << prime << ", " << primitive_root << ", " << beta << ")" << std::endl;
    std::cout << "klucz prywatny : (" << k << ")" << std::endl;

    std::fstream plik("plik.txt", std::ios::app);
    if (plik.good())
        plik << prime << " " << primitive_root << " " << beta << " " << k << " ";
    else
        std::cout << "Blad otwarcia pliku." << std::endl;
    plik.close();
    return { {prime, primitive_root, beta}, k };
}

std::pair<long long, long long> encryption(long long message, std::tuple<long long, long long, long long> public_key)
{
    long long prime = std::get<0>(public_key);
    long long primitive_root = std::get<1>(public_key);
    long long beta = std::get<2>(public_key);
    long long x = rand() % prime + 1;

    long long first = exp(primitive_root, x, prime);
    long long second = (message * exp(beta, x, prime)) % prime;

    return { first, second };
}

long long decryption(std::tuple<long long, long long, long long> public_key, long long private_key, std::pair<long long, long long> encrypted)
{
    long long prime = std::get<0>(public_key);
    long long primitive_root = std::get<1>(public_key);
    long long beta = std::get<2>(public_key);

    long long first = encrypted.first;
    long long second = encrypted.second;

    long long beta_x = exp(first, private_key, prime);
    long long beta_x_inv = exp(beta_x, prime - 2, prime);
    long long m = (second * beta_x_inv) % prime;

    return m;
}

void str_to_int(std::string& m, std::vector<int>& w)
{
    for (char c : m)
        w.push_back(static_cast<int>(c));
}

void int_to_str(std::vector<int>& w)
{
    std::string message = "";
    for (int num : w)
        message += static_cast<char>(num);
    std::cout << "Odszyfrowana wiadomosc : " << message << std::endl;
}