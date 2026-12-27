#!/usr/bin/env python3
"""合并省赛/国赛为一张技能树，并补充左神 135 集内未系统覆盖的国赛专题。"""
import json
from pathlib import Path

from tree_primers import PRIMERS

ROOT = Path(__file__).resolve().parents[1]
BASE = ROOT / "assets" / "lanqiao-skill-tree.json"
OUT = ROOT / "assets" / "lanqiao-skill-tree-merged.json"


def problem(title, url, required=True, note="", hint=""):
    platform = "luogu"
    if "leetcode" in url:
        platform = "leetcode"
    elif "lanqiao" in url:
        platform = "lanqiao"
    key = ""
    if platform == "luogu":
        key = url.rstrip("/").rsplit("/", 1)[-1]
    elif platform == "lanqiao":
        key = url.rstrip("/").split("/")[-2] if "/learning" in url else ""
    elif platform == "leetcode":
        key = url.rstrip("/").split("/")[-1]
    return {
        "title": title,
        "url": url,
        "platform": platform,
        "key": key,
        "required": required,
        "note": note,
        "hint": hint,
    }


def lp(pid):
    return f"https://www.luogu.com.cn/problem/{pid}"


NEW_NODES = [
    {
        "id": "zs-cpp-intro",
        "domain": "intro",
        "name": "C++ 入门",
        "prereqs": ["zs-prep"],
        "tags": ["cpp", "syntax", "入门", "语法", "变量", "循环", "数组", "函数", "指针", "结构体", "vector", "string", "sort", "机试", "输入输出", "map", "set", "stack", "queue", "priority_queue", "二叉树", "类"],
        "summary": "从第一行 main 讲起，零基础补齐蓝桥/机试和 408 手写代码都要用的 C++ 语法，并覆盖《C++ 速成（机试）》15 讲全部内容：类型、分支循环、数组、vector、string、四种输入格式、函数递归与回溯、结构体、sort 与二分、map/set、栈队列堆、链表、二叉树、类与运算符重载、位运算，附 408 类 C 写法对照。",
        "key": "先能独立写出并跑通小程序，再去看左神课；每节代码自己默写一遍，408 与机试的写法差异看第二十一节对照表。",
        "problems": [
            problem("【深基2.例5】苹果采购", lp("P5703"), note="入门 · 整数输入与乘法", hint="读入两个整数 a、b，输出 a * b。"),
            problem("【深基2.例8】再分肥宅水", lp("P5706"), note="入门 · 小数与输出格式", hint="t 毫升分给 n 人，每人 t/n 保留三位小数；每人 2 个杯子，共 2*n 个。"),
            problem("【深基2.例7】数字反转", lp("P5705"), note="入门 · string 读入与倒序输出", hint="把带小数的数当字符串读入，从后往前输出。"),
            problem("【深基2.练习2】三角形面积", lp("P5708"), note="入门 · double 与 sqrt", hint="海伦公式：先求半周长 p，再开方，输出保留一位小数。"),
            problem("【模板】排序", lp("P1177"), note="机试 · sort", hint="读入 n 个数，sort 后按空格输出。"),
        ],
    },
    {
        "id": "zs-stl",
        "domain": "intro",
        "name": "STL 容器与常用接口",
        "prereqs": ["zs-prep"],
        "tags": ["stl", "vector", "map", "set", "priority_queue", "容器"],
        "summary": "系统补齐 vector、string、map、set、queue、priority_queue 的常用接口、复杂度与迭代器失效场景。左神课默认你会用，蓝桥国赛却几乎每题都用得到。",
        "key": "先选容器再写代码：要有序用 map/set，要堆用 priority_queue，要频繁插删用 list；别在循环里反复拷贝大容器。",
        "problems": [
            problem("【模板】堆", lp("P3378"), note="补充专题 · 优先队列", hint="priority_queue 默认大根堆；小根堆写 greater<int>。"),
            problem("LRU 缓存", "https://leetcode.cn/problems/lru-cache/", note="补充专题 · 哈希+双向链表", hint="map 存 key 到链表迭代器，get/put 都要把节点移到头部。"),
            problem("合并 K 个升序链表", "https://leetcode.cn/problems/merge-k-sorted-lists/", note="补充专题 · 优先队列", hint="堆里放每个链表当前头节点，弹出后补下一个。"),
            problem("合并果子", lp("P1090"), note="补充专题 · 优先队列", hint="每次取最小的两堆合并，堆维护。"),
        ],
    },
    {
        "id": "zs-cpp-cheatsheet",
        "domain": "intro",
        "name": "C++ 常用写法速查",
        "prereqs": ["zs-prep"],
        "tags": ["cheatsheet", "cpp", "syntax", "速查", "语法", "输入输出", "模拟", "数组", "字符串"],
        "summary": "把入门到普及阶段最常用的 C++ 写法按动作整理成做题字典：输入输出、数值处理、枚举循环、统计最值、判断流程、数组、模拟题、字符串和防坑清单。卡壳时按动作查一行，不用刷一题才攒一条。",
        "key": "做题卡在语法就按动作查模板；交题前扫一遍初值、边界、溢出、浮点和输出格式。",
        "problems": [
            problem("小玉买文具", lp("P1421"), note="入门速查 · 整十/整百换算", hint="先把元化成角，再用除法算能买几支。"),
            problem("买铅笔", lp("P1909"), note="入门速查 · 向上取整", hint="每种包装分别算需要几盒：(n + 每盒支数 - 1) / 每盒支数，再乘单价取最小。"),
            problem("津津的储蓄计划", lp("P1089"), note="入门速查 · 模拟与整百存储", hint="逐月：先加 300 再减预算；整百部分存起来，年末按 1.2 结算；钱不够输出 -月份。"),
            problem("不高兴的津津", lp("P1085"), note="入门速查 · 循环与最值", hint="记录每天总时长；严格大于当前最大值才更新位置，保证同长取最早一天。"),
        ],
    },
    {
        "id": "zs-debug-cheatsheet",
        "domain": "intro",
        "name": "对拍与调试速查",
        "prereqs": ["zs-cpp-cheatsheet"],
        "tags": ["debug", "duipai", "wa", "re", "tle", "对拍", "调试", "查错"],
        "summary": "把 WA/RE/TLE 的排查顺序、打印调试、随机数据对拍和边界测试清单整理成一页；出错时照着走，不用靠感觉乱改。",
        "key": "先看错误类型缩小范围，再测边界、打印中间量；还找不到就写暴力对拍，第一组反例立刻保存下来分析。",
        "problems": [
            problem("【模板】排序", lp("P1177"), note="对拍练习 · sort vs 冒泡", hint="正解 sort，暴力冒泡；随机小数组对拍，覆盖 n=0/1 和重复值。"),
            problem("逆序对", lp("P1908"), note="对拍练习 · 归并 vs 双重循环", hint="答案用 long long；相等元素不算逆序对。"),
            problem("【深基13.例1】查找", lp("P2249"), note="对拍练习 · lower_bound vs 线性", hint="lower_bound 后检查 *it == x，注意输出下标从 1 开始。"),
            problem("合并果子", lp("P1090"), note="对拍练习 · 小根堆 vs 每轮排序", hint="答案用 long long；只有一堆时输出 0。"),
        ],
    },
    {
        "id": "zs-math-cheatsheet",
        "domain": "math",
        "name": "数学公式与取模速查",
        "prereqs": ["zs-cpp-cheatsheet"],
        "tags": ["math", "mod", "gcd", "prime", "组合数", "快速幂", "数学", "取模"],
        "summary": "把省赛常用的 gcd/lcm、质数判断与筛法、因数枚举、快速幂、组合数、负数取模、long long 防溢出和几何小公式整理成速查页；卡壳查公式，不用刷题硬攒。",
        "key": "先判断是否取模：减法补正、乘法先提升 long long；质数从 2 起、lcm 先除后乘、组合数逆元只在模质数时用费马。",
        "problems": [
            problem("【模板】快速幂", lp("P1226"), note="数学速查 · 快速幂", hint="二进制拆分指数，乘法取模用 __int128；p=1 时输出 0。"),
            problem("【深基7.例2】质数筛", lp("P5736"), note="数学速查 · 质数判断/筛法", hint="1 和 0 不是质数；循环条件用 1LL*i*i<=x。"),
            problem("最大公约数和最小公倍数问题", lp("P1029"), note="数学速查 · gcd/lcm", hint="设 P=x*a, Q=x*b，则 a*b=y/x 且 gcd(a,b)=1；y 不能整除 x 直接输出 0。"),
        ],
    },
    {
        "id": "zs-discretization",
        "domain": "basics",
        "name": "离散化与区间合并",
        "prereqs": ["zs-sort"],
        "tags": ["discretization", "interval-merge", "离散化", "区间合并"],
        "summary": "把 1e9 的值域压到 n 级别；按左端点排序合并重叠/相邻区间。扫描线、树状数组、并查集题的前置。",
        "key": "先排序去重再 lower_bound；区间合并按左端点排序，维护当前右端点，注意包含和相邻。",
        "problems": [
            problem("程序自动分析", lp("P1955"), note="补充专题 · 离散化+并查集", hint="先按相等合并，再检查不等是否矛盾；下标要离散化。"),
            problem("火烧赤壁", lp("P1496"), note="补充专题 · 区间合并", hint="按左端点排序，右端点取 max；相邻区间可合并。"),
            problem("合并区间", "https://leetcode.cn/problems/merge-intervals/", note="补充专题 · 区间合并", hint="排序后比较当前左端点和上一段右端点。"),
        ],
    },
    {
        "id": "zs-scanline",
        "domain": "ds-adv",
        "name": "扫描线",
        "prereqs": ["zs-segtree", "zs-prefix-sum"],
        "tags": ["scanline", "rectangle-union", "扫描线", "矩形面积并"],
        "summary": "用一条扫描线从左到右扫矩形，线段树维护 y 方向被覆盖的长度；求面积并、周长并。",
        "key": "进边 +1、出边 -1；线段树维护 cover 次数和有效长度，统计答案用相邻 x 的差乘当前覆盖长度。",
        "problems": [
            problem("【模板】扫描线 & 矩形面积并", lp("P5490"), note="补充专题 · 面积并", hint="y 坐标离散化；线段树区间是离散化后的段，不是点。"),
            problem("矩形周长 Picture", lp("P1856"), note="补充专题 · 周长并", hint="周长 = 每次覆盖长度变化 + 竖直边段数变化 × 高度差。"),
            problem("矩形面积 II", "https://leetcode.cn/problems/rectangle-area-ii/", note="补充专题 · 面积并", hint="坐标压缩后逐格判断覆盖，适合小数据；大数据用扫描线。"),
        ],
    },
    {
        "id": "zs-scc",
        "domain": "graph",
        "name": "强连通分量与割点桥",
        "prereqs": ["zs-graph-basic", "zs-toposort"],
        "tags": ["scc", "tarjan", "cut-vertex", "bridge", "强连通", "割点", "桥"],
        "summary": "Tarjan 求强连通分量、割点、桥；缩点后把有环图转成 DAG，再做拓扑/DP。",
        "key": "dfn/low 时间戳 + 栈内标记；割点条件 low[v] >= dfn[u]，桥条件 low[v] > dfn[u]，注意根节点特判。",
        "problems": [
            problem("【模板】缩点", lp("P3387"), note="补充专题 · SCC+拓扑DP", hint="Tarjan 缩点后建 DAG，点权合并，按拓扑序求最大路径。"),
            problem("【模板】割点（割顶）", lp("P3388"), note="补充专题 · 割点", hint="根节点需有两个及以上子树才是割点。"),
            problem("炸铁路", lp("P1656"), note="补充专题 · 桥", hint="按编号顺序输出桥；判 low[v] > dfn[u]。"),
        ],
    },
    {
        "id": "zs-bipartite",
        "domain": "graph",
        "name": "二分图与匈牙利算法",
        "prereqs": ["zs-graph-basic"],
        "tags": ["bipartite", "hungarian", "matching", "二分图", "最大匹配"],
        "summary": "二分图染色判奇环、最大匹配（匈牙利）、最小点覆盖与最大独立集。",
        "key": "染色冲突说明有奇环；匈牙利每次 DFS 要清空 vis，匹配失败时尝试让原配改配。",
        "problems": [
            problem("【模板】二分图最大匹配", lp("P3386"), note="补充专题 · 匈牙利", hint="左部每个点跑一次增广；vis 标记右部点。"),
            problem("矩阵游戏", lp("P1129"), note="补充专题 · 匹配建模", hint="把行和列看成二分图，黑点连边，判断是否有完美匹配。"),
            problem("判断二分图", "https://leetcode.cn/problems/is-graph-bipartite/", note="补充专题 · 染色", hint="BFS/DFS 给相邻点染相反颜色。"),
        ],
    },
    {
        "id": "zs-flow",
        "domain": "graph",
        "name": "网络流基础",
        "prereqs": ["zs-bipartite"],
        "tags": ["network-flow", "dinic", "min-cut", "网络流", "最大流", "最小割"],
        "summary": "最大流 Dinic、最小割、二分图匹配的网络流建模；蓝桥国赛偶有建图题。",
        "key": "BFS 分层，DFS 只走 level+1；反向边容量要加对，当前弧优化别漏。",
        "problems": [
            problem("【模板】网络最大流", lp("P3376"), note="补充专题 · Dinic", hint="先 BFS 建层次图，再 DFS 多路增广。"),
            problem("飞行员配对方案问题", lp("P2756"), note="补充专题 · 二分图建流", hint="源点连左部、左连右、右连汇点，容量 1。"),
            problem("奶牛的电信", lp("P1345"), note="补充专题 · 最小割", hint="拆点：入点连出点容量 1，原边容量 INF，求最小割。"),
        ],
    },
    {
        "id": "zs-euler",
        "domain": "graph",
        "name": "欧拉路径",
        "prereqs": ["zs-graph-basic"],
        "tags": ["euler-path", "hierholzer", "欧拉路径", "欧拉回路"],
        "summary": "欧拉回路/路径的度数判定与 Hierholzer 算法，按字典序输出路径。",
        "key": "无向图奇度点只能 0 或 2 个；有向图入度出度差满足起点/终点条件；DFS 回退时入栈，最后倒序输出。",
        "problems": [
            problem("【模板】欧拉路径", lp("P7771"), note="补充专题 · 有向图", hint="先判连通和度数，再贪心走最小出边，回退入栈。"),
            problem("骑马修栅栏", lp("P2731"), note="补充专题 · 无向图", hint="边按编号排序，Hierholzer 输出字典序最小路径。"),
        ],
    },
    {
        "id": "zs-hld",
        "domain": "ds-adv",
        "name": "树链剖分",
        "prereqs": ["zs-tree-problem", "zs-segtree"],
        "tags": ["hld", "heavy-light", "树链剖分", "重链剖分"],
        "summary": "重链剖分把树上路径拆成 O(log n) 段，配合线段树维护路径/子树信息。",
        "key": "两遍 DFS 求 size/heavy/top/dfn；路径操作时比较 top 深度往上跳，子树区间是 dfn[u]..dfn[u]+size[u]-1。",
        "problems": [
            problem("【模板】轻重链剖分/树链剖分", lp("P3384"), note="补充专题 · 路径+子树", hint="路径跳链，子树连续区间；取模别漏。"),
            problem("树的统计", lp("P2590"), note="补充专题 · 路径查询", hint="线段树维护区间和/最大值，路径查询拆成多条重链。"),
        ],
    },
    {
        "id": "zs-sqrt",
        "domain": "ds-adv",
        "name": "分块与莫队",
        "prereqs": ["zs-prefix-sum", "zs-binary-search"],
        "tags": ["sqrt-decomposition", "mo", "分块", "莫队"],
        "summary": "分块、莫队、根号分治；用 O(sqrt n) 的代价平衡修改与查询。",
        "key": "块大小取 sqrt(n)；莫队按左端点块、右端点奇偶排序，减少指针移动。",
        "problems": [
            problem("教主的魔法", lp("P2801"), note="补充专题 · 分块", hint="整块打 tag + 块内排序，边角暴力。"),
            problem("HH的项链", lp("P1972"), note="补充专题 · 莫队/树状数组", hint="离线按右端点排序，树状数组维护每种颜色最后出现位置。"),
            problem("小Z的袜子", lp("P1494"), note="补充专题 · 莫队", hint="维护区间内每种颜色数量，答案用组合数化简。"),
        ],
    },
    {
        "id": "zs-persistent",
        "domain": "ds-adv",
        "name": "可持久化线段树",
        "prereqs": ["zs-segtree"],
        "tags": ["persistent", "chairman-tree", "可持久化", "主席树"],
        "summary": "可持久化线段树（主席树）维护历史版本、静态区间第 k 小。",
        "key": "只复制修改路径上的节点；区间第 k 小用 root[r]-root[l-1] 的左右子树大小判断。",
        "problems": [
            problem("【模板】可持久化线段树 2", lp("P3834"), note="补充专题 · 区间第k小", hint="先离散化，按前缀建版本，查询时两版本相减。"),
            problem("【模板】可持久化线段树 1", lp("P3919"), note="补充专题 · 历史版本", hint="单点修改复制路径；查询从对应 root 往下走。"),
        ],
    },
    {
        "id": "zs-geo-basic",
        "domain": "geo",
        "name": "计算几何基础",
        "prereqs": ["zs-prep"],
        "tags": ["geometry", "cross-product", "计算几何", "向量", "线段相交"],
        "summary": "向量点积/叉积、线段相交、多边形面积、最近点对；凸包之前的必备基础。",
        "key": "点积判垂直/夹角，叉积判方向/面积；浮点比较用 eps，面积用鞋带公式。",
        "problems": [
            problem("多边形的面积", lp("P1183"), note="补充专题 · 鞋带公式", hint="按顶点顺序叉积求和取绝对值再除以 2。"),
            problem("平面最近点对", lp("P1429"), note="补充专题 · 分治", hint="按 x 分治，合并时只检查中线附近带状区域。"),
            problem("矩形重叠", "https://leetcode.cn/problems/rectangle-overlap/", note="补充专题 · 区间判交", hint="两个矩形投影到 x/y 轴都相交才重叠。"),
        ],
    },
    {
        "id": "zs-sg",
        "domain": "math",
        "name": "博弈 SG 函数",
        "prereqs": ["zs-game"],
        "tags": ["sg", "nim", "game-theory", "SG", "Nim"],
        "summary": "公平组合游戏、SG 函数、Nim 与 anti-Nim；把复杂游戏拆成独立子游戏。",
        "key": "SG = mex(后继 SG)；多堆异或非零先手赢；anti-Nim 要特判每堆都为 1。",
        "problems": [
            problem("【模板】Nim 游戏", lp("P2197"), note="补充专题 · Nim", hint="所有堆石子数异或和不为 0 先手必胜。"),
            problem("高手过招", lp("P2575"), note="补充专题 · 阶梯博弈", hint="按行拆成独立阶梯博弈，求每行 SG 再异或。"),
        ],
    },
    {
        "id": "zs-suffix",
        "domain": "strings",
        "name": "后缀数组",
        "prereqs": ["zs-string-algo"],
        "tags": ["suffix-array", "lcp", "后缀数组", "height"],
        "summary": "后缀数组、height 数组、LCP；处理子串排名、不同子串数、最长重复子串。",
        "key": "倍增排序 sa；height[i]=LCP(sa[i],sa[i-1])；不同子串数 = n(n+1)/2 - sum(height)。",
        "problems": [
            problem("【模板】后缀排序", lp("P3809"), note="补充专题 · SA", hint="倍增 + 基数排序，注意第二关键字为空补 0。"),
            problem("字符加密", lp("P4051"), note="补充专题 · 循环同构", hint="把串复制一遍接在后面，跑 SA 后取前 n 个后缀。"),
        ],
    },
    {
        "id": "zs-dp-opt",
        "domain": "dp",
        "name": "DP 优化：单调队列与斜率",
        "prereqs": ["zs-dp-knapsack", "zs-monotonic"],
        "tags": ["dp-optimization", "monotonic-queue", "slope-trick", "DP优化", "斜率优化"],
        "summary": "单调队列优化、斜率优化、决策单调性；把 O(n^2) 转移压到 O(n) 或 O(n log n)。",
        "key": "先写朴素转移，再整理成只依赖 j 的项；单调队列维护候选下标，斜率优化维护下/上凸壳。",
        "problems": [
            problem("宝物筛选", lp("P1776"), note="补充专题 · 单调队列多重背包", hint="按重量余数分组，队列维护 dp[j]-k*v 的最大值。"),
            problem("玩具装箱", lp("P3195"), note="补充专题 · 斜率优化", hint="展开平方项，把 j 相关量看成点，维护下凸壳。"),
            problem("滑动窗口", lp("P1886"), note="补充专题 · 单调队列复习", hint="队列存下标，保证值单调和窗口范围。"),
        ],
    },
    {
        "id": "zs-date-time",
        "domain": "basics",
        "name": "日期与时间计算",
        "prereqs": ["zs-intro-basics", "zs-simulation"],
        "tags": ["date", "time", "leap-year", "日期", "时间", "闰年"],
        "summary": "蓝桥 B 组省赛高频：闰年判定、年月日合法性、日期差、星期推算、24 小时制时间换算。真题里常和枚举、回文、模拟结合。左神课没有单独成节，这里补齐。",
        "key": "先把“每个月多少天”和闰年规则写死；日期加减统一转成“从某天起第几天”或逐日枚举，时间统一转成秒再换算。",
        "problems": [
            problem("顺子日期", "https://www.lanqiao.cn/problems/2096/learning/", note="2022 省赛 B · 枚举/日期", hint="平年 365 天逐日枚举；月日补两位，检查相邻两位差 1。"),
            problem("日期统计", "https://www.lanqiao.cn/problems/3492/learning/", note="2023 省赛 B · 日期枚举", hint="先枚举 19000101–19001231 的合法日期，再在 100 个数里按位匹配 8 位子序列。"),
            problem("回文日期", lp("P2010"), note="日期+回文 · 枚举", hint="枚举年份构造回文日期，再检查是否合法且落在区间内。"),
        ],
    },
    {
        "id": "zs-radix",
        "domain": "basics",
        "name": "进制转换",
        "prereqs": ["zs-intro-basics"],
        "tags": ["radix", "base", "binary", "进制", "九进制", "转换"],
        "summary": "蓝桥 B 组省赛的送分/中档题常客：十进制与任意进制互转、按权展开、短除法取余、字符与数值映射。常和枚举、贪心、回文结合。左神课没有单独成节，这里补齐。",
        "key": "k 进制转十进制用按权展开；十进制转 k 进制用短除法倒着取余；超过 10 的位用 A–F 映射，输出前检查前导零。",
        "problems": [
            problem("九进制转十进制", "https://www.lanqiao.cn/problems/2095/learning/", note="2022 省赛 B · 按权展开", hint="从高位到低位：ans = ans * 9 + digit。"),
            problem("穿越时空之门", "https://www.lanqiao.cn/problems/19701/learning/", note="2024 省赛 B · 枚举/进制", hint="把数转成不同进制后统计各位数字和；注意 1 不是质数、进制至少为 2。"),
            problem("X 进制减法", "https://www.lanqiao.cn/problems/2108/learning/", note="2022 省赛 B · 贪心/进制", hint="每一位的进制取 max(该位两数数字+1, 2)，再从高位向低位做带权减法。"),
        ],
    },
]


