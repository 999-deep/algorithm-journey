# class161 测试脚本：暴力对拍 + 大数据两版本互拍
# 用法: python tests.py [brute|big]
import io
import os
import random
import subprocess
import sys
import time

BASE = os.path.dirname(os.path.abspath(__file__))
BUILD = os.path.join(BASE, "build")
SAMPLES = os.path.join(BASE, "samples")
RUN = os.path.join(BASE, "run")
os.makedirs(RUN, exist_ok=True)

PAIRS = [
    ("Code01_HLD1", "Code01_HLD2", "P3384"),
    ("Code02_LCA1", "Code02_LCA2", "P3379"),
    ("Code03_PathMaxAndSum1", "Code03_PathMaxAndSum2", "P2590"),
    ("Code04_PackageManager1", "Code04_PackageManager2", "P2146"),
    ("Code05_Coloring1", "Code05_Coloring2", "P2486"),
    ("Code06_Tourism1", "Code06_Tourism2", "P3976"),
    ("Code07_FarAway1", "Code07_FarAway2", "P3979"),
]


def run_exe(name, data):
    exe = os.path.join(BUILD, name + ".exe")
    t0 = time.time()
    p = subprocess.run([exe], input=data.encode(), stdout=subprocess.PIPE,
                       stderr=subprocess.PIPE, timeout=120)
    if p.returncode != 0:
        raise RuntimeError("%s 非零退出 %d: %s" % (name, p.returncode, p.stderr[:400]))
    return p.stdout.decode().replace("\r", "").strip(), time.time() - t0


# ---------------- 通用工具 ----------------

def parent_of(adj, root=1):
    n = len(adj) - 1
    par = [0] * (n + 1)
    order = [root]
    par[root] = 0
    seen = [False] * (n + 1)
    seen[root] = True
    for u in order:
        for v in adj[u]:
            if not seen[v]:
                seen[v] = True
                par[v] = u
                order.append(v)
    return par, order


def depth_of(par, root=1):
    n = len(par) - 1
    dep = [0] * (n + 1)
    for u in range(1, n + 1):
        x, d = u, 0
        while x != root and x != 0:
            x = par[x]
            d += 1
        dep[u] = d
    return dep


def path_nodes(par, dep, x, y):
    """x -> y 路径上的点，顺序从 x 到 y"""
    left, right = [], []
    while dep[x] > dep[y]:
        left.append(x)
        x = par[x]
    while dep[y] > dep[x]:
        right.append(y)
        y = par[y]
    while x != y:
        left.append(x)
        right.append(y)
        x = par[x]
        y = par[y]
    left.append(x)
    return left + right[::-1]


def children_of(par):
    n = len(par) - 1
    ch = [[] for _ in range(n + 1)]
    for u in range(1, n + 1):
        if par[u]:
            ch[par[u]].append(u)
    return ch


def subtree_nodes(ch, x):
    res, st = [], [x]
    while st:
        u = st.pop()
        res.append(u)
        st.extend(ch[u])
    return res


def rand_tree(n, shape):
    """返回邻接表，1 基"""
    adj = [[] for _ in range(n + 1)]
    for v in range(2, n + 1):
        if shape == "chain":
            u = v - 1
        elif shape == "star":
            u = 1
        elif shape == "binary":
            u = v // 2
        else:
            u = random.randint(1, v - 1)
        adj[u].append(v)
        adj[v].append(u)
    return adj


def edges_of(adj, n):
    out = []
    for u in range(1, n + 1):
        for v in adj[u]:
            if u < v:
                out.append((u, v))
    random.shuffle(out)
    # 打乱端点顺序，避免依赖（u,v）的方向
    res = []
    for u, v in out:
        res.append((u, v) if random.random() < 0.5 else (v, u))
    return res


# ---------------- 7 道题的暴力 ----------------

