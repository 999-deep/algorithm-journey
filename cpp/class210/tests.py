# -*- coding: utf-8 -*-
"""class210 测试：正式/构造小数据 + 独立暴力对拍。只用真实可推导的期望值。"""
import subprocess, itertools, random, sys, os

D = r"C:/Users/16581/Desktop/deeoseek/cxx-notes/cpp/class210"

def run(exe, data):
    p = subprocess.run([os.path.join(D, exe)], input=data.encode(),
                       capture_output=True)
    if p.returncode != 0:
        return "ERR:" + p.stderr.decode(errors="replace")
    return p.stdout.decode().strip()

def paths(side):
    """所有 (0,0)->(side-1,side-1) 的单调路径，返回格子集合列表"""
    res = []
    def go(i, j, acc):
        acc = acc + [(i, j)]
        if i == side - 1 and j == side - 1:
            res.append(acc)
            return
        if j + 1 < side:
            go(i, j + 1, acc)
        if i + 1 < side:
            go(i + 1, j, acc)
    go(0, 0, [])
    return res

def brute01(grid, k, side):
    ps = paths(side)
    if k == 0:
        return 0
    best = 0
    for combo in itertools.combinations_with_replacement(range(len(ps)), k):
        cells = set()
        for ci in combo:
            cells |= set(ps[ci])
        best = max(best, sum(grid[i][j] for (i, j) in cells))
    return best

def brute02(n, qs):
    best = None
    for arr in itertools.product(range(1, n + 1), repeat=n):
        ok = True
        for op, l, r, v in qs:
            for idx in range(l - 1, r):
                if op == 1 and arr[idx] < v:
                    ok = False
                if op == 2 and arr[idx] > v:
                    ok = False
        if not ok:
            continue
        cnt = [0] * (n + 1)
        for x in arr:
            cnt[x] += 1
        cost = sum(c * c for c in cnt)
        if best is None or cost < best:
            best = cost
    return -1 if best is None else best

def brute03(a, b, mat):
    """mat[i][j]: 车 i 给技师 j 的时间。枚举车->技师的分配 + 每技师的顺序"""
    best = None
    for assign in itertools.product(range(a), repeat=b):
        groups = [[c for c in range(b) if assign[c] == j] for j in range(a)]
        orders = [list(itertools.permutations(g)) for g in groups]
        for combo in itertools.product(*orders):
            total = 0
            for j, order in enumerate(combo):
                # order 是修的先后顺序，倒数第 k 个（从后往前）权重 k
                for pos, car in enumerate(order):
                    weight = len(order) - pos
                    total += mat[car][j] * weight
            if best is None or total < best:
                best = total
    return best

def cover_ok(sel, k):
    """开区间：端点相接不算重叠"""
    pts = sorted(set([p for idx in sel for p in (L[idx], R[idx])]))
    for x, y in zip(pts, pts[1:]):
        cnt = sum(1 for i in sel if L[i] <= x and R[i] >= y)
        if cnt > k:
            return False
    return True

def brute06(n, k, Ls, Rs):
    global L, R
    L, R = Ls, Rs
    best = 0
    for r in range(1, n + 1):
        for sel in itertools.combinations(range(n), r):
            if cover_ok(sel, k):
                best = max(best, sum(R[i] - L[i] for i in sel))
    return best

def brute09(k, w, arr):
    """每个哨站选 0(连中心) 或 j<i(连左侧哨站)，每个哨站最多被一个右侧哨站连"""
    best = None
    for choice in itertools.product(*[range(-1, i) for i in range(k)]):
        # choice[i]: -1 表示连中心，否则连左侧哨站 choice[i]
        got = [0] * k
        ok = True
        total = 0
        for i, c in enumerate(choice):
            if c == -1:
                total += w
            else:
                got[c] += 1
                if got[c] > 1:
                    ok = False
                total += abs(arr[i] - arr[c])
        if ok and (best is None or total < best):
            best = total
    return best

fails = []
def check(name, exe, data, expect):
    got = run(exe, data)
    ok = got == str(expect)
    print(("PASS " if ok else "FAIL ") + name + " | " + exe + " | got=" + got + " expect=" + str(expect))
    if not ok:
        fails.append(name)

