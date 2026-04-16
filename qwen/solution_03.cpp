#include <iostream>
#include <string>
#include <bitset>
#include <algorithm>
using namespace std;

const int MAXN = 100000;
using Poly = bitset<MAXN + 1>; // Represents coefficients from x^0 to x^n

// Returns degree of polynomial (highest set bit), -1 if zero
int degree(const Poly& p, int n) {
    for (int i = n; i >= 0; --i) {
        if (p[i]) return i;
    }
    return -1;
}

// Returns p mod q (polynomial modulo over F2)
// Improved poly_mod using high-bit reduction
Poly poly_mod_fast(Poly dividend, Poly divisor, int max_deg) {
    int deg_divisor = degree(divisor, max_deg);
    if (deg_divisor < 0) return dividend;
    int deg = degree(dividend, max_deg);
    while (deg >= deg_divisor) {
        if (dividend[deg]) {
            int shift = deg - deg_divisor;
            for (int i = 0; i <= deg_divisor; ++i) {
                if (divisor[i]) {
                    dividend[i + shift].flip();
                }
            }
        }
        deg = degree(dividend, max_deg);
    }
    return dividend;
}

// Polynomial GCD over F2
Poly poly_gcd(Poly a, Poly b, int max_deg) {
    while (degree(b, max_deg) >= 0) {
        a = poly_mod_fast(a, b, max_deg);
        swap(a, b);
    }
    // Make monic? In F2, leading coefficient is 1 anyway
    return a;
}

// Create polynomial from string
Poly string_to_poly(const string& s) {
    Poly p;
    for (int i = 0; i < s.size(); ++i) {
        if (s[i] == '1') {
            p[i] = 1;
        }
    }
    return p;
}

// Check if divisor divides dividend: dividend % divisor == 0
bool divides(const Poly& divisor, const Poly& dividend, int max_deg) {
    Poly rem = poly_mod_fast(dividend, divisor, max_deg);
    return degree(rem, max_deg) < 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string S, T;
    cin >> n >> S >> T;

    // Reverse S and T if necessary? No — index i corresponds to x^i
    // S[0] is coefficient of x^0, S[1] is x^1, etc.
    Poly P_S = string_to_poly(S);
    Poly P_T = string_to_poly(T);

    // Build x^n + 1 (since in F2, x^n - 1 = x^n + 1)
    Poly xn_minus_1;
    xn_minus_1[n] = 1;
    xn_minus_1[0] = 1; // x^n + 1

    // Special case: if S is all zeros
    if (degree(P_S, n) < 0) {
        // All shifts are zero
        if (degree(P_T, n) < 0) {
            // T is also zero
            // Any subset works: 2^n subsets
            // But we have n vectors, all zero -> each can be chosen freely
            // However, XOR is always 0, so only if T=0, answer is 2^n
            cout << (1LL << n) << '\n';
        } else {
            cout << 0 << '\n';
        }
        return 0;
    }

    // Compute g(x) = gcd(P_S(x), x^n - 1) = gcd(P_S, x^n + 1)
    Poly g = poly_gcd(P_S, xn_minus_1, n);

    int deg_g = degree(g, n);
    int rank = n - deg_g;       // Dimension of span
    long long num_solutions = 1LL << (n - rank); // 2^(n - dim) = 2^{deg_g}

    // Check if T is in the span: g(x) must divide P_T(x)
    if (degree(P_T, n) < 0) {
        // T is zero vector -> always in span
    } else if (deg_g < 0) {
        // g = 0? impossible since P_S non-zero
    } else {
        if (!divides(g, P_T, n)) {
            num_solutions = 0;
        }
    }

    cout << num_solutions << '\n';

    return 0;
}