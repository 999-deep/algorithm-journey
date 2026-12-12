# -*- coding: utf-8 -*-
"""class193 转写结果对拍脚本

每个 exe 都是独立进程读 stdin 写 stdout。
暴力标准答案全部在 Python 里独立实现（不复用 cpp 逻辑）：
  01 割点      : 删掉 v 之后连通块数变多 <=> 割点
  02 电力      : 删掉一个点后连通块数量最大值
  03 嗅探器    : 枚举删点，判 a、b 是否还连通
  04/05 点双   : 枚举所有简单环，同处一个环的边并查集合并 => 边块 => 点集
  06 夺回据点  : 全排列模拟，随时检查剩余点连通
  07 矿场搭建  : 枚举救援点集合，逐个地震点检查每个连通块都有存活救援点
  08 圆桌骑士  : 补图上枚举所有简单奇环，环上点标记
"""
import os
import random
import subprocess
import sys
from itertools import permutations, combinations

BUILD = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'build')

FAIL = []


def run(exe, inp):
    p = subprocess.run([os.path.join(BUILD, exe)], input=inp.encode(),
                       stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=60)
    if p.returncode != 0:
        raise RuntimeError('%s 退出码 %d, stderr=%s\n输入:\n%s' % (exe, p.returncode, p.stderr.decode('utf-8', 'ignore'), inp))
    return p.stdout.decode('utf-8', 'ignore').split()


def check(name, exe, inp, got, want):
    if got != want:
        FAIL.append('%s / %s\n输入:\n%s\n期望: %s\n实际: %s' % (name, exe, inp, want, got))
        print('  [FAIL] %s %s' % (name, exe))
        return False
    return True


# ---------------- 基础工具 ----------------
def build_adj(n, edges):
    adj = [[] for _ in range(n + 1)]
    for a, b in edges:
        adj[a].append(b)
        adj[b].append(a)
    return adj


def comps(n, adj, banned=frozenset()):
    """返回连通块列表，每块是顶点集合（顶点 1..n，忽略 banned）"""
    seen = set(banned)
    out = []
    for s in range(1, n + 1):
        if s in seen:
            continue
        stack = [s]
        seen.add(s)
        cur = []
        while stack:
            u = stack.pop()
            cur.append(u)
            for v in adj[u]:
                if v not in seen:
                    seen.add(v)
                    stack.append(v)
        out.append(set(cur))
    return out


def connected(n, adj, banned, a, b):
    if a in banned or b in banned:
        return False
    seen = {a}
    stack = [a]
    while stack:
        u = stack.pop()
        for v in adj[u]:
            if v not in seen and v not in banned:
                seen.add(v)
                stack.append(v)
    return b in seen


# ---------------- 01 割点 ----------------
def brute_cut(n, edges):
    adj = build_adj(n, edges)
    base = len(comps(n, adj))
    res = set()
    for v in range(1, n + 1):
        if len(comps(n, adj, frozenset([v]))) > base:
            res.add(v)
    return res


def fmt_cut(res):
    return [str(len(res))] + [str(x) for x in sorted(res)]


def test01():
    print('01 割点')
    # 自构造：6 个点 7 条边，5 是唯一的割点
    edges = [(1, 2), (2, 3), (3, 1), (2, 4), (4, 6), (6, 5), (5, 4)]
    inp = '6 7\n1 2\n2 3\n3 1\n2 4\n4 6\n6 5\n5 4\n'
    for exe in ('Code01_CutVertex1.exe', 'Code01_CutVertex2.exe'):
        check('01', exe, inp.replace('\n', ' / '), run(exe, inp), fmt_cut(brute_cut(6, edges)))
    rnd = random.Random(19301)
    for _ in range(80):
        n = rnd.randint(2, 7)
        edges = []
        for a in range(1, n + 1):
            for b in range(a + 1, n + 1):
                if rnd.random() < 0.35:
                    edges.append((a, b))
        inp = '%d %d\n' % (n, len(edges)) + ''.join('%d %d\n' % e for e in edges)
        want = fmt_cut(brute_cut(n, edges))
        for exe in ('Code01_CutVertex1.exe', 'Code01_CutVertex2.exe'):
            check('01', exe, inp, run(exe, inp), want)
    print('  ok')