def gen_3384(n, m):
    adj = rand_tree(n, random.choice(["rand", "rand", "chain", "star", "binary"]))
    root = random.randint(1, n)
    MOD = random.choice([1, 7, 24, 97, 1000, 1 << 30])
    val = [0] + [random.randint(0, 20) for _ in range(n)]
    par, _ = parent_of(adj, root)
    dep = depth_of(par, root)
    ch = children_of(par)
    lines = ["%d %d %d %d" % (n, m, root, MOD), " ".join(map(str, val[1:]))]
    for u, v in edges_of(adj, n):
        lines.append("%d %d" % (u, v))
    exp = []
    for _ in range(m):
        op = random.choice([1, 1, 2, 2, 3, 3, 4, 4])
        if op == 1:
            x, y = random.randint(1, n), random.randint(1, n)
            z = random.randint(0, 5)
            for u in path_nodes(par, dep, x, y):
                val[u] += z
            lines.append("1 %d %d %d" % (x, y, z))
        elif op == 2:
            x, y = random.randint(1, n), random.randint(1, n)
            s = sum(val[u] for u in path_nodes(par, dep, x, y))
            exp.append(str(s % MOD))
            lines.append("2 %d %d" % (x, y))
        elif op == 3:
            x = random.randint(1, n)
            z = random.randint(0, 5)
            for u in subtree_nodes(ch, x):
                val[u] += z
            lines.append("3 %d %d" % (x, z))
        else:
            x = random.randint(1, n)
            s = sum(val[u] for u in subtree_nodes(ch, x))
            exp.append(str(s % MOD))
            lines.append("4 %d" % x)
    return "\n".join(lines) + "\n", "\n".join(exp) + ("\n" if exp else "")


def gen_3379(n, m):
    adj = rand_tree(n, random.choice(["rand", "rand", "chain", "star", "binary"]))
    root = random.randint(1, n)
    par, _ = parent_of(adj, root)
    dep = depth_of(par, root)
    lines = ["%d %d %d" % (n, m, root)]
    for u, v in edges_of(adj, n):
        lines.append("%d %d" % (u, v))
    exp = []
    for _ in range(m):
        a, b = random.randint(1, n), random.randint(1, n)
        lines.append("%d %d" % (a, b))
        exp.append(str(_lca(par, dep, a, b)))
    return "\n".join(lines) + "\n", "\n".join(exp) + "\n"


def _lca(par, dep, a, b):
    while dep[a] > dep[b]:
        a = par[a]
    while dep[b] > dep[a]:
        b = par[b]
    while a != b:
        a, b = par[a], par[b]
    return a


def gen_2590(n, m):
    adj = rand_tree(n, random.choice(["rand", "rand", "chain", "star", "binary"]))
    val = [0] + [random.randint(-30000, 30000) for _ in range(n)]
    par, _ = parent_of(adj, 1)
    dep = depth_of(par, 1)
    lines = ["%d" % n]
    for u, v in edges_of(adj, n):
        lines.append("%d %d" % (u, v))
    lines.append(" ".join(map(str, val[1:])))
    lines.append("%d" % m)
    exp = []
    for _ in range(m):
        t = random.random()
        if t < 0.3:
            x = random.randint(1, n)
            y = random.randint(-30000, 30000)
            val[x] = y
            lines.append("CHANGE %d %d" % (x, y))
        else:
            x, y = random.randint(1, n), random.randint(1, n)
            p = path_nodes(par, dep, x, y)
            if t < 0.65:
                lines.append("QMAX %d %d" % (x, y))
                exp.append(str(max(val[u] for u in p)))
            else:
                lines.append("QSUM %d %d" % (x, y))
                exp.append(str(sum(val[u] for u in p)))
    return "\n".join(lines) + "\n", "\n".join(exp) + ("\n" if exp else "")