# 补充专题里，左神课真正讲到的，优先挂课程集数；没有对应集数的，才保留“补充专题”并提供详细讲义。
EXTRA_EPISODES = {
    "zs-discretization": [48],
    "zs-scanline": [115],
    "zs-scc": [189, 190, 193],
    "zs-flow": [208, 209, 210, 211, 212],
    "zs-euler": [188],
    "zs-hld": [161, 162],
    "zs-sqrt": [172, 173, 174, 175, 176, 177, 178, 179],
    "zs-persistent": [157, 158],
    "zs-sg": [95, 96],
    "zs-dp-opt": [127, 128, 129, 130, 131, 132],
}

EXTRA_DETAILS = {
    "zs-cpp-intro": "notes/topics/foundation-zs-cpp-intro.html",
    "zs-stl": "notes/topics/stl.html",
    "zs-cpp-cheatsheet": "notes/topics/foundation-zs-cpp-cheatsheet.html",
    "zs-debug-cheatsheet": "notes/topics/foundation-zs-debug-cheatsheet.html",
    "zs-math-cheatsheet": "notes/topics/foundation-zs-math-cheatsheet.html",
    "zs-bipartite": "notes/topics/bipartite.html",
    "zs-suffix": "notes/topics/suffix-array.html",
    "zs-geo-basic": "notes/topics/geometry.html",
    "zs-date-time": "notes/topics/foundation-zs-date-time.html",
    "zs-radix": "notes/topics/foundation-zs-radix.html",
}


