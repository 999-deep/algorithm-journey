# -*- coding: utf-8 -*-
"""class163 进程级差分测试：把每个 .cpp 编出的 exe 当黑盒，喂随机小数据，
和 Python 暴力对拍；再喂极限大数据，检查「同题不同版本输出必须一致」+ 耗时不崩。

用法：python bin/check.py
"""
import os
import random
import subprocess
import sys
import time
from collections import Counter

try:
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
except Exception:
    pass

HERE = os.path.dirname(os.path.abspath(__file__))

VERSIONS = {
    1: ["Code01_DsuOnTree1", "Code01_DsuOnTree2", "Code01_DsuOnTree3"],
    2: ["Code02_ColorBanlance1", "Code02_ColorBanlance2", "Code02_ColorBanlance3"],
    3: ["Code03_LomsatGelral1", "Code03_LomsatGelral2"],
    4: ["Code04_DifferntName1", "Code04_DifferntName2"],
    5: ["Code05_BloodCousins1", "Code05_BloodCousins2"],
    6: ["Code06_RearrangePalindrome1", "Code06_RearrangePalindrome2"],
    7: ["Code07_Forest1", "Code07_Forest2"],
}

report = []
stats = {"cases": 0, "checks": 0, "fail": 0}


def run(exe, text, timeout=120):
    t0 = time.perf_counter()
    p = subprocess.run([os.path.join(HERE, exe + ".exe")], input=text.encode(),
                       stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=timeout)
    return p.returncode, p.stdout.decode(errors="replace"), p.stderr.decode(errors="replace"), time.perf_counter() - t0


def note(msg):
    print(msg)
    report.append(msg)


def fail(msg):
    stats["fail"] += 1
    note("  [FAIL] " + msg)


# ---------------- 各题造数据 + 暴力 ----------------

def gen1(rng, n):
    """n 点树 + 每点颜色 + m 个询问，返回 (输入, 期望输出列表)"""
    father = [0] * (n + 1)
    for i in range(2, n + 1):
        father[i] = rng.randint(1, i - 1)
    colors = [0] + [rng.randint(1, 4) for _ in range(n)]
    ch = [[] for _ in range(n + 1)]
    for i in range(2, n + 1):
        ch[father[i]].append(i)
    qs = [rng.randint(1, n) for _ in range(rng.randint(1, 8))]
    lines = [str(n)]
    for i in range(2, n + 1):
        lines.append("%d %d" % (father[i], i))
    lines.append(" ".join(str(colors[i]) for i in range(1, n + 1)))
    lines.append(str(len(qs)))
    lines.extend(str(x) for x in qs)

    setb = [None] * (n + 1)
    for u in range(n, 0, -1):
        s = {colors[u]}
        for v in ch[u]:
            s |= setb[v]
        setb[u] = s
    exp = [str(len(setb[x])) for x in qs]
    return "\n".join(lines) + "\n", exp


def gen2(rng, n):
    father = [0] * (n + 1)
    for i in range(2, n + 1):
        father[i] = rng.randint(1, i - 1)
    colors = [0] + [rng.randint(1, 4) for _ in range(n)]
    ch = [[] for _ in range(n + 1)]
    for i in range(2, n + 1):
        ch[father[i]].append(i)
    lines = [str(n)]
    for i in range(1, n + 1):
        lines.append("%d %d" % (colors[i], father[i]))

    cnt = [None] * (n + 1)
    ans = 0
    for u in range(n, 0, -1):
        c = Counter({colors[u]: 1})
        for v in ch[u]:
            c += cnt[v]
        cnt[u] = c
        vals = set(c.values())
        if len(vals) == 1:
            ans += 1
    return "\n".join(lines) + "\n", [str(ans)]


def gen3(rng, n):
    father = [0] * (n + 1)
    for i in range(2, n + 1):
        father[i] = rng.randint(1, i - 1)
    colors = [0] + [rng.randint(1, 5) for _ in range(n)]
    ch = [[] for _ in range(n + 1)]
    for i in range(2, n + 1):
        ch[father[i]].append(i)
    lines = [str(n), " ".join(str(colors[i]) for i in range(1, n + 1))]
    for i in range(2, n + 1):
        lines.append("%d %d" % (father[i], i))

    cnt = [None] * (n + 1)
    ans = [0] * (n + 1)
    for u in range(n, 0, -1):
        c = Counter({colors[u]: 1})
        for v in ch[u]:
            c += cnt[v]
        cnt[u] = c
        mx = max(c.values())
        ans[u] = sum(col for col, k in c.items() if k == mx)
    exp = [str(ans[i]) for i in range(1, n + 1)]
    return "\n".join(lines) + "\n", exp


