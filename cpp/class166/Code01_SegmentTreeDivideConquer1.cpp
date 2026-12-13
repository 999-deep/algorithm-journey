// 线段树分治模版题，C++17 移植自 Java 版
// 一共有n个节点，一共有m条操作，每条操作是如下三种类型中的一种
// 操作 0 x y : 点x和点y之间一定没有边，现在增加一条边
// 操作 1 x y : 点x和点y之间一定存在边，现在删除这条边
// 操作 2 x y : 查询点x和点y是否联通
// 1 <= n <= 5000
// 1 <= m <= 500000
// 不强制在线，可以离线处理
// 测试链接 : https://loj.ac/p/121
//
// 与 Java 版唯一的差别是命名，逻辑逐行对应：
//   union 是 C++ 关键字 -> 方法名改成 Union
//   next  与 std::next 撞名 -> 数组名改成 nxt
// 另外把 Java 的 FastIO 换成同样思路的 fread/fwrite 手写缓冲。

#include <cstdio>
#include <algorithm>

// 点的数量最大值
const int MAXN = 5001;
// 操作数量最大值
const int MAXM = 500001;
// 任务数量最大值
const int MAXT = 5000001;

int n, m;

// 操作类型op、端点u、端点v
int op[MAXM];
int u[MAXM];
int v[MAXM];

// last[x][y] : 点x和点y的边，上次出现的时间点
int last[MAXN][MAXN];

// 可撤销并查集
int father[MAXN];
int siz[MAXN];
int rollback[MAXN][2];
int opsize = 0;

// 线段树每个区间拥有哪些任务的列表，链式前向星表示
int head[MAXM << 2];
int nxt[MAXT];
int tox[MAXT];
int toy[MAXT];
int cnt = 0;

// ans[i]为第i条操作的答案，只有查询操作才有答案
bool ans[MAXM];

void addEdge(int i, int x, int y) {
    nxt[++cnt] = head[i];
    tox[cnt] = x;
    toy[cnt] = y;
    head[i] = cnt;
}

int find(int i) {
    while (i != father[i]) {
        i = father[i];
    }
    return i;
}

void Union(int x, int y) {
    int fx = find(x);
    int fy = find(y);
    if (siz[fx] < siz[fy]) {
        int tmp = fx;
        fx = fy;
        fy = tmp;
    }
    father[fy] = fx;
    siz[fx] += siz[fy];
    rollback[++opsize][0] = fx;
    rollback[opsize][1] = fy;
}

void undo() {
    int fx = rollback[opsize][0];
    int fy = rollback[opsize--][1];
    father[fy] = fy;
    siz[fx] -= siz[fy];
}

void add(int jobl, int jobr, int jobx, int joby, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        addEdge(i, jobx, joby);
    } else {
        int mid = (l + r) >> 1;
        if (jobl <= mid) {
            add(jobl, jobr, jobx, joby, l, mid, i << 1);
        }
        if (jobr > mid) {
            add(jobl, jobr, jobx, joby, mid + 1, r, i << 1 | 1);
        }
    }
}

void dfs(int l, int r, int i) {
    int unionCnt = 0;
    for (int ei = head[i], x, y, fx, fy; ei > 0; ei = nxt[ei]) {
        x = tox[ei];
        y = toy[ei];
        fx = find(x);
        fy = find(y);
        if (fx != fy) {
            Union(fx, fy);
            unionCnt++;
        }
    }
    if (l == r) {
        if (op[l] == 2) {
            ans[l] = find(u[l]) == find(v[l]);
        }
    } else {
        int mid = (l + r) / 2;
        dfs(l, mid, i << 1);
        dfs(mid + 1, r, i << 1 | 1);
    }
    for (int j = 1; j <= unionCnt; j++) {
        undo();
    }
}

void prepare() {
    for (int i = 1; i <= n; i++) {
        father[i] = i;
        siz[i] = 1;
    }
    for (int i = 1, t, x, y; i <= m; i++) {
        t = op[i];
        x = u[i];
        y = v[i];
        if (t == 0) {
            last[x][y] = i;
        } else if (t == 1) {
            add(last[x][y], i - 1, x, y, 1, m, 1);
            last[x][y] = 0;
        }
    }
    for (int x = 1; x <= n; x++) {
        for (int y = x + 1; y <= n; y++) {
            if (last[x][y] != 0) {
                add(last[x][y], m, x, y, 1, m, 1);
            }
        }
    }
}

// 读写工具类，思路同 Java 版的 FastIO：自己开缓冲，逐字节读写
struct FastIO {
    static const int BUFSZ = 1 << 16;
    FILE* in;
    FILE* out;
    char inbuf[BUFSZ];
    char outbuf[BUFSZ];
    int lenbuf = 0;
    int ptrbuf = 0;
    int outlen = 0;

    FastIO(FILE* i, FILE* o) : in(i), out(o) {}

    int readByte() {
        if (ptrbuf >= lenbuf) {
            ptrbuf = 0;
            lenbuf = (int) fread(inbuf, 1, BUFSZ, in);
            if (lenbuf <= 0) {
                return -1;
            }
        }
        return (unsigned char) inbuf[ptrbuf++];
    }

    int nextInt() {
        int b;
        do {
            b = readByte();
        } while (b != -1 && b <= ' ');
        bool negative = false;
        if (b == '-') {
            negative = true;
            b = readByte();
        }
        int val = 0;
        while (b >= '0' && b <= '9') {
            val = val * 10 + (b - '0');
            b = readByte();
        }
        return negative ? -val : val;
    }

    void putByte(char c) {
        if (outlen == BUFSZ) {
            flushBuf();
        }
        outbuf[outlen++] = c;
    }

    void write(const char* s) {
        for (; *s != '\0'; ++s) {
            putByte(*s);
        }
    }

    void writeInt(int x) {
        if (x < 0) {
            putByte('-');
            x = -x;
        }
        char tmp[12];
        int p = 0;
        do {
            tmp[p++] = (char) ('0' + x % 10);
            x /= 10;
        } while (x != 0);
        while (p > 0) {
            putByte(tmp[--p]);
        }
    }

    void writeLong(long long x) {
        if (x < 0) {
            putByte('-');
            x = -x;
        }
        char tmp[24];
        int p = 0;
        do {
            tmp[p++] = (char) ('0' + (int) (x % 10));
            x /= 10;
        } while (x != 0);
        while (p > 0) {
            putByte(tmp[--p]);
        }
    }

    void flushBuf() {
        if (outlen > 0) {
            fwrite(outbuf, 1, outlen, out);
            outlen = 0;
        }
    }

    void flush() {
        flushBuf();
        fflush(out);
    }
};

int main() {
    FastIO io(stdin, stdout);
    n = io.nextInt();
    m = io.nextInt();
    for (int i = 1, t, x, y; i <= m; i++) {
        t = io.nextInt();
        x = io.nextInt();
        y = io.nextInt();
        op[i] = t;
        u[i] = std::min(x, y);
        v[i] = std::max(x, y);
    }
    prepare();
    dfs(1, m, 1);
    for (int i = 1; i <= m; i++) {
        if (op[i] == 2) {
            if (ans[i]) {
                io.write("Y\n");
            } else {
                io.write("N\n");
            }
        }
    }
    io.flush();
    return 0;
}