NODE_KEYS = {
    "zs-prep": "先固定 C++17 编译命令、对拍脚本和调试输出，后面所有题都靠这套流程。",
    "zs-intro-warmup": "试机题只练输入输出和边界，先把 scanf/printf 或 cin 加速写顺。",
    "zs-intro-basics": "循环、判断、数组、函数四件事写熟，别在语法上耗时间。",
    "zs-intro-arrays": "一维/二维数组的下标范围和边界是主要失分点。",
    "zs-intro-strings": "char 数组与 std::string 的读入方式不同，注意空格和换行。",
    "zs-cpp-intro": "从 main 骨架、类型、循环、数组、函数讲到机试输入格式、vector、string、sort、map/set、栈队列堆、链表、二叉树、类与重载；每节代码先跑通再默写，408 写法看第二十一节对照表。",
    "zs-cpp-cheatsheet": "按动作查输入输出、数值、枚举、统计、数组、模拟、字符串模板；交题前扫一遍防坑清单。",
    "zs-debug-cheatsheet": "按错误类型缩小范围；测边界、打印中间量、写暴力对拍，第一组反例保存下来分析。",
    "zs-math-cheatsheet": "取模先补正、乘法先提升 long long；gcd/lcm、质数、快速幂、组合数按模板套。",
    "zs-io": "数据大时用 scanf/printf 或关闭同步；读整行用 getline。",
    "zs-complexity": "先估数据范围再选算法，1e8 是 C++ 的常见上限。",
    "zs-metaprogram": "打表适合状态少、预处理贵的题；先算清表的大小。",
    "zs-recursion": "递归先写终止条件，再写本层；深度大时改迭代或扩栈。",
    "zs-simulation": "把题意拆成状态和操作，按时间顺序模拟，别漏边界。",
    "zs-bigint": "高精度按低位到高位存，注意进位、借位和前导零。",
    "zs-constructive": "构造题先找不变量，再用小数据试规律。",
    "zs-sort": "排序题常考稳定性、比较函数和归并求逆序对。",
    "zs-greedy": "贪心要能说明交换论证；不确定时先对拍。",
    "zs-binary-search": "二分看单调性，边界用左闭右开或统一模板。",
    "zs-binary-answer": "答案二分要写可验证的 check，注意最大最小值的取整。",
    "zs-bit": "位运算优先级低，记得加括号；lowbit 用于树状数组。",
    "zs-linked-list": "链表题先画指针，改指针前保存 next。",
    "zs-stack-queue": "括号匹配、表达式求值、BFS 都靠这两种结构。",
    "zs-heap-hash": "堆维护极值，哈希做 O(1) 查找；注意哈希冲突和清空。",
    "zs-linked-adv": "快慢指针找环/中点，反转链表要保存后继。",
    "zs-ds-design": "先列操作和复杂度，再决定用数组、哈希还是双向链表。",
    "zs-prefix-sum": "前缀和做区间查询，差分做区间修改；二维同理。",
    "zs-sliding-window": "窗口扩展/收缩条件写清楚，别漏重复元素计数。",
    "zs-monotonic": "单调栈找左右第一个更大/更小，单调队列维护窗口最值。",
    "zs-tree-traverse": "前中后序与层序的递归/迭代写法都要熟。",
    "zs-tree-adv": "树形题先想子树信息能否合并，再想是否需要换根。",
    "zs-backtracking": "回溯先画决策树，剪枝条件要保证不丢解。",
    "zs-morris": "Morris 用线索指针省空间，改指针后要恢复。",
    "zs-tree-problem": "LCA、树的直径、树上差分是树上问题的三件套。",
    "zs-dp-intro": "先定义状态，再写转移，最后确定遍历顺序和初值。",
    "zs-dp-sequence": "子数组/子序列要区分连续与否，LIS 有 O(n log n) 写法。",
    "zs-dp-knapsack": "01 背包倒序，完全背包正序，多重背包可二进制拆分。",
    "zs-dp-interval": "区间 DP 按长度从小到大枚举，注意断点范围。",
    "zs-dp-tree": "树形 DP 先算儿子再合并到父亲，注意选/不选的状态。",
    "zs-dp-bitmask": "状压先看 n≤20，用二进制位表示集合，预处理合法转移。",
    "zs-dp-digit": "数位 DP 记位置、限制、前导零和题目需要的状态。",
    "zs-dp-opt-observe": "先写朴素 DP，再观察决策单调性或可用数据结构优化。",
    "zs-dp-summary": "把 DP 按状态维度分类，总结常见优化套路。",
    "zs-dsu": "路径压缩+按秩合并；带权并查集要维护到根的距离。",
    "zs-graph-basic": "邻接表存图，DFS/BFS 标记访问，注意重边和自环。",
    "zs-toposort": "拓扑排序判 DAG，队列为空时还有环。",
    "zs-mst": "Kruskal 按边权排序+并查集；Prim 适合稠密图。",
    "zs-shortest-path": "Dijkstra 不能有负边，SPFA 可判负环，Floyd 多源。",
    "zs-graph-search": "连通块、二分图染色、割点桥都从 DFS 时间戳出发。",
    "zs-trie": "前缀树按字符建节点，查询和插入同路走。",
    "zs-hash": "字符串哈希用双模数或自然溢出，注意子串区间公式。",
    "zs-string-algo": "KMP 的 next 是前缀函数，Manacher 处理回文半径。",
    "zs-math-basic": "快速幂、gcd、质数筛是数论题的地基。",
    "zs-number-theory": "质因子分解、约数个数、同余方程按题型选工具。",
    "zs-comb": "组合数预处理阶乘和逆元，容斥先画韦恩图。",
    "zs-prob-ev": "期望按定义列式，常用全期望公式和线性性。",
    "zs-mat": "矩阵快速幂优化线性递推，注意单位矩阵和取模。",
    "zs-game": "公平组合游戏看 SG；先手必败当且仅当异或和为 0。",
    "zs-gauss": "高斯消元化成上三角，注意无解/无穷解判断。",
    "zs-bit-index": "树状数组支持单点改/前缀查，区间改要差分。",
    "zs-segtree": "线段树把区间信息合并，懒标记下传顺序不能错。",
    "zs-sparse-table": "ST 表 O(1) 查静态区间最值，倍增预处理。",
    "zs-majority": "多数投票只能找候选，是否过半还要再验一次。",
    "zs-convex": "凸包用 Andrew 或 Graham，注意共线点和重复点。",
    "zs-date-time": "先写每个月的天数和闰年函数；日期比较转成 YYYYMMDD 或“第几天”，别硬算跨月。",
    "zs-radix": "k 进制转十进制按权展开，十进制转 k 进制短除取余后倒序；超过 9 的位用字母。",
}

