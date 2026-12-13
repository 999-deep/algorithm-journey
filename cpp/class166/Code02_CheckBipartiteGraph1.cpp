// 判断二分图，C++17 移植自 Java 版
// 一共有n个节点，时刻的范围0~k，一共有m条操作，每条操作含义如下
// 操作 x y l r : 点x到点y之间连一条边，该边在l时刻出现，在r时刻消失
// 分别打印1时刻以内、2时刻以内..k时刻以内，图是不是二分图
// 注意i时刻以内是0~i-1时间段的意思
// 1 <= n、k <= 10^5    1 <= m <= 2 * 10^5
// 1 <= x、y <= n       0 <= l、r <= k
// 测试链接 : https://www.luogu.com.cn/problem/P5787
//
// 与 Java 版唯一的差别是命名：union -> Union，next -> nxt。

#include <cstdio>

const int MAXN = 100001;
const int MAXT = 3000001;
int n, m, k;

// 拆点：点i 与 i+n 是两个颜色类，用可撤销并查集维护“必须异色”
int father[MAXN << 1];
int siz[MAXN << 1];
int rollback[MAXN << 1][2];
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
        int mid = (l + r) / 2;
        if (jobl <= mid) {
            add(jobl, jobr, jobx, joby, l, mid, i << 1);
        }
        if (jobr > mid) {
            add(jobl, jobr, jobx, joby, mid + 1, r, i << 1 | 1);
        }
    }
}

void dfs(int l, int r, int i) {
    bool check = true;
    int unionCnt = 0;
    for (int ei = head[i]; ei > 0; ei = nxt[ei]) {
        int x = tox[ei], y = toy[ei], fx = find(x), fy = find(y);
        if (fx == fy) {
            check = false;
            break;
        } else {
            Union(x, y + n);
            Union(y, x + n);
            unionCnt += 2;
        }
    }
    if (check) {
        if (l == r) {
            ans[l] = true;
        } else {
            int mid = (l + r) / 2;
            dfs(l, mid, i << 1);
            dfs(mid + 1, r, i << 1 | 1);
        }
    } else {
        for (int j = l; j <= r; j++) {
            ans[j] = false;
        }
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
    m = io.nextInt();
    k = io.nextInt();
    for (int i = 1; i <= n * 2; i++) {
        father[i] = i;
        siz[i] = 1;
    }
    for (int i = 1, x, y, l, r; i <= m; i++) {
        x = io.nextInt();
        y = io.nextInt();
        l = io.nextInt();
        r = io.nextInt();
        add(l + 1, r, x, y, 1, k, 1);
    }
    dfs(1, k, 1);
    for (int i = 1; i <= k; i++) {
        if (ans[i]) {
            io.writeStr("Yes\n");
        } else {
            io.writeStr("No\n");
        }
    }
    io.flush();
    return 0;
}