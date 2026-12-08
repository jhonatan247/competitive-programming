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
#define TRAVd(a,x) for (auto& a : views::reverse(x))
#define P_TRAV(k, a, x) for (auto& [k, a] : x)
#define REPEAT(a) while(a--)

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

#define nl endl

_vi reconstruct(const _vi &s, int n) {
    int shift = n % 4 == 2;
    int m = sz(s);

    F0R(s_parity, 2) {
        _vi p(m);
        p[0] = 0;
        int lo = 0;
        int hi = 0;

        int parity = s_parity;
        F0R(i, m - 1) {
            int edge_parity = shift;
            if(s[i] != s[i + 1]) edge_parity = 1 - shift;

            int direction = -1;
            if(edge_parity == parity) direction = 1;

            p[i + 1] = p[i] + direction;

            parity ^= 1;

            lo = min(lo, p[i + 1]);
            hi = max(hi, p[i + 1]);
        }

        if(hi - lo != n - 1) goto invalid;

        TRAV(x, p) x -= lo;

        F0R(i, m) {
            int color = 1 + ((p[i] + shift) / 2) % 2;
            if(color != s[i]) goto invalid;
        }

        TRAV(x, p) x++;
        
        return p;

        invalid:
            continue;
    }
    
    assert(false);
    return {};
    
}

void solve() {
    int n;
    cin >> n;
    
    cout << 2 << nl;

    int shift = n % 4 == 2; 
    
    F0R(i, n) {
        if(i) cout << ' ';
        int color = 1 + ((i + shift) / 2) % 2;
        cout << color;
    }
    cout << nl;
    
    int q;
    cin >> q;

    REPEAT(q) {
        int m;
        cin >> m;
        
        vector<int> S(m);
        F0R(i, m) {
            cin >> S[i];
        }
        

        _vi ans = reconstruct(S, n);

        F0R(i, m) {
            if(i) cout << ' ';
            cout << ans[i];
        }
        cout << nl;

    }
    
}

int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    int T = 1;

    while(T--) {
        solve();
        debug_print("TEST_CASE_DIV_LINE");
    }

    debug_print("EXECUTION_TIME");
    return 0;
}


