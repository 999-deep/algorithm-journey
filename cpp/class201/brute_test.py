"""class201 暴力对拍：用独立的朴素实现生成随机小数据 + 标准答案，和 LCT 版逐行比对。

每个题目都跑 Code0X_Yyy1.exe 和 Code0X_Yyy2.exe（java 版 / 作者 C++ 版），
两边都必须和暴力答案一致。用法：python brute_test.py
"""
import collections
import os
import random
import subprocess
import sys

D = os.path.dirname(os.path.abspath(__file__))


def run(exe, inp):
    p = subprocess.run([os.path.join(D, exe + ".exe")], input=inp,
                       capture_output=True, text=True)
    if p.returncode != 0:
        raise RuntimeError(exe + " 崩了: " + p.stderr)
    return p.stdout.replace("\r\n", "\n").strip()


def bfs_path(adj, a, b):
    """返回 a 到 b 的唯一路径（森林），不连通返回 None。"""
    par = {a: 0}
    dq = collections.deque([a])
    while dq:
        u = dq.popleft()
        if u == b:
            path = []
            while u:
                path.append(u)
                u = par[u]
            return path[::-1]
        for v in adj[u]:
            if v not in par:
                par[v] = u
                dq.append(v)
    return None


def connected(adj, a, b):
    if a == b:
        return True
    seen = {a}
    dq = collections.deque([a])
    while dq:
        u = dq.popleft()
        for v in adj[u]:
            if v == b:
                return True
            if v not in seen:
                seen.add(v)
                dq.append(v)
    return False


# ---------------- Code01 LCT：路径异或和 ----------------
def case_lct(rng):
    n = rng.randint(1, 6)
    w = [0] + [rng.randint(0, 15) for _ in range(n)]
    w0 = w[:]
    adj = [set() for _ in range(n + 1)]
    ops, exp = [], []
    for _ in range(rng.randint(1, 30)):
        t = rng.random()
        if t < 0.33:
            x, y = rng.randint(1, n), rng.randint(1, n)
            ops.append("1 %d %d" % (x, y))
            if x != y and not connected(adj, x, y):
                adj[x].add(y)
                adj[y].add(x)
        elif t < 0.55:
            es = [(u, v) for u in range(1, n + 1) for v in adj[u] if u < v]
            if es:
                u, v = rng.choice(es)
                ops.append("2 %d %d" % (u, v))
                adj[u].discard(v)
                adj[v].discard(u)
            else:
                ops.append("2 1 %d" % (1 if n == 1 else 2))
        elif t < 0.7:
            x, y = rng.randint(1, n), rng.randint(0, 15)
            ops.append("3 %d %d" % (x, y))
            w[x] = y
        else:
            x, y = rng.randint(1, n), rng.randint(1, n)
            path = bfs_path(adj, x, y)
            if path:
                ops.append("0 %d %d" % (x, y))
                r = 0
                for u in path:
                    r ^= w[u]
                exp.append(str(r))
    inp = "%d %d\n%s\n%s\n" % (n, len(ops), " ".join(map(str, w0[1:])), "\n".join(ops))
    return inp, "\n".join(exp)


# ---------------- Code02 动态树 LCA ----------------
def case_dynlca(rng):
    n = rng.randint(1, 6)
    par = [0] * (n + 1)

    def root(x):
        while par[x]:
            x = par[x]
        return x

    ops, exp = [], []
    for _ in range(rng.randint(1, 25)):
        t = rng.random()
        if t < 0.4:
            roots = [x for x in range(1, n + 1) if par[x] == 0]
            rng.shuffle(roots)
            done = False
            for x in roots:
                ys = [y for y in range(1, n + 1) if root(y) != x]
                if ys:
                    y = rng.choice(ys)
                    ops.append("link %d %d" % (x, y))
                    par[x] = y
                    done = True
                    break
            if not done:
                break
        elif t < 0.65:
            xs = [x for x in range(1, n + 1) if par[x] != 0]
            if xs:
                x = rng.choice(xs)
                ops.append("cut %d" % x)
                par[x] = 0
        else:
            x, y = rng.randint(1, n), rng.randint(1, n)
            if root(x) != root(y):
                continue
            ops.append("lca %d %d" % (x, y))
            a, b = x, y
            pa, pb = [], []

            def anc(v):
                r = []
                while v:
                    r.append(v)
                    v = par[v]
                return r
            A, B = anc(a), anc(b)
            exp.append(str(next(u for u in A if u in set(B))))
    inp = "%d %d\n%s\n" % (n, len(ops), "\n".join(ops))
    return inp, "\n".join(exp)


