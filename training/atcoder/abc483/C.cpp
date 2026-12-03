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

struct Comparator {
    bool operator()(const _pi &a, const _pi &b) const {
        if(a.fr == b.fr) {
            return a.sc < b.sc;
        }
        return a.fr > b.fr;
    }
};

void solve() {
    int n, m;
    cin >> n >> m;
    
    vector<pair<int,int>> arr(m);
    map<int,int> votes;
    _pi winner = mp(-1, -1);
    F0R(i, m) {
        cin >> arr[i].fr >> arr[i].sc;
        if(votes.count(arr[i].fr)) {
            votes[arr[i].fr]++;
        } else {
            votes[arr[i].fr] = 1;
        }
        int curr_votes = votes[arr[i].fr];
        if((curr_votes > winner.fr) or (curr_votes == winner.fr and arr[i].fr < winner.sc)) {
            winner = {curr_votes, arr[i].fr};
        }
    }

    set<_pi, Comparator> scrutin;
    P_TRAV(candidate, count, votes) {
        scrutin.ins(mp(count, candidate));
    }

    _vpi winners(n + 1);
    FOR(i, 1, n + 1) {
        winners[i] = winner;
    }
    
    sort(all(arr));

    int i = 0;
    int curr = arr[0].fr;
    while(i < m) {
        int start = i;
        int votes_cnt = 0;
        while(i < m and arr[i].fr == curr) {
            if(votes.count(arr[i].sc)) {
                scrutin.erase(mp(votes[arr[i].sc], arr[i].sc));
                votes[arr[i].sc]++;
            } else {
                votes[arr[i].sc] = 1;
            }
            scrutin.ins(mp(votes[arr[i].sc], arr[i].sc));
            votes_cnt++;
            i++;
        }

        int curr_votes = votes[curr];

        scrutin.erase(mp(curr_votes, curr));
        scrutin.ins(mp(curr_votes - votes_cnt, curr));
        winners[curr] = *scrutin.begin();
        scrutin.erase(mp(curr_votes - votes_cnt, curr));
        scrutin.ins(mp(curr_votes, curr));
        
        FOR(j, start, i) {
            scrutin.erase(mp(votes[arr[j].sc], arr[j].sc));
            votes[arr[j].sc]--;
            scrutin.ins(mp(votes[arr[j].sc], arr[j].sc));
        }
        
        if(i < m) {
            curr = arr[i].fr;
        }

    }

    FOR(j, 1, n + 1) {
        cout << winners[j].sc << nl;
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


