// 大融合，C++17 移植自 Java 版
// 一共有n个点，一共有q条操作，每条操作是如下两种类型中的一种
// 操作 A x y : 点x和点y之间连一条边，保证之前x和y是不联通的
// 操作 Q x y : 打印点x和点y之间这条边的负载，保证x和y之间有一条边
// 边负载定义为，这条边两侧端点各自连通区的大小乘积
// 1 <= n、q <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P4219
//
// 与 Java 版唯一的差别是命名：union -> Union，next -> nxt，
// 以及 Comparator 换成 struct Event + 比较函数。
// 关键点：对同一对端点(x, y)的所有操作按时间排序后，把“这条边不在图里”的时间段
// 挂到时间轴线段树上（恰好跳过每个 Q 的时刻），于是 dfs 到叶子 l 时
// 并查集里没有这条边，siz[find(u)] * siz[find(v)] 就是这条边两侧的大小乘积。

#include <cstdio>
#include <algorithm>

struct Event {
    int x, y, t;
};

bool EventCmp(const Event& a, const Event& b) {
    if (a.x != b.x) {
        return a.x < b.x;
    } else if (a.y != b.y) {
        return a.y < b.y;
    } else {
        return a.t < b.t;
    }
}

const int MAXN = 100001;
const int MAXT = 3000001;
int n, q;

int op[MAXN];
int u[MAXN];
int v[MAXN];

Event event[MAXN];

int father[MAXN];
int siz[MAXN];
int rollback[MAXN][2];
int opsize = 0;

int head[MAXN << 2];
int nxt[MAXT];
int tox[MAXT];
int toy[MAXT];
int cnt = 0;

long long ans[MAXN];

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
    for (int ei = head[i]; ei > 0; ei = nxt[ei]) {
        Union(tox[ei], toy[ei]);
        unionCnt++;
    }
    if (l == r) {
        if (op[l] == 2) {
            ans[l] = (long long) siz[find(u[l])] * siz[find(v[l])];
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
    for (int i = 1; i <= n; i++) {
        father[i] = i;
        siz[i] = 1;
    }
    for (int i = 1; i <= q; i++) {
        event[i].x = u[i];
        event[i].y = v[i];
        event[i].t = i;
    }
    std::sort(event + 1, event + q + 1, EventCmp);
    for (int l = 1, r = 1; l <= q; l = ++r) {
        int x = event[l].x, y = event[l].y, t = event[l].t;
        while (r + 1 <= q && event[r + 1].x == x && event[r + 1].y == y) {
            r++;
        }
        for (int i = l + 1; i <= r; i++) {
            add(t, event[i].t - 1, x, y, 1, q, 1);
            t = event[i].t + 1;
        }
        if (t <= q) {
            add(t, q, x, y, 1, q, 1);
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

    // 对应 Java 的 nextChar：跳过空白后返回这个 token 的最后一个非空白字符
    char nextChar() {
        int b;
        do {
            b = readByte();
        } while (b != -1 && b <= ' ');
        char res = '\0';
        while (b > ' ') {
            res = (char) b;
            b = readByte();
        }
        return res;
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
    q = io.nextInt();
    for (int i = 1, x, y; i <= q; i++) {
        char t = io.nextChar();
        x = io.nextInt();
        y = io.nextInt();
        op[i] = (t == 'A') ? 1 : 2;
        u[i] = std::min(x, y);
        v[i] = std::max(x, y);
    }
    prepare();
    dfs(1, q, 1);
    for (int i = 1; i <= q; i++) {
        if (op[i] == 2) {
            io.writeLong(ans[i]);
            io.putChar('\n');
        }
    }
    io.flush();
    return 0;
}