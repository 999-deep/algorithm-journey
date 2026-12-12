// class166 大数据生成器：生成接近题目上限的随机输入，用于测时和稳定性
// 用法：biggen.exe <pid> <seed> <outfile>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <functional>
#include <random>
#include <set>
#include <string>
#include <vector>

using namespace std;

static mt19937 rng;

static FILE* F;

static void gen1() {
    // LUOGU P121 / LOJ #121：n <= 5000, m <= 500000
    int n = 5000, m = 500000;
    fprintf(F, "%d %d\n", n, m);
    vector<pair<int, int>> alive;
    set<pair<int, int>> in;
    char buf[64];
    for (int i = 0; i < m; i++) {
        unsigned r = rng() % 100;
        if (r < 45 && (int)alive.size() < 2000000) {
            int x = 1 + (int)(rng() % n), y = 1 + (int)(rng() % n);
            if (x == y) {
                i--;
                continue;
            }
            if (x > y) {
                swap(x, y);
            }
            if (in.count({x, y})) {
                i--;
                continue;
            }
            in.insert({x, y});
            alive.push_back({x, y});
            sprintf(buf, "0 %d %d\n", x, y);
        } else if (r < 70 && !alive.empty()) {
            int k = (int)(rng() % alive.size());
            auto e = alive[k];
            alive[k] = alive.back();
            alive.pop_back();
            in.erase(e);
            sprintf(buf, "1 %d %d\n", e.first, e.second);
        } else {
            int x = 1 + (int)(rng() % n), y = 1 + (int)(rng() % n);
            sprintf(buf, "2 %d %d\n", x, y);
        }
        fputs(buf, F);
    }
}

static void gen2() {
    // LUOGU P5787：n <= 1e5, m <= 2e5, k <= 1e5
    int n = 100000, m = 200000, k = 100000;
    fprintf(F, "%d %d %d\n", n, m, k);
    for (int i = 0; i < m; i++) {
        int x = 1 + (int)(rng() % n), y = 1 + (int)(rng() % n);
        while (x == y) {
            y = 1 + (int)(rng() % n);
        }
        int l = (int)(rng() % (k - 1));
        int r = l + 1 + (int)(rng() % (k - l));
        fprintf(F, "%d %d %d %d\n", x, y, l, r);
    }
}

static void gen3() {
    // LUOGU P5631：n <= 1e5, 一棵树
    int n = 100000;
    fprintf(F, "%d %d\n", n, n - 1);
    for (int i = 2; i <= n; i++) {
        int p = 1 + (int)(rng() % (i - 1));
        int w = (int)(rng() % n);
        fprintf(F, "%d %d %d\n", p, i, w);
    }
}

static void gen4() {
    // Codeforces 1681F：n <= 5e5
    int n = 500000;
    fprintf(F, "%d\n", n);
    for (int i = 2; i <= n; i++) {
        int p = 1 + (int)(rng() % (i - 1));
        int c = 1 + (int)(rng() % n);
        fprintf(F, "%d %d %d\n", p, i, c);
    }
}

static void gen5() {
    // LUOGU P4219：n, q <= 1e5，A 保证是森林、Q 针对已有边
    int n = 100000, q = 100000;
    vector<int> f(n + 1);
    for (int i = 1; i <= n; i++) {
        f[i] = i;
    }
    function<int(int)> find = [&](int x) {
        while (f[x] != x) {
            f[x] = f[f[x]];
            x = f[x];
        }
        return x;
    };
    vector<pair<int, int>> edges;
    vector<string> lines;
    for (int i = 0; i < q; i++) {
        bool canAdd = (int)edges.size() < n - 1;
        if (canAdd && (edges.empty() || rng() % 2 == 0)) {
            int x = 0, y = 0;
            for (int t = 0; t < 20; t++) {
                x = 1 + (int)(rng() % n);
                y = 1 + (int)(rng() % n);
                if (x != y && find(x) != find(y)) {
                    break;
                }
            }
            if (x != y && find(x) != find(y)) {
                f[find(x)] = find(y);
                edges.push_back({x, y});
                lines.push_back("A " + to_string(x) + " " + to_string(y));
                continue;
            }
        }
        if (edges.empty()) {
            lines.push_back("A 1 2");
            edges.push_back({1, 2});
            f[find(1)] = find(2);
        } else {
            auto e = edges[rng() % edges.size()];
            lines.push_back("Q " + to_string(e.first) + " " + to_string(e.second));
        }
    }
    fprintf(F, "%d %d\n", n, q);
    for (auto& s : lines) {
        fputs(s.c_str(), F);
        fputc('\n', F);
    }
}

static void gen6() {
    // LUOGU P5227：n <= 1e5, m <= 2e5, k <= 1e5, 每次删不超过 4 条
    int n = 100000, m = 200000, k = 100000;
    fprintf(F, "%d %d\n", n, m);
    for (int i = 1; i <= m; i++) {
        int x = 1 + (int)(rng() % n), y = 1 + (int)(rng() % n);
        while (x == y) {
            y = 1 + (int)(rng() % n);
        }
        fprintf(F, "%d %d\n", x, y);
    }
    fprintf(F, "%d\n", k);
    for (int i = 1; i <= k; i++) {
        int c = 1 + (int)(rng() % 4);
        set<int> pick;
        while ((int)pick.size() < c) {
            pick.insert(1 + (int)(rng() % m));
        }
        fputc('0' + c, F);
        for (int e : pick) {
            fprintf(F, " %d", e);
        }
        fputc('\n', F);
    }
}

static void gen7() {
    // Codeforces 576E：n, m, q <= 5e5, k <= 50
    int n = 500000, m = 500000, k = 50, q = 500000;
    fprintf(F, "%d %d %d %d\n", n, m, k, q);
    for (int i = 1; i <= m; i++) {
        int x = 1 + (int)(rng() % n), y = 1 + (int)(rng() % n);
        while (x == y) {
            y = 1 + (int)(rng() % n);
        }
        fprintf(F, "%d %d\n", x, y);
    }
    for (int i = 0; i < q; i++) {
        fprintf(F, "%d %d\n", 1 + (int)(rng() % m), 1 + (int)(rng() % k));
    }
}

int main(int argc, char** argv) {
    if (argc < 4) {
        return 1;
    }
    int pid = atoi(argv[1]);
    rng.seed((unsigned)atoi(argv[2]));
    F = fopen(argv[3], "w");
    if (!F) {
        return 1;
    }
    switch (pid) {
    case 1: gen1(); break;
    case 2: gen2(); break;
    case 3: gen3(); break;
    case 4: gen4(); break;
    case 5: gen5(); break;
    case 6: gen6(); break;
    default: gen7(); break;
    }
    fclose(F);
    return 0;
}