def gen_2146(n, m):
    # 0 基：i 号软件依赖 pa[i] (pa[i] < i)
    pa = [-1] + [random.randint(0, i - 1) for i in range(1, n)]
    adj = [[] for _ in range(n + 1)]
    for i in range(1, n):
        u, v = pa[i] + 1, i + 1
        adj[u].append(v)
        adj[v].append(u)
    par, _ = parent_of(adj, 1)
    ch = children_of(par)
    inst = [False] * (n + 1)
    lines = ["%d" % n]
    for i in range(1, n):
        lines.append(str(pa[i]))
    lines.append("%d" % m)
    exp = []
    for _ in range(m):
        x = random.randint(0, n - 1)
        if random.random() < 0.5:
            lines.append("install %d" % x)
            u, cnt = x + 1, 0
            while u and not inst[u]:
                inst[u] = True
                cnt += 1
                u = par[u]
            exp.append(str(cnt))
        else:
            lines.append("uninstall %d" % x)
            cnt = 0
            for u in subtree_nodes(ch, x + 1):
                if inst[u]:
                    inst[u] = False
                    cnt += 1
            exp.append(str(cnt))
    return "\n".join(lines) + "\n", "\n".join(exp) + "\n"


def gen_2486(n, m):
    adj = rand_tree(n, random.choice(["rand", "rand", "chain", "star", "binary"]))
    val = [0] + [random.randint(1, 4) for _ in range(n)]
    par, _ = parent_of(adj, 1)
    dep = depth_of(par, 1)
    lines = ["%d %d" % (n, m), " ".join(map(str, val[1:]))]
    for u, v in edges_of(adj, n):
        lines.append("%d %d" % (u, v))
    exp = []
    for _ in range(m):
        x, y = random.randint(1, n), random.randint(1, n)
        if random.random() < 0.55:
            z = random.randint(1, 4)
            for u in path_nodes(par, dep, x, y):
                val[u] = z
            lines.append("C %d %d %d" % (x, y, z))
        else:
            p = path_nodes(par, dep, x, y)
            seg = 1
            for i in range(1, len(p)):
                if val[p[i]] != val[p[i - 1]]:
                    seg += 1
            exp.append(str(seg))
            lines.append("Q %d %d" % (x, y))
    return "\n".join(lines) + "\n", "\n".join(exp) + ("\n" if exp else "")


def gen_3976(n, m):
    adj = rand_tree(n, random.choice(["rand", "rand", "chain", "star", "binary"]))
    val = [0] + [random.randint(0, 100) for _ in range(n)]
    par, _ = parent_of(adj, 1)
    dep = depth_of(par, 1)
    lines = ["%d" % n, " ".join(map(str, val[1:]))]
    for u, v in edges_of(adj, n):
        lines.append("%d %d" % (u, v))
    lines.append("%d" % m)
    exp = []
    for _ in range(m):
        x, y = random.randint(1, n), random.randint(1, n)
        v = random.randint(0, 5)
        p = path_nodes(par, dep, x, y)
        best = 0
        for i in range(len(p)):
            for j in range(i + 1, len(p)):
                best = max(best, val[p[j]] - val[p[i]])
        exp.append(str(best))
        lines.append("%d %d %d" % (x, y, v))
        for u in p:
            val[u] += v
    return "\n".join(lines) + "\n", "\n".join(exp) + "\n"


