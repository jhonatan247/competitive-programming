#ifdef LOCAL
    #include <local/debug.h>
#else
    #define debug(...) ((void)0)
    #define debug_print(...) ((void)0)
#endif

#include <bits/stdc++.h>
#include <cassert>

#include "algo/modular.h"

using namespace std;

typedef int64_t _ll;
typedef long double _ld;
typedef complex<_ld> _cd;

typedef pair<int, int> _pi;
typedef pair<_ll,_ll> _pl;
typedef pair<_ld,_ld> _pd;

typedef vector<int> _vi;
typedef vector<bool> _vb;
typedef vector<string> _vs;
typedef vector<_ld> _vd;
typedef vector<_ll> _vl;
typedef vector<_cd> _vcd;
typedef vector<_pi> _vpi;
typedef vector<_pl> _vpl;

#define F0R(i, a) for (int i=0; i<(a); i++)

#define sz(x) (int)(x).size()
#define all(x) x.begin(), x.end()
#define rall(a) a.rbegin(), a.rend()
#define mp make_pair
#define pb push_back
#define fr first
#define sc second
#define lb lower_bound
#define ub upper_bound
#define ins insert

#define uid(a, b) uniform_int_distribution<int>(a, b)(rng)

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

const char nl = '\n';

const _ll MOD7 = 1000000007;
const _ll MOD9 = 1000000009;
const _ll BASE = uid(255, MOD7 - 1);

using Mint7 = Modular<integral_constant<_ll, MOD7>, true>;
using Mint9 = Modular<integral_constant<_ll, MOD9>, true>;

typedef vector<Mint7> _vm7;
typedef vector<Mint9> _vm9;

struct Hasher {
    string s;
    int n;
    
    _vm7 p7;
    _vm9 p9;
    
    _pl h;

    Hasher(string &_s) : s(_s) {
        n = sz(s);

        p7.assign(n + 1, 1);
        p9.assign(n + 1, 1);

        F0R(i, n) {
            p7[i + 1] = p7[i] * BASE;
            p9[i + 1] = p9[i] * BASE;
        }
        
        h = build_hash(s);
    }
    
    static _pl build_hash(string &s) {
        Mint7 h7 = 0;
        Mint9 h9 = 0;

        F0R(i, sz(s)) {
            h7 = h7 * BASE + s[i];
            h9 = h9 * BASE + s[i];
        }

        return mp(h7(), h9());
    }
    

    _pl get_after_replace(const int &i, const char &c) {
        Mint7 diff7 = c - s[i];
        Mint9 diff9 = c - s[i];

        Mint7 x7 = h.first + diff7 * p7[n - 1 - i];
        Mint9 x9 = h.second + diff9 * p9[n - 1 - i];

        return mp(x7(), x9());
    }
};


void solve() {
    int n, m;
    cin >> n >> m;

    set<_pl> mem;
    F0R(i, n) {
        string s;
        cin >> s;
        
        auto s_hash = Hasher::build_hash(s);
        mem.ins(s_hash);
    }

    while(m--) {
        string s;
        cin >> s;
        
        Hasher s_hash(s);

        F0R(i, sz(s)) {
            int original = s[i] - 'a';
            F0R(j, 26) {
                if(j == original) continue;
                char new_c = (char)('a' + j);
                auto new_hash = s_hash.get_after_replace(i, new_c);

                if(mem.count(new_hash)) {
                    cout << "YES" << nl;
                    goto found;
                }
            }
        }
        cout << "NO" << nl;
        found:
        continue;
    }
    

}

int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    int T = 1;
    #ifdef LOCAL
    debug_print("LOCAL_MULTI_TEST_CASE_WARNING");
    cin >> T;
    #endif

    while(T--) {
        solve();
        debug_print("TEST_CASE_DIV_LINE");
    }

    debug_print("EXECUTION_TIME");
    return 0;
}