# ---------- Code01 方格取数：k=1 与 3x3 暴力对齐 ----------
for side, k, grid in [
    (1, 0, [[7]]),
    (1, 2, [[7]]),
    (2, 1, [[1, 2], [3, 4]]),
    (3, 1, [[1, 2, 3], [0, 2, 1], [1, 4, 2]]),
    (3, 2, [[1, 2, 3], [0, 2, 1], [1, 4, 2]]),
    (3, 2, [[5, 0, 0], [0, 0, 0], [0, 0, 5]]),
]:
    data = f"{side} {k}\n" + "\n".join(" ".join(map(str, row)) for row in grid) + "\n"
    exp = brute01(grid, k, side)
    check(f"Code01 side={side} k={k}", "Code01_GridNumberTaking1.exe", data, exp)
    check(f"Code01 side={side} k={k}", "Code01_GridNumberTaking2.exe", data, exp)

# ---------- Code02 近似排列：n=4 全枚举 ----------
cases02 = [
    (3, []),
    (3, [(1, 2, 3, 2)]),
    (4, [(1, 1, 2, 2), (2, 3, 4, 2)]),
    (4, [(1, 1, 4, 3), (2, 4, 4, 1)]),
    (2, [(1, 1, 2, 2), (2, 1, 2, 1)]),
]
for n, qs in cases02:
    data = f"{n} {len(qs)}\n" + "".join(f"{op} {l} {r} {v}\n" for op, l, r, v in qs)
    exp = brute02(n, qs)
    check(f"Code02 n={n} q={len(qs)}", "Code02_AlmostPermutation1.exe", data, exp)
    check(f"Code02 n={n} q={len(qs)}", "Code02_AlmostPermutation2.exe", data, exp)

# ---------- Code03 修车：2 技师 3 车暴力 ----------
for a, b, mat in [
    (2, 3, [[3, 2], [1, 4], [5, 1]]),
    (2, 2, [[3, 2], [1, 4]]),
    (3, 3, [[1, 2, 3], [3, 2, 1], [2, 2, 2]]),
]:
    data = f"{a} {b}\n" + "".join(" ".join(map(str, mat[i])) + "\n" for i in range(b))
    exp = "%.2f" % (brute03(a, b, mat) / b)
    check(f"Code03 a={a} b={b}", "Code03_RepairCar1.exe", data, exp)
    check(f"Code03 a={a} b={b}", "Code03_RepairCar2.exe", data, exp)

# ---------- Code04 航空路线：构造小图，校验"是合法往返"而不是死认一种输出 ----------
# 多解允许任意一种，所以用校验器：首尾同城、中间不重复、相邻有航线、先东后西
def check_route(exe, cities, flights, citylist, expect_num):
    data = f"{cities} {len(flights)}\n" + "".join(c + "\n" for c in citylist) \
           + "".join(a + " " + b + "\n" for a, b in flights)
    got = [x.strip() for x in run(exe, data).split("\n")]
    idx = {c: i for i, c in enumerate(citylist)}
    adj = set()
    for a, b in flights:
        adj.add((a, b)); adj.add((b, a))
    ok = True
    if got[0] != str(expect_num):
        ok = False
    seq = got[1:]
    if expect_num > 0:
        if len(seq) != expect_num + 1 or seq[0] != citylist[0] or seq[-1] != citylist[0]:
            ok = False
        elif len(set(seq[1:-1])) != expect_num - 1 or seq[0] in seq[1:-1]:
            ok = False
        else:
            for x, y in zip(seq, seq[1:]):
                if (x, y) not in adj:
                    ok = False
            pos = [idx[c] for c in seq]
            # 先一路向东到最东，再一路向西
            turn = pos.index(max(pos))
            if pos[:turn + 1] != sorted(pos[:turn + 1]) or \
               pos[turn:] != sorted(pos[turn:], reverse=True):
                ok = False
    print(("PASS " if ok else "FAIL ") + "Code04 | " + exe + " | got=" + " ".join(got))
    if not ok:
        fails.append("Code04 " + exe)

