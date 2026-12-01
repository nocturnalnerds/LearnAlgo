#include <iostream>
#include <vector>

#pragma GCC optimize ("O3")

using namespace std;

struct Node {
    int res[16];
    Node() {
        for (int i = 0; i < 16; ++i) res[i] = i; 
    }
};


namespace FastIO {
    static const int BUF_SIZE = 1 << 20;
    char buf_in[BUF_SIZE];
    int pos_in = 0, len_in = 0;

    inline char nextChar() {
        if (pos_in >= len_in) {
            len_in = fread(buf_in, 1, BUF_SIZE, stdin);
            pos_in = 0;
            if (!len_in) return EOF;
        }
        return buf_in[pos_in++];
    }

    template <typename T>
    inline bool readInt(T &x) {
        char c;
        bool neg = false;
        x = 0;
        do { c = nextChar(); } while (c <= ' ' && c != EOF);
        if (c == EOF) return false;
        if (c == '-') { neg = true; c = nextChar(); }
        for (; c >= '0' && c <= '9'; c = nextChar()) x = x * 10 + (c - '0');
        if (neg) x = -x;
        return true;
    }

    inline bool readChar(char &c) {
        do { c = nextChar(); } while (c <= ' ' && c != EOF);
        return c != EOF;
    }

    static char buf_out[BUF_SIZE];
    int pos_out = 0;

    inline void flushOut() {
        fwrite(buf_out, 1, pos_out, stdout);
        pos_out = 0;
    }

    inline void writeChar(char c) {
        if (pos_out >= BUF_SIZE) flushOut();
        buf_out[pos_out++] = c;
    }

    template <typename T>
    inline void writeInt(T x, char endChar = '\n') {
        if (x == 0) {
            writeChar('0');
            writeChar(endChar);
            return;
        }
        if (x < 0) {
            writeChar('-');
            x = -x;
        }
        char s[24];
        int n = 0;
        while (x) {
            s[n++] = '0' + (x % 10);
            x /= 10;
        }
        while (n--) writeChar(s[n]);
        writeChar(endChar);
    }

    struct Flusher {
        ~Flusher() { flushOut(); }
    } flusher;
}
using namespace FastIO;

struct SegmentTree {
    int n;
    vector<Node> Tree;

    Node merge(const Node &left, const Node &right) {
        Node temp;
        for (int i = 0; i < 16; i++)
            temp.res[i] = right.res[left.res[i]];
        return temp;
    }

    void build(const vector<Node> &arr, int node, int left, int right) {
        if (left == right) {
            Tree[node] = arr[left];
            return;
        }
        int mid = (left + right) / 2;
        build(arr, node * 2, left, mid);
        build(arr, node * 2 + 1, mid + 1, right);
        Tree[node] = merge(Tree[node * 2], Tree[node * 2 + 1]);
    }

    void update(int idx, int l, int r, int pos, const Node &val) {
        if (l == r) {
            Tree[idx] = val;
            return;
        }
        int mid = (l + r) / 2;
        if (pos <= mid)
            update(idx * 2, l, mid, pos, val);
        else
            update(idx * 2 + 1, mid + 1, r, pos, val);
        Tree[idx] = merge(Tree[idx * 2], Tree[idx * 2 + 1]);
    }

    SegmentTree(const vector<Node> &arr) {
        n = arr.size();
        Tree.resize(n * 4);
        build(arr, 1, 0, n - 1);
    }

    int getResult() const {
        return Tree[1].res[0]; 
    }
};


Node createRes(char op, int val) {
    Node temp;
    for (int i = 0; i < 16; i++) {
        if (op == '+') temp.res[i] = (i + val) & 15;
        else temp.res[i] = (i ^ val);
    }
    return temp;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    readInt(N); readInt(Q);
    vector<Node> arr(N);

    for (int i = 0; i < N; i++) {
        char op;
        int val;
        readInt(op); readInt(val);
        arr[i] = createRes(op, val);
    }

    SegmentTree segT(arr);

    while (Q--) {
        int i;
        char t;
        int k;
        readInt(i); readInt(t);readInt(k);
        Node m = createRes(t, k);
        segT.update(1, 0, N - 1, i - 1, m); 
        cout << segT.getResult() << "\n";
    }

    return 0;
}
