#include <iostream>
#include <string>
#include <bitset>
#include <algorithm>
#include<vector>
using namespace std;

const int MOD = 998244353;
const int N = 100000;

int main() {
    string S, T_str;
    cin >> S >> T_str;

    bitset<N> T;
    for (int i = 0; i < N; i++) {
        if (T_str[i] == '1') T.set(i);
    }

    bitset<N> current;
    for (int i = 0; i < N; i++) {
        if (S[i] == '1') current.set(i);
    }

    // basis[i] = vector in basis with pivot at i, or empty if none
    vector<bitset<N>> basis(N); // only one vector per pivot
    vector<int> pivots; // list of pivots for iteration

    for (int shift = 0; shift < N; shift++) {
        bitset<N> vec = current;

        // Reduce using basis
        for (int i = 0; i < N; i++) {
            if (basis[i].count() == 0) continue;
            if (vec[i]) {
                vec ^= basis[i];
            }
        }

        // Find pivot of vec
        int pivot = -1;
        for (int i = N-1; i >= 0; i--) {
            if (vec[i]) {
                pivot = i;
                break;
            }
        }

        if (pivot != -1) {
            // Add to basis
            basis[pivot] = vec;
            pivots.push_back(pivot);
        }

        // Next shift: rotate left
        bool first = current[0];
        current <<= 1;
        if (first) current.set(N-1);
    }

    // Check if T is in span
    bitset<N> t_vec = T;
    for (int i = 0; i < N; i++) {
        if (basis[i].count() == 0) continue;
        if (t_vec[i]) {
            t_vec ^= basis[i];
        }
    }

    if (t_vec.count() != 0) {
        cout << 0 << endl;
    } else {
        int d = pivots.size();
        long long ans = 1;
        long long base = 2;
        int exp = N - d;
        while (exp) {
            if (exp & 1) ans = ans * base % MOD;
            base = base * base % MOD;
            exp >>= 1;
        }
        cout << ans << endl;
    }

    return 0;
}