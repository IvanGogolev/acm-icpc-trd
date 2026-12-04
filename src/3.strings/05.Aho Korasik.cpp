// Title: Aho-Corasick matching
// Task: Find all occurrences of many patterns in one pass over a text. Add each nonempty pattern with an ID, build once, then call go for each text character starting at state 0. report emits all IDs ending there. For patterns "he" and "she", both match at the end of "she".
// Time: O(L log(sigma+1)) insert, O(S H log(sigma+1)) build, O(n log(sigma+1) + matches) scan. L input letters, S states, H trie height

struct Aho {
    struct Node {
        map<char, int> nxt;
        vi ids;
        int link = 0, out = 0;
    };
    vector<Node> t{1};
    void add(const string &s, int id) {
        int v = 0;
        for (char c : s) {
            if (!t[v].nxt.count(c)) {
                t[v].nxt[c] = sz(t);
                t.emplace_back();
            }
            v = t[v].nxt[c];
        }
        t[v].ids.pb(id);
    }
    int go(int v, char c) const {
        while (v && !t[v].nxt.count(c)) v = t[v].link;
        auto it = t[v].nxt.find(c);
        return it == t[v].nxt.end() ? 0 : it->second;
    }
    void build() {
        vi q;
        for (auto [c, v] : t[0].nxt) q.pb(v);
        fi(0, sz(q) - 1) {
            int v = q[i];
            for (auto [c, u] : t[v].nxt) {
                int p = go(t[v].link, c);
                t[u].link = p;
                t[u].out = t[p].ids.empty() ? t[p].out : p;
                q.pb(u);
            }
        }
    }
    // v = go(v,c) for each text character; emit all IDs ending here.
    template<class Emit> void report(int v, Emit emit) const {
        for (int u = v; u; u = t[u].out) {
            for (int id : t[u].ids) emit(id);
        }
    }
};