def gen4(rng, n):
    """森林：father[i] in [0, i-1]，0 表示根"""
    father = [0] * (n + 1)
    for i in range(1, n + 1):
        father[i] = rng.choice([0] + list(range(1, i)))
    names = [""] + ["n%d" % rng.randint(1, 3) for _ in range(n)]
    ch = [[] for _ in range(n + 1)]
    roots = []
    for i in range(1, n + 1):
        if father[i] == 0:
            roots.append(i)
        else:
            ch[father[i]].append(i)
    dep = [0] * (n + 1)
    stack = list(roots)
    for r in roots:
        dep[r] = 1
    while stack:
        u = stack.pop()
        for v in ch[u]:
            dep[v] = dep[u] + 1
            stack.append(v)
    qs = [(rng.randint(1, n), rng.randint(0, 3)) for _ in range(rng.randint(1, 6))]
    lines = [str(n)]
    for i in range(1, n + 1):
        lines.append("%s %d" % (names[i], father[i]))
    lines.append(str(len(qs)))
    for x, k in qs:
        lines.append("%d %d" % (x, k))

    # 每个节点：深度 -> 名字集合
    tab = [None] * (n + 1)
    for u in range(n, 0, -1):
        d = {dep[u]: {names[u]}}
        for v in ch[u]:
            for dd, s in tab[v].items():
                if dd in d:
                    d[dd] |= s
                else:
                    d[dd] = set(s)
        tab[u] = d
    exp = []
    for x, k in qs:
        exp.append(str(len(tab[x].get(dep[x] + k, set()))))
    return "\n".join(lines) + "\n", exp


def gen5(rng, n):
    father = [0] * (n + 1)
    for i in range(1, n + 1):
        father[i] = rng.choice([0] + list(range(1, i)))
    ch = [[] for _ in range(n + 1)]
    roots = []
    for i in range(1, n + 1):
        if father[i] == 0:
            roots.append(i)
        else:
            ch[father[i]].append(i)
    dep = [0] * (n + 1)
    stack = list(roots)
    for r in roots:
        dep[r] = 1
    while stack:
        u = stack.pop()
        for v in ch[u]:
            dep[v] = dep[u] + 1
            stack.append(v)
    qs = [(rng.randint(1, n), rng.randint(1, 3)) for _ in range(rng.randint(1, 6))]
    lines = [str(n)]
    lines.extend(str(father[i]) for i in range(1, n + 1))
    lines.append(str(len(qs)))
    for v, p in qs:
        lines.append("%d %d" % (v, p))

    # 每个节点：深度 -> 子树里该深度的节点数
    tab = [None] * (n + 1)
    for u in range(n, 0, -1):
        d = {dep[u]: 1}
        for w in ch[u]:
            for dd, c in tab[w].items():
                d[dd] = d.get(dd, 0) + c
        tab[u] = d
    exp = []
    for v, p in qs:
        a = v
        for _ in range(p):
            a = father[a]
            if a == 0:
                break
        if a == 0:
            exp.append("0")
        else:
            exp.append(str(tab[a].get(dep[a] + p, 0) - 1))
    return "\n".join(lines) + "\n", exp


def gen6(rng, n):
    father = [0] * (n + 1)
    ch = [[] for _ in range(n + 1)]
    for i in range(2, n + 1):
        father[i] = rng.randint(1, i - 1)
        ch[father[i]].append(i)
    w = [0] * (n + 1)
    for i in range(2, n + 1):
        w[i] = rng.randint(0, 3)
    lines = [str(n)]
    for i in range(2, n + 1):
        lines.append("%d %s" % (father[i], chr(ord('a') + w[i])))

    dep = [0] * (n + 1)
    eor = [0] * (n + 1)
    dep[1] = 1
    order = [1]
    for u in order:
        for v in ch[u]:
            dep[v] = dep[u] + 1
            eor[v] = eor[u] ^ (1 << w[v])
            order.append(v)

    def lca(a, b):
        while dep[a] > dep[b]:
            a = father[a]
        while dep[b] > dep[a]:
            b = father[b]
        while a != b:
            a = father[a]
            b = father[b]
        return a

    nodes = [None] * (n + 1)
    ans = [0] * (n + 1)
    for u in range(n, 0, -1):
        cur = [u]
        for v in ch[u]:
            cur.extend(nodes[v])
        nodes[u] = cur
        best = 0
        for i in range(len(cur)):
            for j in range(i, len(cur)):
                a, b = cur[i], cur[j]
                if bin(eor[a] ^ eor[b]).count("1") <= 1:
                    best = max(best, dep[a] + dep[b] - 2 * dep[lca(a, b)])
        ans[u] = best
    exp = [str(ans[i]) for i in range(1, n + 1)]
    return "\n".join(lines) + "\n", exp


