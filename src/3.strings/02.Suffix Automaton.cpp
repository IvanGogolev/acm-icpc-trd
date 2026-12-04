// Title: Suffix automaton
// Task: Build an index of the contiguous substrings of a growing string. Call sa_init() and extend it once per character. To test a query, start at state 0 and follow its letters. The query occurs exactly when every required transition exists.
// Time: O(n log(sigma+1)) total, alphabet size sigma

struct state {
    int len, link;
    map<char, int> next;
};
vector<state> st;
int siz, last;
void sa_init() {
    st.assign(1, state{});
    siz = last = 0;
    st[0].len = 0;
    st[0].link = -1;
    siz++;
}
void sa_extend(char c) {
    int cur = siz++;
    st.emplace_back();
    st[cur].len = st[last].len + 1;
    int p;
    for (p = last; p != -1 && !st[p].next.count(c); p = st[p].link) {
        st[p].next[c] = cur;
    }
    if (p == -1) {
        st[cur].link = 0;
    } else {
        int q = st[p].next[c];
        if (st[p].len + 1 == st[q].len) {
            st[cur].link = q;
        } else {
            int clone = siz++;
            st.emplace_back();
            st[clone].len = st[p].len + 1;
            st[clone].next = st[q].next;
            st[clone].link = st[q].link;
            for (; p != -1 && st[p].next.count(c) && st[p].next[c] == q;
                 p = st[p].link) {
                st[p].next[c] = clone;
            }
            st[q].link = st[cur].link = clone;
        }
    }
    last = cur;
}