# ---------------- 02 电力 ----------------
def brute_electricity(n, edges):
    adj = build_adj(n, edges)
    best = 0
    for v in range(1, n + 1):
        best = max(best, len(comps(n, adj, frozenset([v]))))
    return str(best)


def test02():
    print('02 电力')
    cases = [
        ('2 1\n0 1\n0 0\n', [(1, 2)], 2),
        ('3 2\n0 1\n1 2\n0 0\n', [(1, 2), (2, 3)], 3),
        ('3 3\n0 1\n0 2\n1 2\n0 0\n', [(1, 2), (1, 3), (2, 3)], 3),
        ('3 0\n0 0\n', [], 3),
    ]
    for inp, edges, n in cases:
        want = [brute_electricity(n, edges)]
        for exe in ('Code02_Electricity1.exe', 'Code02_Electricity2.exe'):
            check('02', exe, inp.replace('\n', ' / '), run(exe, inp), want)
    rnd = random.Random(19302)
    for _ in range(80):
        n = rnd.randint(2, 7)
        edges = []
        for a in range(1, n + 1):
            for b in range(a + 1, n + 1):
                if rnd.random() < 0.4:
                    edges.append((a, b))
        # 输入是 0 基编号，读入后 +1
        inp = '%d %d\n' % (n, len(edges)) + ''.join('%d %d\n' % (a - 1, b - 1) for a, b in edges) + '0 0\n'
        want = [brute_electricity(n, edges)]
        for exe in ('Code02_Electricity1.exe', 'Code02_Electricity2.exe'):
            check('02', exe, inp, run(exe, inp), want)
    print('  ok')


# ---------------- 03 嗅探器 ----------------
def brute_sniffer(n, edges, a, b):
    adj = build_adj(n, edges)
    for v in range(1, n + 1):
        if v == a or v == b:
            continue
        if not connected(n, adj, frozenset([v]), a, b):
            return [str(v)]
    return ['No', 'solution']


def test03():
    print('03 嗅探器')
    edges = [(1, 2), (2, 3), (2, 4), (3, 5), (4, 5), (5, 6), (5, 7)]
    inp = '7\n' + ''.join('%d %d\n' % e for e in edges) + '0 0\n6 7\n'
    for exe in ('Code03_Sniffer1.exe', 'Code03_Sniffer2.exe'):
        check('03', exe, '构造图 a=6 b=7', run(exe, inp), brute_sniffer(7, edges, 6, 7))
    inp2 = '7\n' + ''.join('%d %d\n' % e for e in edges) + '0 0\n1 5\n'
    for exe in ('Code03_Sniffer1.exe', 'Code03_Sniffer2.exe'):
        check('03', exe, '构造图 a=1 b=5', run(exe, inp2), brute_sniffer(7, edges, 1, 5))
    # 两点直接相连：没有关键点
    inp3 = '2\n1 2\n0 0\n1 2\n'
    for exe in ('Code03_Sniffer1.exe', 'Code03_Sniffer2.exe'):
        check('03', exe, 'n=2', run(exe, inp3), brute_sniffer(2, [(1, 2)], 1, 2))
    rnd = random.Random(19303)
    for _ in range(70):
        n = rnd.randint(3, 7)
        edges = [(i, i + 1) for i in range(1, n)]          # 先连成一棵树
        for a in range(1, n + 1):
            for b in range(a + 1, n + 1):
                if (a, b) not in edges and rnd.random() < 0.25:
                    edges.append((a, b))
        a, b = rnd.sample(range(1, n + 1), 2)
        inp = '%d\n' % n + ''.join('%d %d\n' % e for e in edges) + '0 0\n%d %d\n' % (a, b)
        want = brute_sniffer(n, edges, a, b)
        for exe in ('Code03_Sniffer1.exe', 'Code03_Sniffer2.exe'):
            check('03', exe, inp, run(exe, inp), want)
    print('  ok')


