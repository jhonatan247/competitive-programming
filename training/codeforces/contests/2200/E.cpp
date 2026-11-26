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

const char nl = '\n';
const _ll MX = 1000001;

_ll LP[MX + 5];
vector<_ll> P;

void linear_sieve(_ll n) {
    for (_ll i = 2; i <= n; ++i) {
        if (LP[i] == 0) {
            LP[i] = i;
            P.push_back(i);
        }
        for (_ll p : P) {
            if (p > LP[i] || i * p > n) break;
            LP[i * p] = p;
        }
    }
}

void solve() {
    int n;
    cin >> n;
    
    vector<int> arr(n);
    F0R(i, n) {
        cin >> arr[i];
    }

    if(is_sorted(all(arr))) {
        cout << "Bob" << nl;
        return;
    }

    _vl factors;

    F0R(i, n) {
        _ll curr = arr[i];
        _ll prime = LP[curr];
        while(curr != 1 and curr % prime == 0) {
            curr /= prime;
        }

        if(curr != 1) {
            cout << "Alice" << nl;
            return;
        }

        factors.pb(prime);
    }

    if(!is_sorted(all(factors))) {
        cout << "Alice" << nl;
        return;
    }

    cout << "Bob" << nl;
    

}

int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    linear_sieve(MX);

    int T = 1;
    cin >> T;

    while(T--) {
        solve();
        debug_print("TEST_CASE_DIV_LINE");
    }

    debug_print("EXECUTION_TIME");
    return 0;
}


