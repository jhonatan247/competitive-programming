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

#define F0R(i, a) for (int i=0; i<(a); i++)

#define sz(x) (int)(x).size()
#define all(x) x.begin(), x.end()

const char nl = '\n';


struct AhoCorasick {
    const int ALPHABET_SIZE = 26;
    const int FIRST_CHAR = 'a';

    struct Node {
        int next[ALPHABET_SIZE];
        int link;
        _ll word_cnt;

        Node() {
            fill(begin(next), end(next), 0);
            link = 0;
            word_cnt = 0;
        }
    };

    vector<Node> trie;

    AhoCorasick() {
        trie.emplace_back();
    }

    void add_pattern(const string &p) {

    }

    void build() {
        
    }
};





struct AhoCorasick {
    static const int ALPHABET_SIZE = 26;
    static const char FIRST_CHAR = 'a';

    struct Node {
        int next[ALPHABET_SIZE];
        int fail;
        // Total number of dictionary patterns ending at this node OR any of its suffixes
        long long word_count; 

        Node() {
            fill(begin(next), end(next), 0);
            fail = 0;
            word_count = 0;
        }
    };

    vector<Node> trie;

    AhoCorasick() {
        trie.emplace_back();
    }

    void add_pattern(const string& pattern) {
        int curr = 0;
        for (char ch : pattern) {
            int c = ch - FIRST_CHAR;
            if (trie[curr].next[c] == 0) {
                trie[curr].next[c] = trie.size();
                trie.emplace_back();
            }
            curr = trie[curr].next[c];
        }
        // Increment count of patterns ending exactly at this node
        trie[curr].word_count++;
    }

    void build() {
        queue<int> q;
        for (int c = 0; c < ALPHABET_SIZE; c++) {
            int child = trie[0].next[c];
            if (child != 0) {
                trie[child].fail = 0;
                q.push(child);
            }
        }

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            int f = trie[u].fail;
            
            // Inherit all valid pattern endings from the longest proper suffix!
            // Because BFS visits shorter nodes first, trie[f].word_count is already finalized.
            trie[u].word_count += trie[f].word_count;

            for (int c = 0; c < ALPHABET_SIZE; c++) {
                int v = trie[u].next[c];
                if (v != 0) {
                    trie[v].fail = trie[f].next[c];
                    q.push(v);
                } else {
                    trie[u].next[c] = trie[f].next[c];
                }
            }
        }
    }

    // Returns an array where res[k] = number of patterns ending at index k of 'text'
    vector<long long> get_end_counts(const string& text) {
        vector<long long> res(text.length(), 0);
        int curr = 0;
        for (int k = 0; k < (int)text.length(); k++) {
            int c = text[k] - FIRST_CHAR;
            curr = trie[curr].next[c];
            res[k] = trie[curr].word_count;
        }
        return res;
    }
};



void solve() {
    string t;
    cin >> t;
    
    int n;
    cin >> n;

    F0R(i, n) {
        string s;
        cin >> s;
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


