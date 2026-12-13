// 生成第 180 集 6 道题的随机小数据（输入格式与题目一致），供 tests-v2.ps1 对拍使用
//   用法：gen.exe <题目编号 1..6> <随机种子> <点数 n>
#include <bits/stdc++.h>
using namespace std;

static mt19937 rng;

static int rndInt(int lo, int hi) {
    uniform_int_distribution<int> d(lo, hi);
    return d(rng);
}

int main(int argc, char **argv) {
    if (argc < 4) {
        fprintf(stderr, "usage: gen <prob 1..6> <seed> <n>\n");
        return 1;
    }
    int prob = atoi(argv[1]);
    rng.seed((unsigned) atoi(argv[2]));
    int n = atoi(argv[3]);
    if (n < 2) n = 2;

    // 先造 parent < child 的树，再整体随机重编号
    vector<array<int, 3>> es;
    for (int v = 2; v <= n; v++) {
        int p = (rndInt(0, 2) == 0) ? (v - 1) : rndInt(1, v - 1);
        es.push_back({p, v, rndInt(1, 10)});
    }
    vector<int> perm(n + 1);
    for (int i = 1; i <= n; i++) perm[i] = i;
    shuffle(perm.begin() + 1, perm.end(), rng);
    for (auto &e : es) {
        e[0] = perm[e[0]];
        e[1] = perm[e[1]];
    }

    // 题目 6 的操作序列，其余题目共用查询
    int qn = rndInt(1, 5);

    if (prob == 6) {
        int m = rndInt(1, 8);
        printf("%d %d\n", n, m);
        for (auto &e : es) printf("%d %d %d\n", e[0], e[1], e[2]);
        for (int i = 0; i < m; i++) printf("%d ", rndInt(1, n));
        printf("\n");
        return 0;
    }

    printf("%d\n", n);
    for (auto &e : es) {
        if (prob == 3) printf("%d %d %d\n", e[0], e[1], e[2]);
        else printf("%d %d\n", e[0], e[1]);
    }
    printf("%d\n", qn);
    for (int t = 0; t < qn; t++) {
        if (prob == 5) {
            int k = rndInt(1, min(4, n));
            // k 个病毒：起点随机、速度随机；同一查询内起点不重复（避免参考实现的覆盖行为）
            vector<int> starts;
            for (int i = 1; i <= n; i++) starts.push_back(i);
            shuffle(starts.begin(), starts.end(), rng);
            int m = rndInt(1, n);
            printf("%d %d\n", k, m);
            for (int i = 0; i < k; i++) printf("%d %d\n", starts[i], rndInt(1, 10));
            for (int i = 0; i < m; i++) printf("%d ", rndInt(1, n));
            printf("\n");
        } else {
            int k = rndInt(1, min(5, n));
            vector<int> all;
            for (int i = 1; i <= n; i++) all.push_back(i);
            shuffle(all.begin(), all.end(), rng);
            all.resize(k);
            if (prob == 1) {
                // 王国和城市：重要点保证两两不构成祖先关系比较难造，随机就好
            }
            if (prob == 3) {
                // 消耗战：重要点不能包含 1 号点
                vector<int> f;
                for (int x : all) if (x != 1) f.push_back(x);
                if (f.empty()) f.push_back(2);
                all = f;
                k = (int) all.size();
            }
            printf("%d\n", k);
            for (int x : all) printf("%d ", x);
            printf("\n");
        }
    }
    return 0;
}
