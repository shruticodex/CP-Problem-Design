#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>

using namespace std;

typedef long long ll;
const int MOD = 998244353;

// Helper to rotate string
string rotate_right(string s, int k) {
    int n = s.length();
    k %= n;
    if (k == 0) return s;
    return s.substr(n - k) + s.substr(0, n - k);
}

// Simple bitwise XOR for strings
string xor_strings(string a, string b) {
    string res = "";
    for (int i = 0; i < a.length(); i++) {
        res += (a[i] == b[i] ? '0' : '1');
    }
    return res;
}

int main() {
    int n;
    cin >> n;
    string s, t;
    cin >> s >> t;

    if (n > 22) {
        cerr << "Brute force only supports n <= 22" << endl;
        return 1;
    }

    vector<string> shifts;
    for (int i = 0; i < n; i++) {
        shifts.push_back(rotate_right(s, i));
    }

    ll count = 0;
    // Iterate through all 2^n subsets
    for (ll i = 0; i < (1LL << n); i++) {
        string current_xor(n, '0');
        for (int j = 0; j < n; j++) {
            if ((i >> j) & 1) {
                current_xor = xor_strings(current_xor, shifts[j]);
            }
        }
        if (current_xor == t) {
            count = (count + 1) % MOD;
        }
    }

    cout << count << endl;
    return 0;
}