# ---------------- 04 / 05 点双 ----------------
def simple_cycles_edges(n, edges):
    """枚举所有简单环（长度>=3），返回每个环的边 id 集合"""
    adj_e = [[] for _ in range(n + 1)]
    for i, (a, b) in enumerate(edges):
        adj_e[a].append((b, i))
        adj_e[b].append((a, i))
    res = []

    def dfs(s, u, pathv, pathe):
        for v, eid in adj_e[u]:
            if v == s:
                if len(pathe) >= 2 and eid not in pathe:
                    res.append(frozenset(pathe + (eid,)))
            elif v > s and v not in pathv:
                dfs(s, v, pathv | {v}, pathe + (eid,))

    for s in range(1, n + 1):
        dfs(s, s, frozenset([s]), ())
    return res


def brute_blocks(n, edges):
    """返回点双的顶点集合列表（bridge 也算一块，孤立点不算）"""
    if not edges:
        return []
    par = list(range(len(edges)))

    def find(x):
        while par[x] != x:
            par[x] = par[par[x]]
            x = par[x]
        return x

    def union(x, y):
        x, y = find(x), find(y)
        if x != y:
            par[y] = x

    for cyc in simple_cycles_edges(n, edges):
        cyc = list(cyc)
        for i in range(1, len(cyc)):
            union(cyc[0], cyc[i])
    groups = {}
    for i, (a, b) in enumerate(edges):
        groups.setdefault(find(i), set()).update((a, b))
    return [frozenset(g) for g in groups.values()]


def parse04(tok):
    k = int(tok[0])
    p = 1
    res = []
    for _ in range(k):
        siz = int(tok[p])
        p += 1
        res.append(frozenset(int(x) for x in tok[p:p + siz]))
        p += siz
    return res


def test04():
    print('04 点双模版1')
    edges = [(1, 2), (2, 3), (3, 1), (3, 4), (4, 5), (5, 3)]
    inp = '5 6\n' + ''.join('%d %d\n' % e for e in edges)
    want = brute_blocks(5, edges)
    for exe in ('Code04_VBCC1.exe', 'Code04_VBCC2.exe'):
        got = parse04(run(exe, inp))
        check('04', exe, '两三角形共点', sorted(map(sorted, got)), sorted(map(sorted, want)))
    # 孤立点单独算一块
    for exe in ('Code04_VBCC1.exe', 'Code04_VBCC2.exe'):
        got = parse04(run(exe, '3 1\n1 2\n'))
        check('04', exe, '孤立点', sorted(map(sorted, got)),
              [sorted([1, 2]), [3]])
    # 自环被忽略
    for exe in ('Code04_VBCC1.exe', 'Code04_VBCC2.exe'):
        got = parse04(run(exe, '2 2\n1 1\n1 2\n'))
        check('04', exe, '自环', sorted(map(sorted, got)), [sorted([1, 2])])
    rnd = random.Random(19304)
    for _ in range(60):
        n = rnd.randint(1, 7)
        edges = []
        for a in range(1, n + 1):
            for b in range(a + 1, n + 1):
                if rnd.random() < 0.35:
                    edges.append((a, b))
        inp = '%d %d\n' % (n, len(edges)) + ''.join('%d %d\n' % e for e in edges)
        deg = [0] * (n + 1)
        for a, b in edges:
            deg[a] += 1
            deg[b] += 1
        want = sorted(map(sorted, brute_blocks(n, edges) + [frozenset([v]) for v in range(1, n + 1) if deg[v] == 0]))
        for exe in ('Code04_VBCC1.exe', 'Code04_VBCC2.exe'):
            got = sorted(map(sorted, parse04(run(exe, inp))))
            check('04', exe, inp, got, want)
    print('  ok')


def run_lines(exe, inp):
    """读原始行（05 的块分隔靠换行，token 切分会丢信息）"""
    p = subprocess.run([os.path.join(BUILD, exe)], input=inp.encode(),
                       stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=60)
    if p.returncode != 0:
        raise RuntimeError('%s 退出码 %d\n输入:\n%s' % (exe, p.returncode, inp))
    return [ln.strip() for ln in p.stdout.decode('utf-8', 'ignore').splitlines() if ln.strip()]


