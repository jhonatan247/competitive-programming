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


struct ZAlgorithm {
    static _vi compute_z(const string &s) {
        int n = sz(s);

        _vi Z(n);

        int l = 0;
        int r = 0;
        FOR(i, 1, n) {
            if(i > r) {
                l = r = i;
                goto explore;
            } else {
                int box_i = i - l;
                if(Z[box_i] < r - i + 1) {
                    Z[i] = Z[box_i];
                } else {
                    l = i;
                    goto explore;
                }
            }
            continue;

            explore:
            while(r < n and s[r] == s[r - l]) r++;
            Z[i] = r - l;
            r--;
        }
        return Z;
    }

    static _vi pattern_match(const string &s, const string &p) {
        string z_string = p;
        z_string += '$';
        z_string += s;

        _vi match_result;
        _vi Z = compute_z(z_string);

        int start = sz(p) + 1;

        FOR(i, start, sz(Z)) {
            if(Z[i] == sz(p)) match_result.pb(i - start);
        }
        return match_result;
    }
};


void solve() {
    string s;
    cin >> s;

    int n = sz(s);
    
    _vi Z = ZAlgorithm::compute_z(s);
    Z[0] = n;

    debug(Z);

    _vi cnt(n + 1);

    F0R(i, n) {
        if(Z[i] == 0) continue;
        cnt[Z[i]]++;
    }

    F0Rd(i, n) {
        cnt[i] += cnt[i + 1];
    }

    _vpi ans;

    F0Rd(i, n) {
        if(Z[i] == 0) continue;
        
        bool is_suffix = Z[i] + i == n;
        if(is_suffix) {
            ans.pb(mp(Z[i], cnt[Z[i]]));
        }
    }
    
    cout << sz(ans) << nl;
    
    P_TRAV(len, times, ans) {
        cout << len << ' ' << times << nl;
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