def gen_3979(n, m):
    adj = rand_tree(n, random.choice(["rand", "rand", "chain", "star", "binary"]))
    val = [0] + [random.randint(1, 1000) for _ in range(n)]
    par, _ = parent_of(adj, 1)
    dep = depth_of(par, 1)
    ch = children_of(par)
    root = random.randint(1, n)
    lines = ["%d %d" % (n, m)]
    for u, v in edges_of(adj, n):
        lines.append("%d %d" % (u, v))
    lines.append(" ".join(map(str, val[1:])))
    lines.append("%d" % root)
    exp = []

    def is_anc(a, b):  # a 是 b 的祖先
        while b and b != a:
            b = par[b]
        return b == a

    for _ in range(m):
        t = random.choice([1, 2, 2, 3, 3, 3])
        if t == 1:
            root = random.randint(1, n)
            lines.append("1 %d" % root)
        elif t == 2:
            x, y = random.randint(1, n), random.randint(1, n)
            v = random.randint(1, 50)
            for u in path_nodes(par, dep, x, y):
                val[u] = v
            lines.append("2 %d %d %d" % (x, y, v))
        else:
            x = random.randint(1, n)
            lines.append("3 %d" % x)
            if x == root:
                nodes = range(1, n + 1)
            elif not is_anc(x, root):
                nodes = subtree_nodes(ch, x)
            else:
                c = root
                while par[c] != x:
                    c = par[c]
                out = set(subtree_nodes(ch, c))
                nodes = [u for u in range(1, n + 1) if u not in out]
            exp.append(str(min(val[u] for u in nodes)))
    return "\n".join(lines) + "\n", "\n".join(exp) + ("\n" if exp else "")


GENS = {
    "P3384": gen_3384,
    "P3379": gen_3379,
    "P2590": gen_2590,
    "P2146": gen_2146,
    "P2486": gen_2486,
    "P3976": gen_3976,
    "P3979": gen_3979,
}


def brute(rounds=60):
    random.seed(20261031)
    total = fails = 0
    for n1, n2, prob in PAIRS:
        gen = GENS[prob]
        bad = 0
        for r in range(rounds):
            n = random.randint(1, 14)
            m = random.randint(0, 25)
            if prob in ("P2146",) and n < 1:
                n = 1
            data, exp = gen(n, m)
            exp = exp.strip()
            for name in (n1, n2):
                got, _ = run_exe(name, data)
                total += 1
                if got != exp:
                    fails += 1
                    bad += 1
                    if bad <= 2:
                        print("FAIL %s %s round=%d" % (prob, name, r))
                        print("--- input ---")
                        print(data)
                        print("--- expect ---")
                        print(exp)
                        print("--- got ---")
                        print(got)
        print("%s: %d 轮 x2 版本, 失败 %d" % (prob, rounds, bad))
    print("对拍总计 %d 次运行, 失败 %d" % (total, fails))
    return fails == 0


