#include <iostream>
#include <string>
#include <random>
#include <chrono>

using namespace std;

int main() {
    // High-precision seeding for modern C++
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    
    int n = 100000;
    cout << n << "\n";

    // Generate String S
    for(int i = 0; i < n; i++) {
        cout << (rng() % 2);
    }
    cout << "\n";

    // Generate String T
    for(int i = 0; i < n; i++) {
        cout << (rng() % 2);
    }
    cout << "\n";

    return 0;
}