def gen7(rng, n):
    """返回 (输入, 期望输出)，内部就按强制在线的规则算出上一问答案再异或"""
    w = [0] + [rng.randint(0, 8) for _ in range(n)]
    par = list(range(n + 1))

    def find(x):
        while par[x] != x:
            par[x] = par[par[x]]
            x = par[x]
        return x

    adj = [[] for _ in range(n + 1)]
    edges = []
    want = rng.randint(0, n - 1)
    tries = 0
    while len(edges) < want and tries < 200:
        tries += 1
        u = rng.randint(1, n)
        v = rng.randint(1, n)
        if u == v or find(u) == find(v):
            continue
        par[find(u)] = find(v)
        edges.append((u, v))
        adj[u].append(v)
        adj[v].append(u)

    def path(x, y):
        pre = [0] * (n + 1)
        vis = [False] * (n + 1)
        vis[x] = True
        q = [x]
        for u in q:
            for v in adj[u]:
                if not vis[v]:
                    vis[v] = True
                    pre[v] = u
                    q.append(v)
        if not vis[y]:
            return None
        res = []
        v = y
        while True:
            res.append(v)
            if v == x:
                break
            v = pre[v]
        return res

    ops = []
    exp = []
    last = 0
    t = rng.randint(1, 10)
    guard = 0
    while len(ops) < t and guard < 400:
        guard += 1
        if rng.random() < 0.7:
            x = rng.randint(1, n)
            y = rng.randint(1, n)
            p = path(x, y)
            if p is None:
                continue
            k = rng.randint(1, len(p))
            vals = sorted(w[v] for v in p)
            ansv = vals[k - 1]
            ops.append("Q %d %d %d" % (x ^ last, y ^ last, k ^ last))
            exp.append(str(ansv))
            last = ansv
        else:
            x = rng.randint(1, n)
            y = rng.randint(1, n)
            if find(x) == find(y):
                continue
            par[find(x)] = find(y)
            adj[x].append(y)
            adj[y].append(x)
            ops.append("L %d %d" % (x ^ last, y ^ last))

    lines = ["1 %d %d %d" % (n, len(edges), len(ops))]
    lines.append(" ".join(str(w[i]) for i in range(1, n + 1)))
    for u, v in edges:
        lines.append("%d %d" % (u, v))
    lines.extend(ops)
    return "\n".join(lines) + "\n", exp


GENS = {1: gen1, 2: gen2, 3: gen3, 4: gen4, 5: gen5, 6: gen6, 7: gen7}


def norm(tokens):
    return " ".join(tokens)


def check_small(pid, cases, maxn):
    rng = random.Random(1000 + pid)
    gen = GENS[pid]
    for c in range(cases):
        n = rng.randint(1, maxn)
        text, exp = gen(rng, n)
        for exe in VERSIONS[pid]:
            rc, out, err, _ = run(exe, text, timeout=60)
            stats["checks"] += 1
            if rc != 0:
                fail("%s 退出码 %d（n=%d）: %s" % (exe, rc, n, err.strip()[:200]))
                continue
            if norm(out.split()) != norm(exp):
                fail("%s 输出不符（n=%d）\n    got: %s\n    exp: %s" % (
                    exe, n, norm(out.split())[:300], norm(exp)[:300]))
    stats["cases"] += cases
    note("题目 %d：%d 组小数据 × %d 个版本 对拍完成" % (pid, cases, len(VERSIONS[pid])))


# ---------------- 大数据 ----------------

def big1(n=100000, kind="chain"):
    """链：父节点 i-1；颜色全部不同 -> 子树 x 的答案 = n-x+1（树根为 1）"""
    cols = [str(i) for i in range(1, n + 1)]
    lines = [str(n)]
    for i in range(2, n + 1):
        lines.append("%d %d" % (i - 1, i))
    lines.append(" ".join(cols))
    qs = list(range(1, n + 1))
    lines.append(str(len(qs)))
    lines.extend(str(x) for x in qs)
    exp = [str(n - x + 1) for x in qs]
    return "\n".join(lines) + "\n", exp


def big2(n=200000):
    """链，所有点同色 -> 每棵子树都平衡，答案 n"""
    lines = [str(n)]
    for i in range(1, n + 1):
        lines.append("7 %d" % (i - 1 if i > 1 else 0))
    return "\n".join(lines) + "\n", [str(n)]