def big():
    random.seed(7)
    cases = []

    # P3384: 1e5 链 + 1e5 操作，MOD 取 1<<30
    n, m = 100000, 100000
    adj = rand_tree(n, "chain")
    lines = ["%d %d %d %d" % (n, m, 1, 1 << 30), " ".join(str(random.randint(0, 1000)) for _ in range(n))]
    lines += ["%d %d" % e for e in edges_of(adj, n)]
    for _ in range(m):
        t = random.choice([1, 2, 3, 4])
        if t == 1:
            lines.append("1 %d %d %d" % (random.randint(1, n), random.randint(1, n), random.randint(0, 1000)))
        elif t == 2:
            lines.append("2 %d %d" % (random.randint(1, n), random.randint(1, n)))
        elif t == 3:
            lines.append("3 %d %d" % (random.randint(1, n), random.randint(0, 1000)))
        else:
            lines.append("4 %d" % random.randint(1, n))
    cases.append(("P3384", "\n".join(lines) + "\n"))

    # P3379: 5e5 链 + 5e5 查询
    n, m = 500000, 500000
    adj = rand_tree(n, "chain")
    lines = ["%d %d %d" % (n, m, 1)]
    lines += ["%d %d" % e for e in edges_of(adj, n)]
    for _ in range(m):
        lines.append("%d %d" % (random.randint(1, n), random.randint(1, n)))
    cases.append(("P3379", "\n".join(lines) + "\n"))

    # P2590: 3e4 随机树 + 2e5 操作
    n, m = 30000, 200000
    adj = rand_tree(n, "rand")
    lines = ["%d" % n]
    lines += ["%d %d" % e for e in edges_of(adj, n)]
    lines.append(" ".join(str(random.randint(-30000, 30000)) for _ in range(n)))
    lines.append("%d" % m)
    for _ in range(m):
        t = random.random()
        if t < 0.3:
            lines.append("CHANGE %d %d" % (random.randint(1, n), random.randint(-30000, 30000)))
        elif t < 0.65:
            lines.append("QMAX %d %d" % (random.randint(1, n), random.randint(1, n)))
        else:
            lines.append("QSUM %d %d" % (random.randint(1, n), random.randint(1, n)))
    cases.append(("P2590", "\n".join(lines) + "\n"))

    # P2146: 1e5 链式依赖 + 1e5 操作
    n, m = 100000, 100000
    lines = ["%d" % n]
    for i in range(1, n):
        lines.append(str(i - 1))
    lines.append("%d" % m)
    for _ in range(m):
        lines.append("%s %d" % (random.choice(["install", "uninstall"]), random.randint(0, n - 1)))
    cases.append(("P2146", "\n".join(lines) + "\n"))

    # P2486: 1e5 随机树 + 1e5 操作
    n, m = 100000, 100000
    adj = rand_tree(n, "rand")
    lines = ["%d %d" % (n, m), " ".join(str(random.randint(1, 1000000000)) for _ in range(n))]
    lines += ["%d %d" % e for e in edges_of(adj, n)]
    for _ in range(m):
        x, y = random.randint(1, n), random.randint(1, n)
        if random.random() < 0.5:
            lines.append("C %d %d %d" % (x, y, random.randint(1, 1000000000)))
        else:
            lines.append("Q %d %d" % (x, y))
    cases.append(("P2486", "\n".join(lines) + "\n"))

    # P3976: 5e4 链 + 5e4 操作
    n, m = 50000, 50000
    adj = rand_tree(n, "chain")
    lines = ["%d" % n, " ".join(str(random.randint(0, 1000)) for _ in range(n))]
    lines += ["%d %d" % e for e in edges_of(adj, n)]
    lines.append("%d" % m)
    for _ in range(m):
        lines.append("%d %d %d" % (random.randint(1, n), random.randint(1, n), random.randint(0, 3)))
    cases.append(("P3976", "\n".join(lines) + "\n"))

    # P3979: 1e5 随机树 + 1e5 操作
    n, m = 100000, 100000
    adj = rand_tree(n, "rand")
    lines = ["%d %d" % (n, m)]
    lines += ["%d %d" % e for e in edges_of(adj, n)]
    lines.append(" ".join(str(random.randint(1, 1000000000)) for _ in range(n)))
    lines.append("1")
    for _ in range(m):
        t = random.choice([1, 2, 2, 3, 3, 3])
        if t == 1:
            lines.append("1 %d" % random.randint(1, n))
        elif t == 2:
            lines.append("2 %d %d %d" % (random.randint(1, n), random.randint(1, n), random.randint(1, 1000)))
        else:
            lines.append("3 %d" % random.randint(1, n))
    cases.append(("P3979", "\n".join(lines) + "\n"))

    ok = True
    for prob, data in cases:
        names = [p for p in PAIRS if p[2] == prob][0]
        path = os.path.join(RUN, prob + ".big.in")
        with io.open(path, "w", encoding="utf-8", newline="\n") as f:
            f.write(data)
        outs = []
        for name in names[:2]:
            got, dt = run_exe(name, data)
            outs.append(got)
            print("%s %-22s %.2fs 输出行数=%d" % (prob, name, dt, got.count("\n") + (1 if got else 0)))
        if outs[0] != outs[1]:
            ok = False
            print("FAIL 两版本输出不一致: %s" % prob)
        else:
            print("OK   两版本一致: %s" % prob)
    return ok


if __name__ == "__main__":
    mode = sys.argv[1] if len(sys.argv) > 1 else "all"
    good = True
    if mode in ("all", "brute"):
        good &= brute()
    if mode in ("all", "big"):
        good &= big()
    print("RESULT:", "ALL PASS" if good else "HAS FAILURE")
    sys.exit(0 if good else 1)
