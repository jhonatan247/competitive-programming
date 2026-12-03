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
#define P_TRAV(f, s, x) for (auto& [f, s] : x)
#define T_TRAV(f, s, t, x) for (auto& [f, s, t] : x)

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

struct BinTrie {
    static const int BITS = 30;
    static const int MX_N = 2e5;
    static const int MX_NODES = (MX_N + 1) * BITS + 5;

    int adj[MX_NODES][2];
    int cnt[MX_NODES];

    int nodes = 1;

    BinTrie() {
        reset();
    }

    void reset() {
        nodes = 1;
        
        fill0(cnt);
        fill(adj, -1);
    }

    bool has_child(int node, int bit) {
        return adj[node][bit] != -1 and cnt[adj[node][bit]] > 0;
    }
    
    void insert(int x) {
        int curr_node = 0;
        F0Rd(b, BITS) {
            int bit = (x >> b) & 1;
            if(!has_child(curr_node, bit)) {
                adj[curr_node][bit] = nodes++;
            }
            curr_node = adj[curr_node][bit];
            cnt[curr_node]++;
        }
    }

    void erase(int x) {
        int curr_node = 0;
        F0Rd(b, BITS) {
            int bit = (x >> b) & 1;
            curr_node = adj[curr_node][bit];
            cnt[curr_node]--;
        }
        
    }

    bool count(int x) {
        int curr_node = 0;
        F0Rd(b, BITS) {
            int bit = (x >> b) & 1;
            if(!has_child(curr_node, bit)) {
                return 0;
            }
            curr_node = adj[curr_node][bit];
        }
        return cnt[curr_node];
    }

    int max_xor(int x) {
        int curr_node = 0;
        int ans = 0;
        F0Rd(b, BITS) {
            int bit = (x >> b) & 1;
            if(has_child(curr_node, 1 - bit)) {
                ans |= 1 << b;
                curr_node = adj[curr_node][1 - bit];
            } else {
                curr_node = adj[curr_node][bit];
            }
        }
        return ans;
    }
};

BinTrie trie;

void solve() {
    int q;
    cin >> q;
    
    trie.reset();
    trie.ins(0);

    while(q--) {
        char type;
        int x;
        cin >> type >> x;

        if(type == '+') {
            trie.ins(x);
            debug(type, x, trie.count(x));
        } else if (type == '-') {
            trie.erase(x);
            debug(type, x, trie.count(x));
        } else {
            cout << trie.max_xor(x) << nl;
        }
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