# 统一成首页同一套四级范围：省赛核心 / 国赛核心 / 国赛选学 / 复试·拔高。
# 分类依据：第十五届蓝桥杯软件赛知识点大纲（B 组 = C 组 + B 组中级）
# + 2020–2026 省赛 B 组 / 2022–2025 国赛 B 组真题；不是官方对省赛/国赛的硬切分。
LEVEL_LABEL = {
    "province": "省赛核心",
    "national": "国赛核心",
    "course": "国赛选学",
    "extra": "竞赛拔高",
}

SCOPE_OVERRIDE = {
    # 入门 / 基础：省赛高频或必备
    "zs-prep": "province", "zs-intro-warmup": "province", "zs-intro-basics": "province",
    "zs-intro-arrays": "province", "zs-intro-strings": "province", "zs-stl": "province",
    "zs-cpp-intro": "province",
    "zs-cpp-cheatsheet": "province",
    "zs-debug-cheatsheet": "province", "zs-math-cheatsheet": "province",
    "zs-io": "province", "zs-complexity": "province", "zs-metaprogram": "province",
    "zs-recursion": "province", "zs-simulation": "province", "zs-bigint": "province",
    "zs-constructive": "province", "zs-sort": "province", "zs-greedy": "province",
    "zs-binary-search": "province", "zs-binary-answer": "province", "zs-bit": "province",
    "zs-date-time": "province", "zs-radix": "province",
    # 数据结构与经典算法
    "zs-linked-list": "province", "zs-stack-queue": "province", "zs-heap-hash": "province",
    "zs-linked-adv": "province", "zs-ds-design": "course", "zs-prefix-sum": "province",
    "zs-sliding-window": "province", "zs-monotonic": "province", "zs-tree-traverse": "province",
    "zs-tree-adv": "province", "zs-backtracking": "province", "zs-morris": "course",
    "zs-tree-problem": "province", "zs-dp-intro": "province", "zs-dp-sequence": "province",
    "zs-dp-knapsack": "province", "zs-dp-interval": "province", "zs-dp-tree": "national",
    "zs-dp-bitmask": "province", "zs-dp-digit": "national", "zs-dp-opt-observe": "province",
    "zs-dp-summary": "national", "zs-dsu": "province", "zs-graph-basic": "province",
    "zs-toposort": "province", "zs-mst": "province", "zs-shortest-path": "province",
    "zs-graph-search": "province", "zs-discretization": "province",
    # 字符串 / 数学 / 进阶数据结构
    "zs-trie": "national", "zs-hash": "national", "zs-string-algo": "national",
    "zs-math-basic": "province", "zs-number-theory": "province", "zs-comb": "province",
    "zs-prob-ev": "province", "zs-mat": "course", "zs-game": "course", "zs-gauss": "course",
    "zs-bit-index": "national", "zs-segtree": "national", "zs-sparse-table": "province",
    "zs-majority": "course", "zs-convex": "course", "zs-geo-basic": "province",
    "zs-dp-opt": "course", "zs-scanline": "course", "zs-scc": "course",
    "zs-bipartite": "course", "zs-euler": "course", "zs-sg": "course",
    # A 组 / 研究生大纲或院校复试向
    "zs-flow": "extra", "zs-hld": "extra", "zs-sqrt": "extra",
    "zs-persistent": "extra", "zs-suffix": "extra",
}