def test05():
    print('05 点双模版2')
    edges = [(1, 2), (2, 3), (3, 1), (3, 4), (4, 5), (5, 3)]
    inp = '5 6\n' + ''.join('%d %d\n' % e for e in edges)
    want = sorted(map(sorted, brute_blocks(5, edges)))
    for exe in ('Code05_VBCC1.exe', 'Code05_VBCC2.exe'):
        lines = run_lines(exe, inp)
        blocks = [sorted(int(x) for x in ln.split()) for ln in lines[1:]]
        check('05', exe, '两三角形共点', [lines[0], str(blocks)], [str(len(want)), str(want)])
    # 一条边
    for exe in ('Code05_VBCC1.exe', 'Code05_VBCC2.exe'):
        lines = run_lines(exe, '2 1\n1 2\n')
        check('05', exe, 'n=2 一条边', lines, ['1', '1 2'])
    rnd = random.Random(19305)
    for _ in range(60):
        n = rnd.randint(2, 7)
        edges = []
        for a in range(1, n + 1):
            for b in range(a + 1, n + 1):
                if rnd.random() < 0.35:
                    edges.append((a, b))
        inp = '%d %d\n' % (n, len(edges)) + ''.join('%d %d\n' % e for e in edges)
        want = sorted(map(sorted, brute_blocks(n, edges)))
        for exe in ('Code05_VBCC1.exe', 'Code05_VBCC2.exe'):
            lines = run_lines(exe, inp)
            blocks = [sorted(int(x) for x in line.split()) for line in lines[1:]]
            check('05', exe, inp, [lines[0], str(blocks)],
                  [str(len(want)), str(want)])
    print('  ok')


# ---------------- 06 夺回据点 ----------------
def brute_recapture(n, costs, edges):
    adj = build_adj(n, edges)
    best = None
    for order in permutations(range(1, n + 1)):
        done = set()
        total = 0
        ok = True
        for v in order:
            rest = set(range(1, n + 1)) - done - {v}
            # 剩余点必须连通
            if rest:
                s = next(iter(rest))
                seen = {s}
                st = [s]
                while st:
                    u = st.pop()
                    for w in adj[u]:
                        if w in rest and w not in seen:
                            seen.add(w)
                            st.append(w)
                if len(seen) != len(rest):
                    ok = False
                    break
            if not (set(adj[v]) & done):
                total += costs[v - 1]
            done.add(v)
        if ok and (best is None or total < best):
            best = total
    return str(best)


def test06():
    print('06 夺回据点')
    cases = [
        (3, [5, 1, 9], [(1, 2), (2, 3)]),
        (4, [1, 1, 1, 1], [(1, 2), (2, 3), (3, 1), (3, 4)]),
        (2, [7, 2], [(1, 2)]),
        (5, [3, 8, 1, 4, 5], [(1, 2), (2, 3), (3, 4), (4, 5), (5, 2)]),
    ]
    for n, costs, edges in cases:
        inp = '%d %d\n' % (n, len(edges)) + ' '.join(map(str, costs)) + '\n' + \
              ''.join('%d %d\n' % (a - 1, b - 1) for a, b in edges)
        want = [brute_recapture(n, costs, edges)]
        for exe in ('Code06_Recapture1.exe', 'Code06_Recapture2.exe'):
            check('06', exe, inp.replace('\n', ' / '), run(exe, inp), want)
    rnd = random.Random(19306)
    for _ in range(60):
        n = rnd.randint(1, 6)
        edges = [(i, i + 1) for i in range(1, n)]
        for a in range(1, n + 1):
            for b in range(a + 2, n + 1):
                if rnd.random() < 0.3:
                    edges.append((a, b))
        costs = [rnd.randint(1, 9) for _ in range(n)]
        inp = '%d %d\n' % (n, len(edges)) + ' '.join(map(str, costs)) + '\n' + \
              ''.join('%d %d\n' % (a - 1, b - 1) for a, b in edges)
        want = [brute_recapture(n, costs, edges)]
        for exe in ('Code06_Recapture1.exe', 'Code06_Recapture2.exe'):
            check('06', exe, inp, run(exe, inp), want)
    print('  ok')


