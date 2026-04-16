#include <iostream>
#include <string>
#include <bitset>
#include <algorithm>
#include<vector>
using namespace std;

const int N = 100000;
const long long MOD = 998244353;

long long mod_pow(long long base, long long exp, long long mod) {
    long long result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) result = (result * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string S_str, T_str;
    cin >> S_str >> T_str;

    bitset<N> S, T_bit;
    for (int i = 0; i < N; i++) {
        if (S_str[i] == '1') S.set(i);
        if (T_str[i] == '1') T_bit.set(i);
    }

    vector<bitset<N>> basis(N);
    int rank = 0;

    bitset<N> current = S;

    for (int shift = 0; shift < N; shift++) {
        bitset<N> vec = current;

        // Reduce with existing basis
        for (int i = N-1; i >= 0; i--) {
            if (vec[i] && basis[i].any()) {
                vec ^= basis[i];
            }
        }

        if (vec.any()) {
            // Find the highest set bit
            int pivot = N-1;
            while (pivot >= 0 && !vec[pivot]) pivot--;
            if (pivot >= 0) {
                basis[pivot] = vec;
                rank++;
            }
        }

        // Left rotate: t[i] = current[(i+1)%n]
        if (shift < N-1) {
            bitset<N> next = (current >> 1);
            next[N-1] = current[0];
            current = next;
        }
    }

    // Check if T_bit is in span
    bitset<N> temp = T_bit;
    for (int i = N-1; i >= 0; i--) {
        if (temp[i] && basis[i].any()) {
            temp ^= basis[i];
        }
    }

    long long ans = temp.none() ? mod_pow(2, N - rank, MOD) : 0;
    cout << ans << endl;

    return 0;
}