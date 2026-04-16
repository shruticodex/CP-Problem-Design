#include <iostream>
#include <string>
#include <bitset>
#include <vector>

using namespace std;

typedef long long ll;
const int MOD = 998244353;
const int MAXN = 100005;

struct Poly {
    bitset<MAXN> b;
    int deg;
    Poly() : deg(-1) {}
    void update_deg() { while (deg >= 0 && !b[deg]) deg--; }
};

Poly poly_gcd(Poly a, Poly b) {
    while (b.deg >= 0) {
        if (a.deg < b.deg) swap(a, b);
        a.b ^= (b.b << (a.deg - b.deg));
        a.update_deg();
    }
    return a;
}

ll power(ll base, ll exp) {
    ll res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp /= 2;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int n; cin >> n;
    string s_s, t_s; cin >> s_s >> t_s;
    Poly ps, pt, mod_p;
    for(int i=0; i<n; ++i) {
        if(s_s[i] == '1') ps.b[i] = 1;
        if(t_s[i] == '1') pt.b[i] = 1;
    }
    ps.deg = n-1; ps.update_deg();
    pt.deg = n-1; pt.update_deg();
    mod_p.b[0] = 1; mod_p.b[n] = 1; mod_p.deg = n;

    Poly g = poly_gcd(ps, mod_p);
    Poly rem = pt;
    while (rem.deg >= g.deg && rem.deg >= 0) {
        rem.b ^= (g.b << (rem.deg - g.deg));
        rem.update_deg();
    }
    if (rem.deg >= 0) {
        // T is not in the span of the cyclic shifts
        cout << 0 << endl;
    } else {
        // The number of free variables (nullity) is exactly deg(G).
        // If G = 1, deg = 0, nullity = 0, only 1 way (the subset itself).
        // If G = x+1, deg = 1, nullity = 1, 2 ways.
        int nullity = g.deg; 
        cout << power(2, nullity) << endl;
    }
    return 0;
}