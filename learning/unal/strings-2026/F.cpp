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
#define TRAVd(a, x) for (auto& a : std::views::reverse(x))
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

#define fill0(a) memset(a, 0, sizeof a)
#define fill(a, v) memset(a, v, sizeof a)

const char nl = '\n';


struct Trie {
    static const int MX_NODES = 1e6 + 5;
    static const int ALPHABET = 26;

    int adj[MX_NODES][ALPHABET];
    int cnt[MX_NODES];
    int end[MX_NODES];
    int nodes = 1;

    Trie() {
        reset();
    }

    void reset() {
        nodes = 1;
        fill(adj, -1);
        fill0(cnt);
        fill(end, -1);
    }

    bool has_child(const int &node, const int &child) {
        return adj[node][child] != -1 and cnt[adj[node][child]] > 0;
    }

    void insert(const int &id, const string &s) {
        int curr = 0;
        TRAV(c, s) {
            int child = c - 'a';
            if(!has_child(curr, child)) {
                adj[curr][child] = nodes++;
            }
            curr = adj[curr][child];
            cnt[curr]++;
        }
        end[curr] = id;
    }
    
    bool find_matches(_vi &ans, const string &s, int i) {
        _vb dead(sz(s), false);
        return find_matches_recursive(ans, dead, s, i);
    }

    bool find_matches_recursive(_vi &ans, _vb &dead, const string &s, int i) {
        if(i == sz(s)) return true;
        if(dead[i]) return false;

        int curr = 0;
        FOR(j, i, sz(s)) {
            int child = s[j] - 'a';
            if(!has_child(curr, child)) break;
            
            curr = adj[curr][child];

            if(end[curr] != -1) {
                ans.pb(end[curr]);
                if(find_matches_recursive(ans, dead, s, j + 1)) {
                    return true;
                }
                ans.pop_back();
            }
        }

        dead[i] = true;

        return false;
    }
};

string normalize(const string &s) {
    string normalized(sz(s), ' ');
    transform(rall(s), normalized.begin(), ::tolower);
    return normalized;
}


Trie trie;

void solve() {
    int n;
    cin >> n;
    
    string s;
    cin >> s;
    
    int m;
    cin >> m;
    
    trie.reset();
    _vs words(m);

    F0R(i, m) {
        cin >> words[i];
        trie.ins(i, normalize(words[i]));
    }
    
    _vi ans;

    trie.find_matches(ans, s, 0);

    F0R(i, sz(ans)) {
        if(i) cout << ' ';
        cout << words[ans[i]];
    }
    cout << nl;
    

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


