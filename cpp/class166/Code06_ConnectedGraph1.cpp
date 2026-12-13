// 连通图，C++17 移植自 Java 版
// 一共有n个点，给定m条边，所有点一开始就连通在一起了
// 一共有k条操作，每条操作格式如下
// 操作 c ... : 操作涉及c条边，这些边的编号 ... 一共c个
//              假设删掉这些边，打印整张图是否联通
// 每条操作都是独立的，相互之间没有任何关系
// 1 <= n、k <= 10^5
// 1 <= m <= 2 * 10^5
// 1 <= c <= 4
// 测试链接 : https://www.luogu.com.cn/problem/P5227
//
// 与 Java 版唯一的差别是命名：union -> Union，next -> nxt。
// 思路：时间轴是 k 条操作。一条边被删掉的那些时刻正是它“不在图里”的时刻，
// 于是把每条边的“存在区间”挂上线段树；dfs 到叶子时并查集若已合成 1 块，
// 说明这一条操作里剩下的边仍然连通，整段区间可以一起打 true。

#include <cstdio>
#include <algorithm>

struct Event {
    int ei, t;
};

bool EventCmp(const Event& a, const Event& b) {
    if (a.ei != b.ei) {
        return a.ei < b.ei;
    } else {
        return a.t < b.t;
    }
}

const int MAXN = 100001;
const int MAXM = 200001;
const int MAXE = 400001;
const int MAXT = 10000001;

int n, m, k;

int u[MAXM];
int v[MAXM];

Event event[MAXE];
int ecnt = 0;
bool vis[MAXM];

int father[MAXN];
int siz[MAXN];
int rollback[MAXN][2];
int opsize = 0;

int head[MAXN << 2];
int nxt[MAXT];
int tox[MAXT];
int toy[MAXT];
int cnt = 0;

bool ans[MAXN];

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
    bool check = false;
    int unionCnt = 0;
    for (int ei = head[i]; ei > 0; ei = nxt[ei]) {
        int x = tox[ei], y = toy[ei], fx = find(x), fy = find(y);
        if (fx != fy) {
            Union(fx, fy);
            unionCnt++;
        }
        if (siz[find(fx)] == n) {
            check = true;
            break;
        }
    }
    if (check) {
        for (int j = l; j <= r; j++) {
            ans[j] = true;
        }
    } else {
        if (l == r) {
            ans[l] = false;
        } else {
            int mid = (l + r) >> 1;
            dfs(l, mid, i << 1);
            dfs(mid + 1, r, i << 1 | 1);
        }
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
    std::sort(event + 1, event + ecnt + 1, EventCmp);
    for (int l = 1, r = 1, eid; l <= ecnt; l = ++r) {
        eid = event[l].ei;
        vis[eid] = true;
        while (r + 1 <= ecnt && event[r + 1].ei == eid) {
            r++;
        }
        int t = 1;
        for (int i = l; i <= r; i++) {
            if (t <= event[i].t - 1) {
                add(t, event[i].t - 1, u[eid], v[eid], 1, k, 1);
            }
            t = event[i].t + 1;
        }
        if (t <= k) {
            add(t, k, u[eid], v[eid], 1, k, 1);
        }
    }
    for (int i = 1; i <= m; i++) {
        if (!vis[i]) {
            add(1, k, u[i], v[i], 1, k, 1);
        }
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
    for (int i = 1; i <= m; i++) {
        u[i] = io.nextInt();
        v[i] = io.nextInt();
    }
    k = io.nextInt();
    for (int i = 1, c; i <= k; i++) {
        c = io.nextInt();
        for (int j = 1; j <= c; j++) {
            event[++ecnt].ei = io.nextInt();
            event[ecnt].t = i;
        }
    }
    prepare();
    dfs(1, k, 1);
    for (int i = 1; i <= k; i++) {
        if (ans[i]) {
            io.writeStr("Connected\n");
        } else {
            io.writeStr("Disconnected\n");
        }
    }
    io.flush();
    return 0;
}