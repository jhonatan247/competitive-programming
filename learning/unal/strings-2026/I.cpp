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
#define F0Rd(i,a) for (int i = (a)-1; i >= 0; i--)
#define FOR(i, a, b) for (int i=a; i<(b); i++)
#define FORd(i,a,b) for (int i = (b)-1; i >= a; i--)
#define TRAV(a,x) for (auto& a : x)
#define TRAVd(a,x) for (auto a = x.rbegin(); a != x.rend(); ++a)
#define P_TRAV(k, a, x) for (auto& [k, a] : x)

#define sz(x) (int)(x).size()
#define all(x) x.begin(), x.end()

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

struct Hash {
    int n;
    
    _vm7 h7;
    _vm9 h9;
    _vm7 p7;
    _vm9 p9;

    Hash(string s) {
        n = sz(s);
        h7.assign(n + 1, 0);
        h9.assign(n + 1, 0);
        p7.assign(n + 1, 1);
        p9.assign(n + 1, 1);

        F0R(i, n) {
            h7[i + 1] = h7[i] * BASE + s[i];
            h9[i + 1] = h9[i] * BASE + s[i];
            p7[i + 1] = p7[i] * BASE;
            p9[i + 1] = p9[i] * BASE;

        }
    }

    _pl get(const int &l, const int &r) {
        auto x7 = h7[r + 1] - h7[l] * p7[r - l + 1];
        auto x9 = h9[r + 1] - h9[l] * p9[r - l + 1];

        return {x7(), x9()};
    }

};


void solve() {
    int n, m;
    cin >> n >> m;
    
    string p;
    cin >> p;
    
    vector<int> arr(m);
    F0R(i, m) {
        cin >> arr[i];
        arr[i]--;
    }
    
    sort(all(arr));


    Hash hash(p);

    _vi track(n, -1);
    int lastc = -1;
    int empty = n;
    
    Mint7 ans = 26;

    F0R(i, m) {
        int l = arr[i];
        if(l + sz(p) > n) goto impossible;
        if(lastc >= l) {
            int prev_r = track[lastc];
            int prev_l = prev_r - (lastc - l);
            auto prev_hash = hash.get(prev_l, prev_r);
            
            int curr_r = lastc - l;
            auto curr_hash = hash.get(0, curr_r);

            if(prev_hash != curr_hash) goto impossible;
        }
        int start = max(lastc + 1, l);
        FOR(j, start, l + sz(p)) {
            track[j] = j - l;
            empty--;
        }
        lastc = l + sz(p) - 1;
    }

    if(empty == 0) {
        cout << 1 << nl;
        return;
    }

    ans = ans.power(empty);
    cout << ans << nl;
    return;

    impossible:
        cout << 0 << nl;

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