for exe in ("Code04_AirRoute1.exe", "Code04_AirRoute2.exe"):
    check_route(exe, 4, [("A", "B"), ("B", "D"), ("A", "C"), ("C", "D")],
                ["A", "B", "C", "D"], 4)
    check_route(exe, 2, [("A", "B")], ["A", "B"], 2)
    # 最东城市不可达 -> No Solution!
    data = "3 1\nA\nB\nC\nA B\n"
    check("Code04 最东不可达", exe, data, "No Solution!")

# ---------- Code05 餐巾计划：洛谷样例 + 构造 ----------
check("Code05 P1251 样例", "Code05_NapkinPlan1.exe", "3\n1 7 5\n11 2 2 3 1\n", 134)
check("Code05 P1251 样例", "Code05_NapkinPlan2.exe", "3\n1 7 5\n11 2 2 3 1\n", 134)
check("Code05 1天必买", "Code05_NapkinPlan1.exe", "1\n5\n3 1 2 2 1\n", 15)
check("Code05 1天必买", "Code05_NapkinPlan2.exe", "1\n5\n3 1 2 2 1\n", 15)

# ---------- Code06 最长k可重区间集：随机暴力 ----------
random.seed(7)
for t in range(6):
    n = random.randint(1, 7)
    k = random.randint(1, 3)
    ivs = []
    for _ in range(n):
        while True:
            l = random.randint(1, 8)
            r = random.randint(l + 1, 10)
            if (l, r) not in ivs:
                ivs.append((l, r))
                break
    data = f"{n} {k}\n" + "".join(f"{l} {r}\n" for l, r in ivs)
    exp = brute06(n, k, [x[0] for x in ivs], [x[1] for x in ivs])
    check(f"Code06 #{t} n={n} k={k}", "Code06_ChooseIntervals1.exe", data, exp)
    check(f"Code06 #{t} n={n} k={k}", "Code06_ChooseIntervals2.exe", data, exp)

# ---------- Code07 新生舞会：k=1 / k=2 手工算 ----------
check("Code07 k=1", "Code07_Prom1.exe", "1\n5\n3\n", "%.6f" % (5 / 3))
check("Code07 k=1", "Code07_Prom2.exe", "1\n5\n3\n", "%.6f" % (5 / 3))
# k=2：方案1 = (a11+a22)/(b11+b22) = (4+3)/(1+4) = 7/5；方案2 = (a12+a21)/(b12+b21) = 2/5
data07 = "2\n4 1\n1 3\n1 1\n4 4\n"
check("Code07 k=2", "Code07_Prom1.exe", data07, "%.6f" % max(7 / 5, 2 / 5))
check("Code07 k=2", "Code07_Prom2.exe", data07, "%.6f" % max(7 / 5, 2 / 5))

# ---------- Code08 收集：构造 ----------
# 1->2->3，点数 1 2 3，k=2：第一个人拿 6，第二个人 0
check("Code08 链3", "Code08_Collecting1.exe", "3 2 2\n1 2\n2 3\n1 2 3\n", 6)
check("Code08 链3", "Code08_Collecting2.exe", "3 2 2\n1 2\n2 3\n1 2 3\n", 6)
# 1->2、1->3 两条支路，k=2：两个人各走一支，全拿 = 1+5+4
check("Code08 分叉", "Code08_Collecting1.exe", "3 2 2\n1 2\n1 3\n1 5 4\n", 10)
check("Code08 分叉", "Code08_Collecting2.exe", "3 2 2\n1 2\n1 3\n1 5 4\n", 10)

# ---------- Code09 通信：暴力对齐 ----------
cases09 = [
    (2, 10, [1, 5]),
    (3, 10, [1, 5, 2]),
    (3, 3, [1, 100, 2]),
    (4, 7, [4, 1, 9, 3]),
    (5, 5, [10, 1, 5, 2, 8]),
]
for k, w, arr in cases09:
    data = f"{k} {w}\n" + " ".join(map(str, arr)) + "\n"
    exp = brute09(k, w, arr)
    check(f"Code09 k={k} w={w}", "Code09_Communication1.exe", data, exp)
    check(f"Code09 k={k} w={w}", "Code09_Communication2.exe", data, exp)

print()
print("FAILS:", len(fails))
for f in fails:
    print("  " + f)