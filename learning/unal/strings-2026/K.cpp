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

#define fill0(a) memset(a, 0, sizeof a)
#define fill(a, v) memset(a, v, sizeof a)

const char nl = '\n';

struct BitTrie {
    static const int BITS = 30;
    static const int MAX_N = 3e5;
    static const int MAX_NODES = (MAX_N + 1) * BITS + 5;
    
    int adj[MAX_NODES][2];
    int cnt[MAX_NODES];

    int nodes = 1;
    
    BitTrie() {
        reset();
    }

    void reset() {
        fill0(cnt);
        fill(adj, -1);
        nodes = 1;
    }

    bool is_child(int node, int child) {
        return adj[node][child] != -1 and cnt[adj[node][child]] > 0;
    }

    int count(int node, int child) {
        return cnt[adj[node][child]];
    }

    void insert(int x) {
        int curr_node = 0;
        F0Rd(b, BITS) {
            int bit = (x >> b) & 1;
            if(!is_child(curr_node, bit)) adj[curr_node][bit] = nodes++;
            curr_node = adj[curr_node][bit];
            cnt[curr_node]++;
        }
    }

    int get_mex_xor(int x) {
        int curr_node = 0;
        int ans = 0;
        F0Rd(b, BITS) {
            int bit = (x >> b) & 1;
            int opposite = 1 - bit;
            
            int max_cnt = 1 << b;
            
            if(!is_child(curr_node, bit)) {
                return ans;
            }

            if(count(curr_node, bit) == max_cnt) {
                if(!is_child(curr_node, opposite)) {
                    ans |= 1 << b;
                    return ans;
                }
                if(count(curr_node, opposite) == max_cnt) {
                    ans |= 1 << (b + 1);
                    return ans;
                }
                ans |= 1 << b;
                curr_node = adj[curr_node][opposite];
            } else {
                curr_node = adj[curr_node][bit];
            }
        }
        return ans;
    }

};


BitTrie trie;

void solve() {
    int n, m;
    cin >> n >> m;
    
    trie.reset();

    set<int> unique;
    F0R(i, n) {
        int a;
        cin >> a;
        if(!unique.count(a)) {
            trie.ins(a);
            unique.ins(a);
        }
    }

    int accum = 0;

    F0R(i, m) {
        int x;
        cin >> x;
        accum ^= x;

        int ans = trie.get_mex_xor(accum);
        cout << ans << nl;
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