def big3(n=100000):
    """链，所有点同色 -> 每棵子树答案 = 颜色值"""
    lines = [str(n), " ".join("9" for _ in range(n))]
    for i in range(2, n + 1):
        lines.append("%d %d" % (i - 1, i))
    return "\n".join(lines) + "\n", ["9"] * n


def big4(n=100000):
    """一条链，名字全相同，问 (x, k) -> 深度在范围内的都返回 1"""
    lines = [str(n)]
    lines.append("nm 0")
    for i in range(2, n + 1):
        lines.append("nm %d" % (i - 1))
    m = 100000
    qs = []
    exp = []
    for i in range(m):
        x = (i % n) + 1
        k = i % 5
        qs.append("%d %d" % (x, k))
        exp.append("1" if 1 + k <= n - x + 1 else "0")
    lines.append(str(m))
    lines.extend(qs)
    return "\n".join(lines) + "\n", exp


def big5(n=100000):
    """菊花：1 号点挂 n-1 个儿子。
    p=1 的询问：祖先是 1，dep[1]+1 = 2 这一层的点在 1 的子树里有 n-1 个，去掉自己 -> n-2
    p=2 的询问：祖先爬到 0，答案 0"""
    lines = [str(n)]
    lines.append("0")
    for i in range(2, n + 1):
        lines.append("1")
    m = 100000
    qs = []
    exp = []
    for i in range(m):
        v = 2 + (i % (n - 1))
        p = 1 if i % 2 == 0 else 2
        qs.append("%d %d" % (v, p))
        exp.append(str(n - 2) if p == 1 else "0")
    lines.append(str(m))
    lines.extend(qs)
    return "\n".join(lines) + "\n", exp


def big6(n=500000):
    """链，所有边都是 'a'：xor 只有两种值，任意两点 xor 为 0 或 1<<0，
    所以所有路径都满足「至多一个奇数」，答案 = 子树内最长路径长度（链上就是子树直径）"""
    lines = [str(n)]
    for i in range(2, n + 1):
        lines.append("%d a" % (i - 1))
    # 子树 u 的直径：链 [u..n] 的长度 = n-u
    exp = [str(n - i) for i in range(1, n + 1)]
    return "\n".join(lines) + "\n", exp


def big7(n=80000):
    """一条链，权值全为 100，t 个查询都问 (1, n, 1)"""
    lines = ["1 %d %d %d" % (n, n - 1, 50000)]
    lines.append(" ".join("100" for _ in range(n)))
    for i in range(2, n + 1):
        lines.append("%d %d" % (i - 1, i))
    exp = []
    last = 0
    for _ in range(50000):
        lines.append("Q %d %d %d" % (1 ^ last, n ^ last, 1 ^ last))
        last = 100
        exp.append("100")
    return "\n".join(lines) + "\n", exp


BIG = {1: big1, 2: big2, 3: big3, 4: big4, 5: big5, 6: big6, 7: big7}


def check_big(pid):
    text, exp = BIG[pid]()
    outs = {}
    for exe in VERSIONS[pid]:
        rc, out, err, dt = run(exe, text, timeout=300)
        stats["checks"] += 1
        if rc != 0:
            fail("%s 大数据崩溃/超时 rc=%d: %s" % (exe, rc, err.strip()[:200]))
            continue
        toks = out.split()
        if exp is not None and norm(toks) != norm(exp):
            fail("%s 大数据答案不符（前 80 token）\n    got: %s\n    exp: %s" % (
                exe, norm(toks[:80]), norm(exp[:80])))
        outs[exe] = toks
        note("    大数据 %-28s 用时 %.3fs  输出 %d 个值" % (exe, dt, len(toks)))
    # 同题不同版本必须一致
    names = [e for e in VERSIONS[pid] if e in outs]
    for i in range(1, len(names)):
        stats["checks"] += 1
        if outs[names[0]] != outs[names[i]]:
            fail("大数据下 %s 与 %s 输出不一致" % (names[0], names[i]))


def main():
    note("== class163 进程级差分测试 ==")
    for pid in [1, 2, 3, 4, 5, 6, 7]:
        check_small(pid, 30, 12)
    note("---- 极限数据 ----")
    for pid in [1, 2, 3, 4, 5, 6, 7]:
        check_big(pid)
    note("总检查项 %d，失败 %d 项" % (stats["checks"], stats["fail"]))
    note("PASS" if stats["fail"] == 0 else "FAILED")
    with open(os.path.join(HERE, "check_report.txt"), "w", encoding="utf-8") as f:
        f.write("\n".join(report) + "\n")
    return 0 if stats["fail"] == 0 else 1


if __name__ == "__main__":
    sys.exit(main())