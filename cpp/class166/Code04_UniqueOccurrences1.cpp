// 独特事件，C++17 移植自 Java 版
// 一共有n个节点，n-1条无向边，边给定颜色值，所有节点连成一棵树
// 定义f(u, v) : 点u到点v的简单路径上恰好出现一次的颜色的数量
// 打印 ∑(u = 1..n) ∑(v = u + 1..n) f(u, v) 的结果
// 1 <= 颜色值 <= n <= 2 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF1681F
// 测试链接 : https://codeforces.com/problemset/problem/1681/F
//
// 与 Java 版唯一的差别是命名：union -> Union，nextt/nextc -> nxtt/nxtc。
// 思路：按“颜色”做线段树分治。dfs 到叶子颜色c时，并查集里留下的是
// “所有颜色 != c 的边”构成的森林；对每条颜色为c的边(x,y)，x侧与y侧大小之积
// 恰好是“路径上唯一一条c色边就是这条边”的点对数，累加即可。

#include <cstdio>

const int MAXN = 500001;
const int MAXT = 10000001;
int n, v;

int father[MAXN];
int siz[MAXN];
int rollback[MAXN][2];
int opsize = 0;

// 每种颜色拥有哪些边的列表
int headc[MAXN];
int nxtc[MAXN];
int xc[MAXN];
int yc[MAXN];
int cntc = 0;

// 颜色轴线段树的区间任务列表
int headt[MAXN << 2];
int nxtt[MAXT];
int xt[MAXT];
int yt[MAXT];
int cntt = 0;

long long ans = 0;

void addEdgeC(int i, int x, int y) {
    nxtc[++cntc] = headc[i];
    xc[cntc] = x;
    yc[cntc] = y;
    headc[i] = cntc;
}

void addEdgeS(int i, int x, int y) {
    nxtt[++cntt] = headt[i];
    xt[cntt] = x;
    yt[cntt] = y;
    headt[i] = cntt;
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
        addEdgeS(i, jobx, joby);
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
    for (int ei = headt[i]; ei > 0; ei = nxtt[ei]) {
        Union(xt[ei], yt[ei]);
        unionCnt++;
    }
    if (l == r) {
        for (int ei = headc[l], fx, fy; ei > 0; ei = nxtc[ei]) {
            fx = find(xc[ei]);
            fy = find(yc[ei]);
            ans += (long long) siz[fx] * siz[fy];
        }
    } else {
        int mid = (l + r) >> 1;
        dfs(l, mid, i << 1);
        dfs(mid + 1, r, i << 1 | 1);
    }
    for (int j = 1; j <= unionCnt; j++) {
        undo();
    }
}

// 读写工具类，思路同 Java 版：自己开缓冲，逐字节读写
struct FastIO {
    static const int SZ = 1 << 16;
    char ib[SZ];
    char ob[SZ];
    int il = 0;
    int ip = 0;
    int ol = 0;

    int readByte() {
        if (ip >= il) {
            ip = 0;
            il = (int) fread(ib, 1, SZ, stdin);
            if (il <= 0) {
                return -1;
            }
        }
        return (unsigned char) ib[ip++];
    }

    int nextInt() {
        int b;
        do {
            b = readByte();
        } while (b != -1 && b <= ' ');
        bool neg = false;
        if (b == '-') {
            neg = true;
            b = readByte();
        }
        int x = 0;
        while (b >= '0' && b <= '9') {
            x = x * 10 + (b - '0');
            b = readByte();
        }
        return neg ? -x : x;
    }

    void flushBuf() {
        if (ol > 0) {
            fwrite(ob, 1, ol, stdout);
            ol = 0;
        }
    }

    void putChar(char c) {
        if (ol == SZ) {
            flushBuf();
        }
        ob[ol++] = c;
    }

    void writeStr(const char* s) {
        for (; *s != '\0'; ++s) {
            putChar(*s);
        }
    }

    void writeInt(int x) {
        if (x < 0) {
            putChar('-');
            x = -x;
        }
        char t[12];
        int p = 0;
        do {
            t[p++] = (char) ('0' + x % 10);
            x /= 10;
        } while (x != 0);
        while (p > 0) {
            putChar(t[--p]);
        }
    }

    void writeLong(long long x) {
        if (x < 0) {
            putChar('-');
            x = -x;
        }
        char t[24];
        int p = 0;
        do {
            t[p++] = (char) ('0' + (int) (x % 10));
            x /= 10;
        } while (x != 0);
        while (p > 0) {
            putChar(t[--p]);
        }
    }

    void flush() {
        flushBuf();
        fflush(stdout);
    }
};

int main() {
    FastIO io;
    n = io.nextInt();
    v = n;
    for (int i = 1, x, y, c; i < n; i++) {
        x = io.nextInt();
        y = io.nextInt();
        c = io.nextInt();
        addEdgeC(c, x, y);
        // 颜色c的边，在“叶子颜色 != c”的地方都留在图里
        if (c > 1) {
            add(1, c - 1, x, y, 1, v, 1);
        }
        if (c < v) {
            add(c + 1, v, x, y, 1, v, 1);
        }
    }
    for (int i = 1; i <= n; i++) {
        father[i] = i;
        siz[i] = 1;
    }
    dfs(1, v, 1);
    io.writeLong(ans);
    io.putChar('\n');
    io.flush();
    return 0;
}