# ---------------- Code03 洞穴勘测：动态连通性 ----------------
def case_cave(rng):
    n = rng.randint(1, 6)
    adj = [set() for _ in range(n + 1)]
    ops, exp = [], []
    for _ in range(rng.randint(1, 30)):
        t = rng.random()
        if t < 0.4:
            cand = [(u, v) for u in range(1, n + 1) for v in range(u + 1, n + 1)
                    if not connected(adj, u, v)]
            if cand:
                u, v = rng.choice(cand)
                ops.append("Connect %d %d" % (u, v))
                adj[u].add(v)
                adj[v].add(u)
        elif t < 0.7:
            es = [(u, v) for u in range(1, n + 1) for v in adj[u] if u < v]
            if es:
                u, v = rng.choice(es)
                ops.append("Destroy %d %d" % (u, v))
                adj[u].discard(v)
                adj[v].discard(u)
        else:
            u, v = rng.randint(1, n), rng.randint(1, n)
            ops.append("Query %d %d" % (u, v))
            exp.append("Yes" if connected(adj, u, v) else "No")
    inp = "%d %d\n%s\n" % (n, len(ops), "\n".join(ops))
    return inp, "\n".join(exp)


# ---------------- Code04 部落冲突 ----------------
def case_conflict(rng):
    n = rng.randint(2, 7)
    tree = [set() for _ in range(n + 1)]
    for v in range(2, n + 1):
        u = rng.randint(1, v - 1)
        tree[u].add(v)
        tree[v].add(u)
    # 当前可通行的边
    open_adj = [set(s) for s in tree]
    wars = [None]  # 1 基
    ops, exp = [], []
    for _ in range(rng.randint(1, 25)):
        t = rng.random()
        if t < 0.4:
            cand = [(u, v) for u in range(1, n + 1) for v in open_adj[u] if u < v]
            if cand:
                u, v = rng.choice(cand)
                ops.append("C %d %d" % (u, v))
                open_adj[u].discard(v)
                open_adj[v].discard(u)
                wars.append([u, v])
        elif t < 0.65:
            alive = [i for i in range(1, len(wars)) if wars[i] is not None]
            if alive:
                i = rng.choice(alive)
                u, v = wars[i]
                wars[i] = None
                ops.append("U %d" % i)
                open_adj[u].add(v)
                open_adj[v].add(u)
        else:
            u, v = rng.randint(1, n), rng.randint(1, n)
            ops.append("Q %d %d" % (u, v))
            exp.append("Yes" if connected(open_adj, u, v) else "No")
    edges = []
    for u in range(1, n + 1):
        for v in tree[u]:
            if u < v:
                edges.append((u, v))
    inp = "%d %d\n%s\n%s\n" % (n, len(ops),
                               "\n".join("%d %d" % e for e in edges),
                               "\n".join(ops))
    return inp, "\n".join(exp)


# ---------------- Code05 群岛：路径点权和 ----------------
def case_otoci(rng):
    n = rng.randint(1, 6)
    w = [0] + [rng.randint(0, 20) for _ in range(n)]
    w0 = w[:]
    adj = [set() for _ in range(n + 1)]
    ops, exp = [], []
    for _ in range(rng.randint(1, 30)):
        t = rng.random()
        if t < 0.4:
            u, v = rng.randint(1, n), rng.randint(1, n)
            ops.append("bridge %d %d" % (u, v))
            if u != v and not connected(adj, u, v):
                exp.append("yes")
                adj[u].add(v)
                adj[v].add(u)
            else:
                exp.append("no")
        elif t < 0.65:
            u, y = rng.randint(1, n), rng.randint(0, 20)
            ops.append("penguins %d %d" % (u, y))
            w[u] = y
        else:
            u, v = rng.randint(1, n), rng.randint(1, n)
            ops.append("excursion %d %d" % (u, v))
            path = bfs_path(adj, u, v)
            exp.append("impossible" if path is None else str(sum(w[x] for x in path)))
    inp = "%d\n%s\n%d\n%s\n" % (n, " ".join(map(str, w0[1:])), len(ops), "\n".join(ops))
    return inp, "\n".join(exp)


# ---------------- Code06 弹飞绵羊 ----------------
def case_bounce(rng):
    n = rng.randint(1, 8)
    f = [0] + [rng.randint(1, n) for _ in range(n)]
    f0 = f[:]
    ops, exp = [], []

    def jumps(x):
        c = 0
        while x <= n:
            x += f[x]
            c += 1
        return c
    for _ in range(rng.randint(1, 25)):
        if rng.random() < 0.5:
            x = rng.randint(0, n - 1)
            ops.append("1 %d" % x)
            exp.append(str(jumps(x + 1)))
        else:
            x, y = rng.randint(0, n - 1), rng.randint(1, n)
            ops.append("2 %d %d" % (x, y))
            f[x + 1] = y
    inp = "%d\n%s\n%d\n%s\n" % (n, " ".join(map(str, f0[1:])), len(ops), "\n".join(ops))
    return inp, "\n".join(exp)


