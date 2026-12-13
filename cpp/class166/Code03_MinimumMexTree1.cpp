// 最小mex生成树，C++17 移植自 Java 版
// 给定n个点，m条边的无向连通图，边有边权
// 自然数集合S的mex含义为：最小的、没有出现在S中的自然数
// 现在你要求出一个这个图的生成树，使得其边权集合的mex尽可能小
// 对本题来说，注意0是自然数
// 1 <= n <= 10^6
// 1 <= m <= 2 * 10^6
// 0 <= 边权 <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P5631
//
// 与 Java 版唯一的差别是命名：union -> Union，next -> nxt。
// 思路：对“候选答案 x”建时间轴 [0, MAXV]，一条权为w的边在除 x == w 以外的所有
// 时刻都可用；于是每条边被拆成 [0, w-1] 和 [w+1, MAXV] 两段挂到线段树上。
// dfs 到叶子 x 时并查集若只剩 1 个连通块，说明“不用权为 x 的边也能连通”，x 可行。

#include <cstdio>

const int MAXN = 1000001;
const int MAXV = 100001;
const int MAXT = 30000001;
int n, m, v;

int father[MAXN];
int siz[MAXN];
int rollback[MAXN][2];
int opsize = 0;

int head[MAXV << 2];
int nxt[MAXT];
int tox[MAXT];
int toy[MAXT];
int cnt = 0;

// 当前并查集的连通块个数
int part;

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

// 返回最小的可行 mex；-1 表示这个区间里没有可行答案
int dfs(int l, int r, int i) {
    int unionCnt = 0;
    for (int ei = head[i], fx, fy; ei > 0; ei = nxt[ei]) {
        fx = find(tox[ei]);
        fy = find(toy[ei]);
        if (fx != fy) {
            Union(fx, fy);
            part--;
            unionCnt++;
        }
    }
    int res = -1;
    if (l == r) {
        if (part == 1) {
            res = l;
        }
    } else {
        int mid = (l + r) >> 1;
        // 左区间一旦有答案就是全局最小，直接返回，不用再进右区间
        res = dfs(l, mid, i << 1);
        if (res == -1) {
            res = dfs(mid + 1, r, i << 1 | 1);
        }
    }
    for (int j = 1; j <= unionCnt; j++) {
        undo();
        part++;
    }
    return res;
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
    m = io.nextInt();
    v = MAXV;
    for (int i = 1; i <= n; i++) {
        father[i] = i;
        siz[i] = 1;
    }
    for (int i = 1, x, y, w; i <= m; i++) {
        x = io.nextInt();
        y = io.nextInt();
        w = io.nextInt();
        // 权为 w 的边，在“答案 != w”的时刻都还在图里
        if (w > 0) {
            add(0, w - 1, x, y, 0, v, 1);
        }
        add(w + 1, v, x, y, 0, v, 1);
    }
    part = n;
    io.writeInt(dfs(0, v, 1));
    io.putChar('\n');
    io.flush();
    return 0;
}