# ---------------- 07 矿场搭建 ----------------
def brute_mining(n, edges):
    adj = build_adj(n, edges)
    allv = set(range(1, n + 1))
    best = None
    cnt = 0
    for k in range(1, n + 1):
        found = 0
        for S in combinations(range(1, n + 1), k):
            S = set(S)
            good = True
            for q in range(1, n + 1):
                for c in comps(n, adj, frozenset([q])):
                    if not (c & S):
                        good = False
                        break
                if not good:
                    break
            if good:
                found += 1
        if found:
            best = k
            cnt = found
            break
    return str(best), str(cnt)


def test07():
    print('07 矿场搭建')
    # 一条链 1-2-3
    cases = [
        ([(1, 2), (2, 3)], 3),
        ([(1, 2), (2, 3), (3, 1)], 3),
        ([(1, 2), (2, 3), (2, 4), (4, 5)], 5),
    ]
    for edges, n in cases:
        inp = '%d\n' % len(edges) + ''.join('%d %d\n' % e for e in edges) + '0\n'
        want = list(brute_mining(n, edges))
        for exe in ('Code07_MiningFarm1.exe', 'Code07_MiningFarm2.exe'):
            got = run(exe, inp)
            check('07', exe, inp.replace('\n', ' / '), [got[2], got[3]], want)
    rnd = random.Random(19307)
    for _ in range(60):
        n = rnd.randint(2, 6)
        edges = [(i, i + 1) for i in range(1, n)]
        for a in range(1, n + 1):
            for b in range(a + 2, n + 1):
                if rnd.random() < 0.35:
                    edges.append((a, b))
        inp = '%d\n' % len(edges) + ''.join('%d %d\n' % e for e in edges) + '0\n'
        want = list(brute_mining(n, edges))
        for exe in ('Code07_MiningFarm1.exe', 'Code07_MiningFarm2.exe'):
            got = run(exe, inp)
            check('07', exe, inp.replace('\n', ' / '), [got[2], got[3]], want)
    print('  ok')


# ---------------- 08 圆桌骑士 ----------------
def brute_roundtable(n, hate):
    adj = [[] for _ in range(n + 1)]
    for a in range(1, n + 1):
        for b in range(a + 1, n + 1):
            if (a, b) not in hate:
                adj[a].append(b)
                adj[b].append(a)
    ok = [False] * (n + 1)
    for s in range(1, n + 1):
        def dfs(u, pathv, depth):
            for v in adj[u]:
                if v == s:
                    if depth >= 3 and depth % 2 == 1:
                        for x in pathv:
                            ok[x] = True
                elif v > s and v not in pathv:
                    dfs(v, pathv | {v}, depth + 1)
        dfs(s, frozenset([s]), 1)
    return str(n - sum(ok))


def test08():
    print('08 圆桌骑士')
    hate = {(1, 2)}
    inp = '3 1\n1 2\n0 0\n'
    for exe in ('Code08_RoundTable1.exe', 'Code08_RoundTable2.exe'):
        check('08', exe, inp.replace('\n', ' / '), run(exe, inp), [brute_roundtable(3, hate)])
    rnd = random.Random(19308)
    for _ in range(60):
        n = rnd.randint(1, 6)
        hate = set()
        pairs = []
        for a in range(1, n + 1):
            for b in range(a + 1, n + 1):
                if rnd.random() < 0.35:
                    hate.add((a, b))
                    pairs.append((a, b))
        inp = '%d %d\n' % (n, len(pairs)) + ''.join('%d %d\n' % e for e in pairs) + '0 0\n'
        want = [brute_roundtable(n, hate)]
        for exe in ('Code08_RoundTable1.exe', 'Code08_RoundTable2.exe'):
            check('08', exe, inp.replace('\n', ' / '), run(exe, inp), want)
    print('  ok')


if __name__ == '__main__':
    for fn in (test01, test02, test03, test04, test05, test06, test07, test08):
        fn()
    print()
    if FAIL:
        print('失败 %d 处' % len(FAIL))
        with open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'fail.log'), 'w', encoding='utf-8') as w:
            for f in FAIL:
                w.write(f + '\n\n')
        print('明细见 fail.log')
        sys.exit(1)
    print('全部通过')