def main():
    base = json.loads(BASE.read_text(encoding="utf-8"))
    national = base["presets"]["national"]
    province_ids = {n["id"] for n in base["presets"]["province"]["nodes"]}
    merged = []
    for i, n in enumerate(national["nodes"]):
        merged.append({
            "id": n["id"],
            "domain": n["domain"],
            "name": n["name"],
            "prereqs": n.get("prereqs", []),
            "tags": n.get("tags", []),
            "episodes": n.get("episodes", []),
            "problems": n.get("problems", []),
            "level": "province" if n["id"] in province_ids else "national",
            "summary": "",
            "key": NODE_KEYS.get(n["id"], "先理解模型，再用题单检验；注意边界和复杂度。"),
            "order": i,
        })
    existing = {n["id"] for n in merged}
    for j, n in enumerate(NEW_NODES):
        assert n["id"] not in existing, n["id"]
        item = dict(n)
        item["episodes"] = EXTRA_EPISODES.get(n["id"], [])
        item["level"] = "course" if item["episodes"] else "extra"
        if n["id"] in EXTRA_DETAILS:
            item["detail"] = EXTRA_DETAILS[n["id"]]
        item["order"] = 100 + j
        if n["id"] == "zs-stl":
            item["order"] = 1.5
        elif n["id"] == "zs-cpp-intro":
            item["order"] = 0.3
        elif n["id"] == "zs-cpp-cheatsheet":
            item["order"] = 0.5
        elif n["id"] == "zs-debug-cheatsheet":
            item["order"] = 4.6
        elif n["id"] == "zs-math-cheatsheet":
            item["order"] = 47.5
        elif n["id"] == "zs-discretization":
            item["order"] = 12.5
        elif n["id"] == "zs-geo-basic":
            item["order"] = 58.5
        elif n["id"] == "zs-date-time":
            item["order"] = 9.5
        elif n["id"] == "zs-radix":
            item["order"] = 16.5
        merged.append(item)

    for n in merged:
        assert n["id"] in SCOPE_OVERRIDE, f"缺少范围覆盖：{n['id']} {n['name']}"
        n["level"] = SCOPE_OVERRIDE[n["id"]]
        assert n["level"] in LEVEL_LABEL, (n["id"], n["level"])

    ids = {n["id"] for n in merged}
    for n in merged:
        for p in n["prereqs"]:
            assert p in ids, (n["id"], p)
        assert n["domain"] in {d["id"] for d in national["domains"]}, n["id"]
        for p in n["problems"]:
            p.setdefault("hint", "")
        if n["id"] in PRIMERS:
            n["primer"] = PRIMERS[n["id"]]
        if not n.get("episodes") and "detail" not in n:
            page = ROOT / "notes" / "topics" / f"foundation-{n['id']}.html"
            if page.exists():
                n["detail"] = f"notes/topics/{page.name}"
        if not n.get("episodes") and "primer" not in n:
            raise RuntimeError(f"缺少知识铺垫：{n['id']} {n['name']}")

    # 拓扑校验 + 最长前置链深度
    depth = {}
    indeg = {n["id"]: len(n["prereqs"]) for n in merged}
    children = {n["id"]: [] for n in merged}
    by_id = {n["id"]: n for n in merged}
    for n in merged:
        for p in n["prereqs"]:
            children[p].append(n["id"])
    queue = [n["id"] for n in merged if indeg[n["id"]] == 0]
    for nid in queue:
        depth[nid] = 0
    head = 0
    while head < len(queue):
        u = queue[head]
        head += 1
        for v in children[u]:
            depth[v] = max(depth.get(v, 0), depth[u] + 1)
            indeg[v] -= 1
            if indeg[v] == 0:
                queue.append(v)
    if len(queue) != len(merged):
        raise RuntimeError("技能树存在环")
    for n in merged:
        n["depth"] = depth[n["id"]]

    out = {
        "meta": {
            "title": "蓝桥技能树",
            "merged": True,
            "base": "左神《算法通关之路》前 135 集 + 蓝桥真题 + 补充国赛专题",
            "count": len(merged),
        },
        "domains": national["domains"],
        "nodes": merged,
    }
    OUT.write_text(json.dumps(out, ensure_ascii=False, indent=1), encoding="utf-8")
    counts = {k: sum(1 for n in merged if n["level"] == k) for k in LEVEL_LABEL}
    print(f"wrote {OUT} ({OUT.stat().st_size} bytes)")
    print("nodes", len(merged), counts, "max depth", max(depth.values()))


if __name__ == "__main__":
    main()