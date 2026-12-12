# -*- coding: utf-8 -*-
"""class203 三个核心题的对拍：随机小数据 + 暴力解，和编译好的 exe 比输出。"""
import io, os, random, subprocess, sys, itertools
sys.stdout.reconfigure(encoding='utf-8')

BASE = r'C:/Users/16581/Desktop/deeoseek/cxx-notes/cpp/class203'
TMP = r'C:/Users/16581/Desktop/deeoseek/toolchain/tmp/in203.txt'

def run(exe, data):
    with io.open(TMP, 'w', encoding='ascii', newline='\n') as f:
        f.write(data)
    p = subprocess.run([os.path.join(BASE, exe)], stdin=open(TMP, 'rb'),
                       stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    return p.stdout.decode().split()

# ---------- 并查集 ----------
def dsu_find(f, x):
    while f[x] != x:
        f[x] = f[f[x]]
        x = f[x]
    return x

# ---------- 1. 水管局长：最小瓶颈路 ----------
def brute_watermanager(n, edges, ops):
    alive = [True] * (len(edges) + 1)   # 1-based
    out = []
    for op, x, y in ops:
        if op == 1:
            f = list(range(n + 1))
            for w, i in sorted((edges[i][2], i) for i in range(1, len(edges)) if alive[i]):
                u, v = edges[i][0], edges[i][1]
                ru, rv = dsu_find(f, u), dsu_find(f, v)
                if ru != rv:
                    f[ru] = rv
                if dsu_find(f, x) == dsu_find(f, y):
                    out.append(str(w))
                    break
        else:
            for i in range(1, len(edges)):
                if alive[i] and {edges[i][0], edges[i][1]} == {x, y}:
                    alive[i] = False
                    break
    return out

def gen_watermanager(rng):
    n = rng.randint(2, 5)
    # 先生成一棵生成树保证连通
    edges = [None]
    for v in range(2, n + 1):
        u = rng.randint(1, v - 1)
        edges.append([u, v, rng.randint(1, 9)])
    # 再加几条非树边，保证无重边、无自环
    have = {frozenset((e[0], e[1])) for e in edges[1:]}
    extra = rng.randint(0, min(3, n * (n - 1) // 2 - (n - 1)))
    tries = 0
    while extra and tries < 100:
        u, v = rng.sample(range(1, n + 1), 2)
        tries += 1
        if frozenset((u, v)) in have:
            continue
        have.add(frozenset((u, v)))
        edges.append([u, v, rng.randint(1, 9)])
        extra -= 1
    tree_only = []
    # 操作序列：删除只能删现存边，查询随机；保证任意时刻连通
    ops = []
    aliveset = set(range(1, len(edges)))
    f = list(range(n + 1))
    for i in range(1, len(edges)):
        ru, rv = dsu_find(f, edges[i][0]), dsu_find(f, edges[i][1])
        if ru != rv:
            f[ru] = rv
            tree_only.append(i)
    deletable = [i for i in range(1, len(edges)) if i not in tree_only]
    rng.shuffle(deletable)
    q = rng.randint(1, 5)
    for _ in range(q):
        if deletable and rng.random() < 0.4:
            i = deletable.pop()
            ops.append((2, edges[i][0], edges[i][1]))
        else:
            x, y = rng.sample(range(1, n + 1), 2)
            ops.append((1, x, y))
    lines = ['%d %d %d' % (n, len(edges) - 1, len(ops))]
    for e in edges[1:]:
        lines.append('%d %d %d' % tuple(e))
    for op, x, y in ops:
        lines.append('%d %d %d' % (op, x, y))
    return n, edges, ops, '\n'.join(lines) + '\n'

# ---------- 2. 严格次小生成树 ----------
def brute_strict_second(n, edges):
    m = len(edges) - 1
    sums = set()
    for comb in itertools.combinations(range(1, m + 1), n - 1):
        f = list(range(n + 1))
        ok, s = True, 0
        for i in comb:
            u, v, w = edges[i]
            ru, rv = dsu_find(f, u), dsu_find(f, v)
            if ru == rv:
                ok = False
                break
            f[ru] = rv
            s += w
        if ok:
            sums.add(s)
    if not sums:
        return None
    mst = min(sums)
    bigger = [s for s in sums if s > mst]
    return str(min(bigger)) if bigger else None

def gen_second(rng):
    while True:
        n = rng.randint(3, 5)
        edges = [None]
        for v in range(2, n + 1):
            edges.append([rng.randint(1, v - 1), v, rng.randint(1, 9)])
        have = {frozenset((e[0], e[1])) for e in edges[1:]}
        extra = rng.randint(1, 4)
        tries = 0
        while extra and tries < 100:
            u, v = rng.sample(range(1, n + 1), 2)
            tries += 1
            if frozenset((u, v)) in have:
                continue
            have.add(frozenset((u, v)))
            edges.append([u, v, rng.randint(1, 9)])
            extra -= 1
        exp = brute_strict_second(n, edges)
        if exp is not None:
            break
    lines = ['%d %d' % (n, len(edges) - 1)]
    for e in edges[1:]:
        lines.append('%d %d %d' % tuple(e))
    if exp is not None:
        return '\n'.join(lines) + '\n', [exp]

# ---------- 3. 城市建设：每次改边权后的 MST ----------
def brute_city(n, edges, ops):
    cur = [None] + [e[:] for e in edges[1:]]
    out = []
    for e, w in ops:
        cur[e][2] = w
        f = list(range(n + 1))
        tot, used = 0, 0
        for u, v, ww in sorted(cur[1:], key=lambda z: z[2]):
            ru, rv = dsu_find(f, u), dsu_find(f, v)
            if ru != rv:
                f[ru] = rv
                tot += ww
                used += 1
        out.append(str(tot))
    return out

def gen_city(rng):
    n = rng.randint(2, 5)
    edges = [None]
    for v in range(2, n + 1):
        edges.append([rng.randint(1, v - 1), v, rng.randint(0, 20)])
    have = {frozenset((e[0], e[1])) for e in edges[1:]}
    extra = rng.randint(1, 3)
    tries = 0
    while extra and tries < 100:
        u, v = rng.sample(range(1, n + 1), 2)
        tries += 1
        if frozenset((u, v)) in have:
            continue
        have.add(frozenset((u, v)))
        edges.append([u, v, rng.randint(0, 20)])
        extra -= 1
    m = len(edges) - 1
    q = rng.randint(1, 5)
    ops = [(rng.randint(1, m), rng.randint(0, 20)) for _ in range(q)]
    lines = ['%d %d %d' % (n, m, q)]
    for e in edges[1:]:
        lines.append('%d %d %d' % tuple(e))
    for e, w in ops:
        lines.append('%d %d' % (e, w))
    return '\n'.join(lines) + '\n', brute_city(n, edges, ops)

def check(exe, gen, rounds, tag):
    rng = random.Random(20261031)
    for t in range(rounds):
        data, expected = gen(rng)
        got = run(exe, data)
        if got != expected:
            print('[FAIL] %s 第 %d 组' % (tag, t))
            print(data if len(data) < 600 else data[:600] + ' ...')
            if len(expected) == len(got):
                for k in range(len(got)):
                    if got[k] != expected[k]:
                        print('第一处不同: 行 %d expected %s got %s' % (k + 1, expected[k], got[k]))
                        break
            else:
                print('长度不同 expected %d got %d' % (len(expected), len(got)))
                for k in range(min(len(got), len(expected))):
                    if got[k] != expected[k]:
                        print('第一处不同: 行 %d expected %s got %s' % (k + 1, expected[k], got[k]))
                        break
            return False
    print('[PASS] %-32s %d 组随机数据' % (tag, rounds))
    return True

ok = True
ok &= check('Code01_WaterManager1.exe', lambda r: (lambda g: (g[3], brute_watermanager(g[0], g[1], g[2])))(gen_watermanager(r)), 200, 'Code01_WaterManager1')
ok &= check('Code01_WaterManager2.exe', lambda r: (lambda g: (g[3], brute_watermanager(g[0], g[1], g[2])))(gen_watermanager(r)), 200, 'Code01_WaterManager2')
for exe in ['Code05_StrictSecondMinimum1.exe', 'Code05_StrictSecondMinimum2.exe',
            'Code05_StrictSecondMinimum3.exe', 'Code05_StrictSecondMinimum4.exe']:
    ok &= check(exe, gen_second, 200, exe)
for exe in ['Code07_CityConstruction1.exe', 'Code07_CityConstruction2.exe']:
    ok &= check(exe, gen_city, 200, exe)
# ---------- 4. 最小差值生成树 / 魔法森林 ----------
def all_tree_stats(n, edges):
    m = len(edges) - 1
    res = []
    for comb in itertools.combinations(range(1, m + 1), n - 1):
        f = list(range(n + 1))
        ok = True
        for i in comb:
            u, v = edges[i][0], edges[i][1]
            ru, rv = dsu_find(f, u), dsu_find(f, v)
            if ru == rv:
                ok = False
                break
            f[ru] = rv
        if ok:
            res.append([edges[i] for i in comb])
    return res

def gen_diff(rng):
    while True:
        n = rng.randint(2, 5)
        edges = [None]
        for v in range(2, n + 1):
            edges.append([rng.randint(1, v - 1), v, rng.randint(1, 9)])
        have = {frozenset((e[0], e[1])) for e in edges[1:]}
        extra = rng.randint(1, 4)
        tries = 0
        while extra and tries < 100:
            u, v = rng.sample(range(1, n + 1), 2)
            tries += 1
            if frozenset((u, v)) in have:
                continue
            have.add(frozenset((u, v)))
            edges.append([u, v, rng.randint(1, 9)])
            extra -= 1
        trees = all_tree_stats(n, edges)
        if trees:
            break
    best = min(max(e[2] for e in t) - min(e[2] for e in t) for t in trees)
    lines = ['%d %d' % (n, len(edges) - 1)]
    for e in edges[1:]:
        lines.append('%d %d %d' % tuple(e))
    return '\n'.join(lines) + '\n', [str(best)]

def gen_forest(rng):
    while True:
        n = rng.randint(2, 5)
        edges = [None]
        for v in range(2, n + 1):
            edges.append([rng.randint(1, v - 1), v, rng.randint(1, 9), rng.randint(1, 9)])
        have = {frozenset((e[0], e[1])) for e in edges[1:]}
        extra = rng.randint(1, 4)
        tries = 0
        while extra and tries < 100:
            u, v = rng.sample(range(1, n + 1), 2)
            tries += 1
            if frozenset((u, v)) in have:
                continue
            have.add(frozenset((u, v)))
            edges.append([u, v, rng.randint(1, 9), rng.randint(1, 9)])
            extra -= 1
        trees = all_tree_stats(n, edges)
        if trees:
            break
    # 魔法森林求的是 1->n 的路径上 max a + max b 最小，不是生成树
    best = [None]

    def dfs_path(u, seen, ma, mb):
        if u == n:
            val = ma + mb
            if best[0] is None or val < best[0]:
                best[0] = val
            return
        for e in edges[1:]:
            if e[0] == u:
                v = e[1]
            elif e[1] == u:
                v = e[0]
            else:
                continue
            if v in seen:
                continue
            seen.add(v)
            dfs_path(v, seen, max(ma, e[2]), max(mb, e[3]))
            seen.remove(v)

    dfs_path(1, {1}, 0, 0)
    best = best[0]
    lines = ['%d %d' % (n, len(edges) - 1)]
    for e in edges[1:]:
        lines.append('%d %d %d %d' % tuple(e))
    return '\n'.join(lines) + '\n', [str(best)]

for exe in ['Code02_MinimumDifference1.exe', 'Code02_MinimumDifference2.exe']:
    ok &= check(exe, gen_diff, 200, exe)
for exe in ['Code03_MagicForest1.exe', 'Code03_MagicForest2.exe']:
    ok &= check(exe, gen_forest, 200, exe)
# ---------- 5. 温暖会指引我们前行：动态最大生成森林的路径长度和 ----------
def max_forest(n, edges):
    f = list(range(n + 1))
    tree = []
    for e in sorted(edges.values(), key=lambda z: -z[2]):
        u, v, t, l = e
        ru, rv = dsu_find(f, u), dsu_find(f, v)
        if ru != rv:
            f[ru] = rv
            tree.append((u, v, l))
    return tree

def path_sum(n, tree, x, y):
    adj = [[] for _ in range(n + 1)]
    for u, v, l in tree:
        adj[u].append((v, l))
        adj[v].append((u, l))
    st, seen = [(x, 0)], {x}
    while st:
        u, s = st.pop()
        if u == y:
            return s
        for v, l in adj[u]:
            if v not in seen:
                seen.add(v)
                st.append((v, s + l))
    return -1

def brute_warmth(n, ops):
    edges, out = {}, []
    for op in ops:
        if op[0] == 'find':
            _, e, x, y, t, l = op
            edges[e] = (x, y, t, l)
        elif op[0] == 'change':
            _, e, l = op
            x, y, t, _ = edges[e]
            edges[e] = (x, y, t, l)
        else:
            _, x, y = op
            out.append(str(path_sum(n, max_forest(n, edges), x, y)))
    return out

def gen_warmth(rng):
    while True:
        n = rng.randint(2, 5)
        k = rng.randint(4, 8)
        ops = []
        eid = 0
        ts = rng.sample(range(1, 50), k)
        for i in range(k):
            r = rng.random()
            if i == 0 or (eid == 0 and r < 0.6):
                x, y = rng.sample(range(1, n + 1), 2)
                ops.append(('find', eid, x, y, ts[i], rng.randint(1, 20)))
                eid += 1
            elif r < 0.35 and eid > 0:
                ops.append(('change', rng.randrange(eid), rng.randint(1, 20)))
            else:
                x, y = rng.sample(range(1, n + 1), 2)
                ops.append(('move', x, y))
        if any(o[0] == 'move' for o in ops):
            break
    lines = ['%d %d' % (n, len(ops))]
    for o in ops:
        if o[0] == 'find':
            lines.append('find %d %d %d %d %d' % (o[1], o[2] - 1, o[3] - 1, o[4], o[5]))
        elif o[0] == 'change':
            lines.append('change %d %d' % (o[1], o[2]))
        else:
            lines.append('move %d %d' % (o[1] - 1, o[2] - 1))
    return '\n'.join(lines) + '\n', brute_warmth(n, ops)

# ---------- 6. 变化的道路：每天 MST ----------
def gen_roads(rng):
    n = rng.randint(2, 5)
    tree = []
    for v in range(2, n + 1):
        tree.append((rng.randint(1, v - 1), v, rng.randint(1, 20)))
    have = {frozenset((a, b)) for a, b, _ in tree}
    extras = []
    tries = 0
    want = rng.randint(1, 3)
    while want and tries < 100:
        u, v = rng.sample(range(1, n + 1), 2)
        tries += 1
        if frozenset((u, v)) in have:
            continue
        have.add(frozenset((u, v)))
        l = rng.randint(1, 500)
        r = rng.randint(l, 32766)
        extras.append((u, v, rng.randint(1, 20), l, r))
        want -= 1
    lines = [str(n)]
    for a, b, w in tree:
        lines.append('%d %d %d' % (a, b, w))
    lines.append(str(len(extras)))
    for e in extras:
        lines.append('%d %d %d %d %d' % e)
    out = []
    for day in range(1, 32767):
        f = list(range(n + 1))
        tot = 0
        avail = [(w, a, b) for a, b, w in tree]
        for a, b, w, l, r in extras:
            if l <= day <= r:
                avail.append((w, a, b))
        for w, a, b in sorted(avail):
            ra, rb = dsu_find(f, a), dsu_find(f, b)
            if ra != rb:
                f[ra] = rb
                tot += w
        out.append(str(tot + 1))   # 原题答案约定：总费用 + 1
    return '\n'.join(lines) + '\n', out

ok &= check('Code04_Warmth1.exe', gen_warmth, 200, 'Code04_Warmth1')
ok &= check('Code04_Warmth2.exe', gen_warmth, 200, 'Code04_Warmth2')
ok &= check('Code06_ChangingRoads1.exe', gen_roads, 3, 'Code06_ChangingRoads1')
ok &= check('Code06_ChangingRoads2.exe', gen_roads, 3, 'Code06_ChangingRoads2')
print('ALL PASS' if ok else 'SOME FAIL')








