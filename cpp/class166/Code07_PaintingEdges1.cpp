// 给边涂色，C++17 移植自 Java 版
// 一共有n个点，给定m条无向边，一开始每条边无颜色，一共有k种颜色
// 合法状态的定义为，仅保留染成k种颜色中的任何一种颜色的边，图都是一张二分图
// 一共有q条操作，每条操作格式如下
// 操作 e c : 第e条边，现在要涂成c颜色
//           如果执行此操作之后，整张图还是合法状态，那么执行并打印"YES"
//           如果执行此操作之后，整张图不再是合法状态，那么不执行并打印"NO"
// 1 <= n、m、q <= 5 * 10^5    1 <= k <= 50
// 测试链接 : https://www.luogu.com.cn/problem/CF576E
// 测试链接 : https://codeforces.com/problemset/problem/576/E
//
// 与 Java 版唯一的差别是命名：union -> Union，next -> nxt。
// 这是“线段树分治 + 决策回滚”里最反直觉的一题：
// 每个颜色一套可撤销并查集（拆点判二分图），时间轴是操作序列。
// 关键在 qid 的用法：区间 [i+1, post] 记的是操作 i，dfs 时才去读 c[qid]，
// 于是叶子 i 若被拒绝、把 c[i] 改回 lastColor[e]，后面那段区间读到的
// 就是“这条边真实保留的颜色”，不需要重跑一遍分治。

#include <cstdio>

const int MAXN = 500001;
const int MAXK = 51;
const int MAXT = 10000001;
int n, m, k, q;

int u[MAXN];
int v[MAXN];

int e[MAXN];
int c[MAXN];
int post[MAXN];

int father[MAXK][MAXN << 1];
int siz[MAXK][MAXN << 1];
int rollback[MAXN << 1][3];
int opsize = 0;

// 时间轴线段树的区间上的任务列表，qid 指向“哪条操作给的这段颜色”
int head[MAXN << 2];
int nxt[MAXT];
int qid[MAXT];
int cnt = 0;

// lastColor[i] : 第i号边上次成功涂上的颜色
int lastColor[MAXN];

bool ans[MAXN];

void addEdge(int i, int qi) {
    nxt[++cnt] = head[i];
    qid[cnt] = qi;
    head[i] = cnt;
}

int find(int color, int i) {
    while (i != father[color][i]) {
        i = father[color][i];
    }
    return i;
}

void Union(int color, int x, int y) {
    int fx = find(color, x);
    int fy = find(color, y);
    if (siz[color][fx] < siz[color][fy]) {
        int tmp = fx;
        fx = fy;
        fy = tmp;
    }
    father[color][fy] = fx;
    siz[color][fx] += siz[color][fy];
    rollback[++opsize][0] = color;
    rollback[opsize][1] = fx;
    rollback[opsize][2] = fy;
}

void undo() {
    int color = rollback[opsize][0];
    int fx = rollback[opsize][1];
    int fy = rollback[opsize--][2];
    father[color][fy] = fy;
    siz[color][fx] -= siz[color][fy];
}

void add(int jobl, int jobr, int jobq, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        addEdge(i, jobq);
    } else {
        int mid = (l + r) >> 1;
        if (jobl <= mid) {
            add(jobl, jobr, jobq, l, mid, i << 1);
        }
        if (jobr > mid) {
            add(jobl, jobr, jobq, mid + 1, r, i << 1 | 1);
        }
    }
}

void dfs(int l, int r, int i) {
    int unionCnt = 0;
    for (int ei = head[i]; ei > 0; ei = nxt[ei]) {
        int color = c[qid[ei]];
        int x = u[e[qid[ei]]];
        int y = v[e[qid[ei]]];
        int xn = x + n;
        int yn = y + n;
        int fx = find(color, x);
        int fy = find(color, y);
        int fxn = find(color, xn);
        int fyn = find(color, yn);
        if (fx != fyn) {
            Union(color, fx, fyn);
            unionCnt++;
        }
        if (fy != fxn) {
            Union(color, fy, fxn);
            unionCnt++;
        }
    }
    if (l == r) {
        if (find(c[l], u[e[l]]) == find(c[l], v[e[l]])) {
            ans[l] = false;
            // 拒绝本次涂色：颜色回滚成这条边之前真实保留的颜色
            c[l] = lastColor[e[l]];
        } else {
            ans[l] = true;
            lastColor[e[l]] = c[l];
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

void prepare() {
    for (int color = 1; color <= k; color++) {
        for (int i = 1; i <= n; i++) {
            father[color][i] = i;
            father[color][i + n] = i + n;
            siz[color][i] = 1;
            siz[color][i + n] = 1;
        }
    }
    for (int i = 1; i <= m; i++) {
        post[i] = q;
    }
    for (int i = q; i >= 1; i--) {
        if (i + 1 <= post[e[i]]) {
            add(i + 1, post[e[i]], i, 1, q, 1);
        }
        post[e[i]] = i;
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
    m = io.nextInt();
    k = io.nextInt();
    q = io.nextInt();
    for (int i = 1; i <= m; i++) {
        u[i] = io.nextInt();
        v[i] = io.nextInt();
    }
    for (int i = 1; i <= q; i++) {
        e[i] = io.nextInt();
        c[i] = io.nextInt();
    }
    prepare();
    dfs(1, q, 1);
    for (int i = 1; i <= q; i++) {
        if (ans[i]) {
            io.writeStr("YES\n");
        } else {
            io.writeStr("NO\n");
        }
    }
    io.flush();
    return 0;
}