# ---------------- Code07 网络：每种颜色一张动态森林 ----------------
def case_network(rng):
    n = rng.randint(2, 6)
    C = rng.randint(1, 3)
    w = [0] + [rng.randint(1, 30) for _ in range(n)]
    w0 = w[:]
    color = {}                      # (min,max) -> c
    deg = [[0] * (n + 1) for _ in range(C)]

    def adj_of(c):
        adj = [set() for _ in range(n + 1)]
        for (a, b), cc in color.items():
            if cc == c:
                adj[a].add(b)
                adj[b].add(a)
        return adj

    def ok_edge(u, v, c):
        if deg[c][u] >= 2 or deg[c][v] >= 2:
            return 1
        if connected(adj_of(c), u, v):
            return 2
        return 4

    edges, ops = [], []
    for _ in range(rng.randint(0, 6)):
        u, v = rng.randint(1, n), rng.randint(1, n)
        if u == v or (min(u, v), max(u, v)) in color:
            continue
        c = rng.randrange(C)
        if ok_edge(u, v, c) == 4:
            color[(u, v) if u < v else (v, u)] = c
            deg[c][u] += 1
            deg[c][v] += 1
            edges.append((u, v, c))
    exp = []
    for _ in range(rng.randint(1, 25)):
        t = rng.random()
        if t < 0.25:
            x, y = rng.randint(1, n), rng.randint(1, 30)
            ops.append("0 %d %d" % (x, y))
            w[x] = y
        elif t < 0.65:
            if not color:
                continue
            (a, b), pc = rng.choice(list(color.items()))
            c = rng.randrange(C)
            ops.append("1 %d %d %d" % (a, b, c))
            if pc == c:
                exp.append("Success.")
            else:
                r = ok_edge(a, b, c)
                if r == 1:
                    exp.append("Error 1.")
                elif r == 2:
                    exp.append("Error 2.")
                else:
                    del color[(a, b)]
                    deg[pc][a] -= 1
                    deg[pc][b] -= 1
                    color[(a, b)] = c
                    deg[c][a] += 1
                    deg[c][b] += 1
                    exp.append("Success.")
        else:
            c, u, v = rng.randrange(C), rng.randint(1, n), rng.randint(1, n)
            ops.append("2 %d %d %d" % (c, u, v))
            path = bfs_path(adj_of(c), u, v)
            exp.append("-1" if path is None else str(max(w[x] for x in path)))
    inp = "%d %d %d %d\n%s\n%s\n%s\n" % (
        n, len(edges), C, len(ops),
        " ".join(map(str, w0[1:])),
        "\n".join("%d %d %d" % e for e in edges),
        "\n".join(ops))
    return inp, "\n".join(exp)


CASES = [
    ("Code01_LCT", case_lct, ["Code01_LCT1", "Code01_LCT2"]),
    ("Code02_DynamicLCA", case_dynlca, ["Code02_DynamicLCA1", "Code02_DynamicLCA2"]),
    ("Code03_CaveSurvey", case_cave, ["Code03_CaveSurvey1", "Code03_CaveSurvey2"]),
    ("Code04_Conflict", case_conflict, ["Code04_Conflict1", "Code04_Conflict2"]),
    ("Code05_OTOCI", case_otoci, ["Code05_OTOCI1", "Code05_OTOCI2"]),
    ("Code06_Bounce", case_bounce, ["Code06_Bounce1", "Code06_Bounce2"]),
    ("Code07_Network", case_network, ["Code07_Network1", "Code07_Network2"]),
]

ROUNDS = int(sys.argv[1]) if len(sys.argv) > 1 else 120


def main():
    rng = random.Random(20260101)
    bad = 0
    for name, gen, exes in CASES:
        for k in range(ROUNDS):
            inp, exp = gen(rng)
            exp = exp.strip()
            for exe in exes:
                got = run(exe, inp)
                if got != exp:
                    bad += 1
                    print("[FAIL] %s 第 %d 组" % (exe, k))
                    print("--- input ---\n" + inp)
                    print("--- 期望 ---\n" + exp)
                    print("--- 实际 ---\n" + got)
                    if bad >= 3:
                        return 1
        print("[ok] %s  %d 组" % (name, ROUNDS))
    print("all pass" if bad == 0 else "failed")
    return 0 if bad == 0 else 1


sys.exit(main())