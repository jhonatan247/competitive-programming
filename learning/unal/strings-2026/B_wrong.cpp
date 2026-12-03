#ifdef LOCAL
    #include <local/debug.h>
#else
    #define debug(...) ((void)0)
    #define debug_print(...) ((void)0)
#endif

#include <bits/stdc++.h>
#include <cassert>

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
#define rall(a) a.rbegin(), a.rend()
#define mp make_pair
#define pb push_back
#define fr first
#define sc second
#define lb lower_bound
#define ub upper_bound
#define ins insert

#define uid(a, b) uniform_int_distribution<_ll>(a, b)(rng)

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

const char nl = '\n';

const _ll MOD7 = 1e9 + 7;
const _ll MOD9 = 1e9 + 9;
const _ll MODM = (1ll<<61) - 1;
const _ll BASE = uid(255, MOD7 - 1);

struct Hasher {
    int n;
    _vl h1, h2, p1, p2;

    Hasher(const string& s) {
        n = sz(s);
        h1.assign(n + 1, 0);
        h2.assign(n + 1, 0);
        p1.assign(n + 1, 1);
        p2.assign(n + 1, 1);
        F0R(i, n) {
            h1[i + 1] = (h1[i] * BASE + s[i]) % MOD7;
            h2[i + 1] = (h2[i] * BASE + s[i]) % MOD9;
            p1[i + 1] = (p1[i] * BASE) % MOD7;
            p2[i + 1] = (p2[i] * BASE) % MOD9;
        }
    }

    _pl get(int l, int r) {
        _ll x1 = (h1[r + 1] - (h1[l] * p1[r - l + 1]) % MOD7 + MOD7) % MOD7;
        _ll x2 = (h2[r + 1] - (h2[l] * p2[r - l + 1]) % MOD9 + MOD9) % MOD9;

        return {x1, x2};
    }
};

void solve() {
    string s;
    cin >> s;

    Hasher h(s);
    
    string A;
    cin >> A;
    
    int k;
    cin >> k;
    

    queue<int> bads;
    int l = 0;
    int r = 0;

    set<_pl> goods;
    while(r <= sz(s)) {
        if(r < sz(s) and A[s[r] - 'a'] == '0') {
            bads.push(r);
        }
        if(sz(bads) > k or r == sz(s)) {
            int sz = r - l;
            FOR(i, 1, sz + 1) {
                F0R(j, sz - i + 1) {
                    _pl sub = h.get(l + j, l + j + i - 1);
                    goods.ins(sub);
                }
            }
            if(sz(bads)) {
                l = bads.front() + 1;
                bads.pop();
            }
        }
        r++;
    }

    cout << sz(goods) << nl;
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


