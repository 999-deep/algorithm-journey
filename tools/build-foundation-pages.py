#!/usr/bin/env python3
"""为技能树中没有对应课程集数的 18 个知识节点生成可自学的详细讲义。"""
import html
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "notes" / "topics"
OUT.mkdir(parents=True, exist_ok=True)

TOPICS = [
    {
        "id": "zs-intro-warmup",
        "title": "试机题：先把输入输出跑顺",
        "essence": "试机题不考算法，考的是你能不能在比赛环境里完成“读入—计算—输出—提交”这条链路。",
        "when": "蓝桥省赛、校赛、复试机试的第一题，或者题目明确有多组数据、整行字符串、较大输入时。",
        "steps": [
            "先数清输入结构：有没有组数 T、每行几个数、字符串是否包含空格。",
            "固定一种读入方式：scanf/printf，或关闭同步的 cin/cout，不要两套混着用。",
            "第一版先原样输出样例，确认格式；再写计算逻辑。",
            "交之前用最小数据、最大数据、多组数据各跑一遍，检查空格、换行和清空。",
        ],
        "code": """int T;
scanf("%d", &T);
while (T--) {
    int a, b;
    scanf("%d%d", &a, &b);
    printf("%d\\n", a + b);
}""",
        "example": "A+B 的多组版本：先读 T，再循环 T 次读两个整数并输出和。把 T 改成“读到 EOF”只需要把 while 条件换成 scanf(...) != EOF。",
        "pitfalls": [
            "多组数据忘记清空 vector、map 或标记数组。",
            "cin >> 读不到空格；整行必须 getline，且前面有 >> 时先吃掉换行。",
            "最后多输出一个空格或换行，导致 PE/WA。",
        ],
        "links": [("洛谷 P1001 A+B", "https://www.luogu.com.cn/problem/P1001")],
    },
    {
        "id": "zs-intro-basics",
        "title": "从零开始：把题意翻译成代码",
        "essence": "省赛前几题通常只需要循环、判断、数组和函数；先把这四件事写顺，不要在语法上耗时间。",
        "when": "题目描述很长、规则很多，但数据范围很小；或者你读完题知道“要做什么”，却不知道怎么落成代码。",
        "steps": [
            "用一句话写出输入、输出和中间要维护的变量。",
            "先写主流程的伪代码，再给每个变量确定类型和初始值。",
            "用 n=1、n=2 的手算过程对照代码，确认下标和循环边界。",
            "把重复逻辑抽成函数，主函数只负责读入、调用和输出。",
        ],
        "code": """int n, sum = 0, mx = -1e9;
cin >> n;
for (int i = 0; i < n; i++) {
    int x; cin >> x;
    sum += x;
    mx = max(mx, x);
}
cout << sum << " " << mx << "\\n";""",
        "example": "读入 n 个数，求总和与最大值。先把 sum 初始化为 0、mx 初始化为很小，再循环读入；这是大量模拟题和统计题的主骨架。",
        "pitfalls": [
            "循环从 0 还是 1 开始、用 < 还是 <=，全文要统一。",
            "最大值初始化为 0，遇到全负数就错；应初始化为 -INF。",
            "变量没初始化、数组越界、把赋值 = 写成比较 ==。",
        ],
        "links": [("洛谷 P1001 A+B", "https://www.luogu.com.cn/problem/P1001")],
    },
    {
        "id": "zs-intro-arrays",
        "title": "数组基础：下标、边界和二维表",
        "essence": "数组是一段连续内存，靠下标随机访问；它是前缀和、差分、DP 和图论存储的底座。",
        "when": "需要按位置保存一组数、统计频次、做二维表格，或者为后面的前缀和/DP 建状态时。",
        "steps": [
            "先确定下标从 0 还是 1 开始；比赛常多开 5 个位置防越界。",
            "一维数组的有效范围是 0..n-1；二维数组先写清 a[i][j] 中 i、j 各代表什么。",
            "读入后先检查 n=0/1、全相同、最大最小值这些边界。",
            "需要反复求区间信息时，再考虑前缀和；不要一上来就套高级结构。",
        ],
        "code": """const int N = 100005;
int a[N], n;
cin >> n;
for (int i = 0; i < n; i++) cin >> a[i];

int mx = a[0], mn = a[0];
for (int i = 1; i < n; i++) {
    mx = max(mx, a[i]);
    mn = min(mn, a[i]);
}""",
        "example": "读入一维数组求最大值/最小值；二维题先画一张 3×3 的表，把行、列和下标的对应关系写出来，再写循环。",
        "pitfalls": [
            "a[n] 越界；有效下标只到 n-1。",
            "二维数组把行列写反，或者只开 n×n 却访问到 n。",
            "使用未初始化数组；全局数组默认 0，局部数组不会。",
        ],
        "links": [("洛谷 P1046 陶陶摘苹果", "https://www.luogu.com.cn/problem/P1046")],
    },
    {
        "id": "zs-intro-strings",
        "title": "字符串基础：怎么读、怎么数",
        "essence": "字符串题一半的坑在“怎么读”和“下标怎么算”，不是算法本身。",
        "when": "题目包含单词、整行文本、回文、字符统计、ISBN/日期格式等输入时。",
        "steps": [
            "先判断有没有空格：没有空格可以用 cin >> s；有空格必须 getline(cin, s)。",
            "前面刚用过 >> 时，先 getline 吃掉行末换行，再读整行。",
            "std::string 的有效下标是 0..size()-1；size() 是无符号数，和 int 比较先转 int。",
            "字符转数字用 s[i]-'0'，不要直接强转；大小写转换用 toupper/tolower。",
        ],
        "code": """string s;
getline(cin, s);
int letters = 0, digits = 0;
for (char c : s) {
    if (isalpha((unsigned char)c)) letters++;
    if (isdigit((unsigned char)c)) digits++;
}
cout << letters << " " << digits << "\\n";""",
        "example": "统计一行里字母和数字的个数。先 getline 读整行，再遍历每个字符；如果要读单词，改用 cin >> s。",
        "pitfalls": [
            "混用 cin >> 和 getline，读到空行。",
            "char 可能是负值，传给 isalpha 前转 unsigned char。",
            "把字符当整数时忘记减 '0' 或 'a'。",
        ],
        "links": [("洛谷 P5015 标题统计", "https://www.luogu.com.cn/problem/P5015")],
    },
    {
        "id": "zs-complexity",
        "title": "复杂度与基础：先看数据范围",
        "essence": "先看数据范围，再决定能不能用某个算法；复杂度是比赛里最早的剪枝。",
        "when": "读完题准备写代码之前，尤其是 n 很大、需要判断暴力会不会超时的时候。",
        "steps": [
            "把 n 代进去估：n≤20 想状压/爆搜；n≤5000 想 O(n²)；n≤2e5 想 O(n log n)；n≤1e7 想 O(n)。",
            "C++ 一秒大约 1e8 次简单操作；常数大的线段树、取模、map 要保守。",
            "多组数据要把总规模相加，不能只看单组。",
            "先写能过的朴素版，再根据超时位置换数据结构或优化。",
        ],
        "code": """// 常见对应关系
// n <= 20       : 2^n 爆搜 / 状压
// n <= 5000     : O(n^2)
// n <= 2e5      : O(n log n)
// n <= 1e7      : O(n)
// 1e8 次简单操作约 1 秒（常数因环境而异）""",
        "example": "n=1e5 时 O(n²) 是 1e10，必然超时；先想排序+双指针/二分/单调栈，把一次枚举压掉。",
        "pitfalls": [
            "忽略多组数据的清空和总规模。",
            "忽略递归常数、endl 刷新、map 的 log 因子。",
            "只算理论复杂度，不看内存：1e7 个 int 约 40MB。",
        ],
        "links": [("洛谷 P1177 排序", "https://www.luogu.com.cn/problem/P1177")],
    },
    {
        "id": "zs-recursion",
        "title": "递归与复杂度：只关心本层",
        "essence": "递归是把大问题交给同形状的小问题；写递归的关键是只关心“本层做什么”和“什么时候停”。",
        "when": "树、图、分治、回溯、记忆化搜索，以及任何“规模缩小但形状不变”的问题。",
        "steps": [
            "先写终止条件（空区间、叶子、n=0/1），再写本层拆分。",
            "假设子调用已经正确，只负责组合结果，不要在人脑里展开整棵树。",
            "画出递归树，数节点数和深度，判断是否重复计算、是否爆栈。",
            "有重复子问题时加记忆化；深度 1e5 以上改迭代或手动扩栈。",
        ],
        "code": """long long fib(int n) {
    if (n <= 1) return n;          // 终止条件
    return fib(n - 1) + fib(n - 2); // 本层组合
}
// 记忆化：把 fib 的结果存进 memo，避免指数级重复""",
        "example": "斐波那契的朴素递归是 O(2^n)，画出递归树会看到大量重复；加一个 memo 数组就变成 O(n)。",
        "pitfalls": [
            "漏终止条件，导致无限递归。",
            "重复子问题不记忆化，n=40 就可能超时。",
            "递归深度 1e5 以上不改成迭代，导致栈溢出。",
        ],
        "links": [("洛谷 P1036 选数", "https://www.luogu.com.cn/problem/P1036")],
    },
    {
        "id": "zs-simulation",
        "title": "模拟与枚举：把时间线写清楚",
        "essence": "模拟题不考巧解，考的是把题意拆成状态、操作和时间顺序，并且不漏边界。",
        "when": "题目描述了一个过程：机器人移动、排队、开关灯、日历、游戏规则，数据范围通常不大。",
        "steps": [
            "列出所有状态变量（位置、方向、分数、剩余次数），写清每步怎么变。",
            "按题目时间线循环，先处理操作再判终止；复杂规则先写伪代码。",
            "用最小样例手推一遍，和代码逐步对照。",
            "把所有边界写进代码：越界、转向、重复访问、结束条件。",
        ],
        "code": """int x = 0, y = 0;
int dx[4] = {1, 0, -1, 0};
int dy[4] = {0, 1, 0, -1};
int dir = 0;
for (char op : ops) {
    if (op == 'R') dir = (dir + 1) % 4;
    else if (op == 'L') dir = (dir + 3) % 4;
    else { x += dx[dir]; y += dy[dir]; }
}""",
        "example": "机器人按 R/L/F 指令移动：状态是坐标和方向，操作只有转向和前进；先写状态表，再写循环。",
        "pitfalls": [
            "操作顺序反了：先判终止还是先执行，要按题意。",
            "边界只判一边，或者方向数组和题意方向不一致。",
            "循环终止条件漏等号，导致多走/少走一步。",
        ],
        "links": [("洛谷 P1003 铺地毯", "https://www.luogu.com.cn/problem/P1003")],
    },
    {
        "id": "zs-bigint",
        "title": "高精度：按位存，按位算",
        "essence": "当结果超过 64 位（约 9e18）时，C++ 内置整数会溢出，需要自己按位存十进制。",
        "when": "题目出现 1000 位整数、大数加减乘、阶乘、斐波那契大数，且不能用 Python/Java 大整数时。",
        "steps": [
            "用 vector<int> 或 string 低位在前存，方便进位。",
            "加法从低位加到高位，carry 最后可能多一位；减法先比大小，再借位。",
            "乘法双层循环 c[i+j] += a[i]*b[j]，最后统一进位。",
            "输出前去掉前导零；结果为 0 时保留一个 0。",
        ],
        "code": """string add(string a, string b) {
    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());
    string c;
    int carry = 0;
    for (int i = 0; i < (int)max(a.size(), b.size()) || carry; i++) {
        int x = i < (int)a.size() ? a[i] - '0' : 0;
        int y = i < (int)b.size() ? b[i] - '0' : 0;
        int s = x + y + carry;
        c.push_back(char('0' + s % 10));
        carry = s / 10;
    }
    reverse(c.begin(), c.end());
    return c;
}""",
        "example": "两个 1000 位十进制数相加：反转成低位在前，逐位加并保留 carry，最后反转输出。",
        "pitfalls": [
            "前导零没去掉，或者结果为 0 时输出空串。",
            "减法没先比较大小，出现负数借位。",
            "乘法进位越界，数组没开够。",
        ],
        "links": [("洛谷 P1601 A+B Problem（高精）", "https://www.luogu.com.cn/problem/P1601")],
    },
    {
        "id": "zs-constructive",
        "title": "构造：找不变量，再填方案",
        "essence": "构造题不要求最优，只要求给出一组满足条件的方案；关键是找不变量和小规模规律。",
        "when": "题目说“输出任意一组满足条件的方案”“构造一个排列/矩阵/图”，通常没有固定答案。",
        "steps": [
            "先试 n=1,2,3，手写几组可行解，观察奇偶、位置、配对关系。",
            "把条件翻译成“每行/每列/相邻”的约束，找最容易满足的填法。",
            "写完先验证所有约束，再考虑 n 很小或无解的情况。",
            "如果构造失败，尝试从目标反推，或者先保证一半条件再补另一半。",
        ],
        "code": """// 例：输出 1..n 的一个排列，使相邻两数之和为奇数
// 奇数放一起、偶数放一起，再交替拼接即可
vector<int> odd, even;
for (int i = 1; i <= n; i++) (i % 2 ? odd : even).push_back(i);
// 先按题意拼接，最后写一个 checker 验证""",
        "example": "构造一个 n×n 矩阵，每行每列和相等：先填 1..n² 的自然顺序，再按题目要求交换行/列，最后用循环验证。",
        "pitfalls": [
            "只构造一半，剩下的位置没填。",
            "没输出无解情况，或者 n 很小时方案不成立。",
            "下标 0/1 混用，导致越界或漏一个位置。",
        ],
        "links": [("洛谷 P1010 幂次方", "https://www.luogu.com.cn/problem/P1010")],
    },
    {
        "id": "zs-graph-basic",
        "title": "图的存储与遍历：先存再走",
        "essence": "图由点和边组成；先决定怎么存，再决定怎么走。",
        "when": "出现“城市/车站/关系/网络”，需要从一点出发找连通块、路径、层数或依赖关系时。",
        "steps": [
            "稀疏图用邻接表 vector<vector<int>> g(n+1)；带权边存 {to,w}。",
            "DFS 用递归/栈，BFS 用队列；访问标记在入队/进入时打，避免重复。",
            "无向边建两次，有向边一次；1-index 还是 0-index 全文统一。",
            "图不连通时，外层再套一个 for 遍历所有未访问点。",
        ],
        "code": """vector<vector<int>> g(n + 1);
vector<int> vis(n + 1);
queue<int> q;
q.push(1); vis[1] = 1;
while (!q.empty()) {
    int u = q.front(); q.pop();
    for (int v : g[u]) {
        if (!vis[v]) { vis[v] = 1; q.push(v); }
    }
}""",
        "example": "给一张无向图，求 1 号点能到达多少个点：从 1 开始 BFS，访问标记在入队时打，最后数 vis=1 的个数。",
        "pitfalls": [
            "重边/自环导致重复计数；必要时去重。",
            "图不连通只从一个点开始，漏掉其他连通块。",
            "递归 DFS 深度大爆栈，改 BFS/迭代。",
        ],
        "links": [("洛谷 P5318 查找文献", "https://www.luogu.com.cn/problem/P5318")],
    },
    {
        "id": "zs-toposort",
        "title": "拓扑排序：有依赖就先入度",
        "essence": "拓扑排序解决“有先后依赖的任务排序”，也能判断有向图是否有环。",
        "when": "课程先修、任务依赖、编译顺序、DAG 上按顺序 DP 时。",
        "steps": [
            "统计每个点入度，入度 0 的点先入队。",
            "每次弹出 u，把 u 的所有后继入度减 1；减到 0 就入队。",
            "最后看入队数量是否等于 n；小于 n 说明有环。",
            "需要字典序最小时，把队列换成优先队列。",
        ],
        "code": """vector<int> indeg(n + 1), order;
queue<int> q;
for (int i = 1; i <= n; i++) if (!indeg[i]) q.push(i);
while (!q.empty()) {
    int u = q.front(); q.pop();
    order.push_back(u);
    for (int v : g[u]) if (--indeg[v] == 0) q.push(v);
}
bool dag = (int)order.size() == n;""",
        "example": "n 门课、m 条先修关系，输出任意合法学习顺序；如果 order 长度小于 n，说明先修关系成环。",
        "pitfalls": [
            "只处理一个连通块，忘记所有入度 0 的点都入队。",
            "重边导致入度重复扣减。",
            "队列空时误判完成，没有检查 order.size()。",
        ],
        "links": [("洛谷 P1113 杂务", "https://www.luogu.com.cn/problem/P1113")],
    },
    {
        "id": "zs-mst",
        "title": "最小生成树：用并查集选边",
        "essence": "最小生成树用 n-1 条边把所有点连起来且总权最小；核心是每次选不会成环的最小边。",
        "when": "修路、铺网线、连通所有点且总代价最小；或者判断图能否连通。",
        "steps": [
            "Kruskal：边按权排序，用并查集判断两端是否已连通；选够 n-1 条就停。",
            "Prim：从任一点开始，每次把连接已选集合的最小边加入；适合稠密图。",
            "图不连通时只能得到最小生成森林，要按题意判断无解。",
            "边权可能相同，排序后任选顺序不影响最小总权。",
        ],
        "code": """sort(edges.begin(), edges.end());
DSU dsu(n);
long long ans = 0; int cnt = 0;
for (auto [w, u, v] : edges) {
    if (dsu.find(u) == dsu.find(v)) continue;
    dsu.merge(u, v);
    ans += w;
    if (++cnt == n - 1) break;
}
if (cnt < n - 1) { /* 不连通 */ }""",
        "example": "n 个村庄修路，给出 m 条候选边和费用，求连通所有村庄的最小费用；排序后从小到大选，并查集判环。",
        "pitfalls": [
            "并查集忘记初始化，或路径压缩写错。",
            "选够 n-1 条还继续选，或者没判断不连通。",
            "无向边只建一次，导致图不完整。",
        ],
        "links": [("洛谷 P3366 最小生成树", "https://www.luogu.com.cn/problem/P3366")],
    },
    {
        "id": "zs-shortest-path",
        "title": "最短路：先看边权有没有负数",
        "essence": "最短路求两点间最小代价；选算法先看边权是否有负数、是单源还是多源。",
        "when": "路线规划、最少花费、最少换乘、网络延迟，以及图上的“最小代价”问题。",
        "steps": [
            "非负边单源：Dijkstra + 优先队列，dist 初始 INF，松弛成功才入队。",
            "有负边：Bellman-Ford/SPFA，还能判负环；不要用 Dijkstra。",
            "多源小图：Floyd 三重循环，dis[i][j]=min(dis[i][j],dis[i][k]+dis[k][j])。",
            "先确定起点、终点、边权类型，再选算法；不要背了模板就乱套。",
        ],
        "code": """vector<long long> dist(n + 1, INF);
priority_queue<pair<long long,int>,
               vector<pair<long long,int>>,
               greater<pair<long long,int>>> pq;
dist[s] = 0; pq.push({0, s});
while (!pq.empty()) {
    auto [d, u] = pq.top(); pq.pop();
    if (d != dist[u]) continue;
    for (auto [v, w] : g[u]) {
        if (dist[v] > d + w) {
            dist[v] = d + w;
            pq.push({dist[v], v});
        }
    }
}""",
        "example": "n 个点 m 条非负边，求 1 到 n 的最短距离；Dijkstra 每次取当前 dist 最小的点，松弛它的邻居。",
        "pitfalls": [
            "INF 加边权溢出；用 long long 且 INF 不要太大。",
            "Dijkstra 重复处理已出队点，忘记 if (d != dist[u]) continue。",
            "Floyd 把 k 写进最内层，或初始化 dis[i][i] 不为 0。",
        ],
        "links": [("洛谷 P4779 单源最短路径", "https://www.luogu.com.cn/problem/P4779")],
    },
    {
        "id": "zs-hash",
        "title": "哈希：把查找变成 O(1)",
        "essence": "哈希把字符串/大整数映射成一个小整数，用 O(1) 平均时间做查找和判重。",
        "when": "需要快速判断“出现过没有”、统计频次、比较子串，或者用 unordered_map 做计数时。",
        "steps": [
            "先判断需不需要有序：需要 lower_bound 用 map/set，不需要才用 unordered_*。",
            "字符串哈希常用多项式：h[i]=h[i-1]*base+s[i]；子串用前缀差乘逆元或预处理幂。",
            "比赛用双模数或自然溢出降低碰撞；unordered_map 可加随机盐防卡。",
            "需要极高性能时，手写哈希表或排序后二分。",
        ],
        "code": """unordered_map<string, int> cnt;
for (string s : words) cnt[s]++;

// 字符串前缀哈希（单模数示例）
const int B = 131, MOD = 1e9 + 7;
vector<long long> h(n + 1), p(n + 1);
p[0] = 1;
for (int i = 0; i < n; i++) {
    h[i + 1] = (h[i] * B + s[i]) % MOD;
    p[i + 1] = p[i] * B % MOD;
}""",
        "example": "统计 n 个字符串中出现次数最多的字符串：unordered_map 计数，再遍历取最大；如果要按字典序输出，改用 map。",
        "pitfalls": [
            "单模数被构造数据碰撞；重要题用双模数。",
            "子串哈希公式下标错，忘记乘 p[len]。",
            "unordered_map 被卡成 O(n)；必要时换 map 或加随机盐。",
        ],
        "links": [("洛谷 P3370 字符串哈希", "https://www.luogu.com.cn/problem/P3370")],
    },
    {
        "id": "zs-comb",
        "title": "排列组合与容斥：先分类再计数",
        "essence": "排列组合数清“选不选、排不排”；容斥处理“至少/至多”的并集。",
        "when": "计数方案数、路径数、子集数，或者题目出现“至少一个”“不能同时”“全集减去不满足”。",
        "steps": [
            "先判断顺序是否重要：排列 A(n,m)，组合 C(n,m)。",
            "组合数预处理阶乘和逆元：C(n,m)=fac[n]*ifac[m]*ifac[n-m]。",
            "容斥先画集合，答案=全集-不满足条件的并集，注意加减交替。",
            "模数不是质数时不能用费马逆元，改用 Pascal 或扩展欧几里得。",
        ],
        "code": """const int MOD = 1e9 + 7;
vector<long long> fac(n + 1), ifac(n + 1);
fac[0] = 1;
for (int i = 1; i <= n; i++) fac[i] = fac[i-1] * i % MOD;
auto qpow = [&](long long a, long long b) {
    long long r = 1;
    while (b) { if (b & 1) r = r * a % MOD; a = a * a % MOD; b >>= 1; }
    return r;
};
ifac[n] = qpow(fac[n], MOD - 2);
for (int i = n; i; i--) ifac[i-1] = ifac[i] * i % MOD;
auto C = [&](int n, int m) {
    if (m < 0 || m > n) return 0LL;
    return fac[n] * ifac[m] % MOD * ifac[n-m] % MOD;
};""",
        "example": "从 n 个数里选 m 个，问有多少种方案：直接 C(n,m)；如果要求“至少选一个特殊元素”，用 C(n,m)-C(n-1,m) 或容斥。",
        "pitfalls": [
            "模数不是质数时用费马逆元，结果错。",
            "n<m 没判，或者 fac 下标越界。",
            "容斥符号错：奇数个集合相交减，偶数个加。",
        ],
        "links": [("洛谷 P3807 卢卡斯定理", "https://www.luogu.com.cn/problem/P3807")],
    },
    {
        "id": "zs-prob-ev",
        "title": "概率与期望：用线性性拆开",
        "essence": "期望是“长期平均”，用线性性可以把复杂随机变量拆成多个简单变量相加。",
        "when": "题目问平均次数、平均得分、随机过程的期望，或者状态转移带概率。",
        "steps": [
            "先定义随机变量 X 表示什么，列出所有取值和概率。",
            "E[X]=Σx·P(x)；E[X+Y]=E[X]+E[Y] 不需要独立。",
            "有状态转移时设 E[i] 列方程，注意自环移项。",
            "概率要归一化；无穷期望要单独判断。",
        ],
        "code": """// 掷骰子，求第一次掷出 6 的期望次数
// E = 1 + (5/6)E  =>  E = 6
double p = 1.0 / 6;
double E = 1.0 / p;   // 几何分布期望

// 状态期望：E[i] = 1 + sum(P(i->j) * E[j])
// 有自环时把 P(i->i)*E[i] 移到左边""",
        "example": "一个迷宫有 n 个房间，每次等概率走到相邻房间，问从 1 到 n 的期望步数：设 E[i]，列方程后用高斯消元或按拓扑序递推。",
        "pitfalls": [
            "把不独立的事件当独立，直接乘概率。",
            "概率没归一化，或者漏掉某种情况。",
            "自环移项时符号写错，导致方程无解。",
        ],
        "links": [("洛谷 P4316 绿豆蛙的归宿", "https://www.luogu.com.cn/problem/P4316")],
    },
    {
        "id": "zs-mat",
        "title": "矩阵与快速幂：把递推压成 log",
        "essence": "矩阵乘法可以表示线性递推，快速幂把 O(n) 次转移压到 O(log n)。",
        "when": "递推式是线性的、n 很大（1e18），或者要同时维护多个状态量时。",
        "steps": [
            "把递推写成状态向量，构造转移矩阵 A，使 v[i+1]=A*v[i]。",
            "矩阵快速幂先建单位矩阵；乘法不满足交换律，顺序固定。",
            "取模在每次乘加后做，避免溢出。",
            "先手算前几项，和矩阵快速幂结果对拍。",
        ],
        "code": """struct Mat {
    long long a[2][2]{};
    Mat operator*(const Mat& b) const {
        Mat c;
        for (int i = 0; i < 2; i++)
            for (int k = 0; k < 2; k++)
                for (int j = 0; j < 2; j++)
                    c.a[i][j] = (c.a[i][j] + a[i][k] * b.a[k][j]) % MOD;
        return c;
    }
};
Mat mpow(Mat a, long long n) {
    Mat r; r.a[0][0] = r.a[1][1] = 1;
    while (n) { if (n & 1) r = r * a; a = a * a; n >>= 1; }
    return r;
}""",
        "example": "斐波那契 f(n)=f(n-1)+f(n-2)，构造 [[1,1],[1,0]]，求矩阵的 n-2 次幂，再乘初始向量 [f2,f1]。",
        "pitfalls": [
            "单位矩阵写成全 1，或者忘记初始化。",
            "矩阵乘顺序反了：A*B 不等于 B*A。",
            "负数取模没加 MOD，或者中间乘法溢出。",
        ],
        "links": [("洛谷 P3390 矩阵快速幂", "https://www.luogu.com.cn/problem/P3390")],
    },
    {
        "id": "zs-convex",
        "title": "凸包：把点围成最小凸多边形",
        "essence": "凸包是包围所有点的最小凸多边形；很多几何题先求凸包，再在凸包上做旋转卡壳或面积。",
        "when": "题目给出平面点集，要求外围轮廓、最远点对、最小周长/面积，或者判断点是否在多边形内。",
        "steps": [
            "点按 x 再按 y 排序，去重。",
            "Andrew：从左到右维护下凸壳，再从右到左维护上凸壳；叉积判断右转就弹栈。",
            "共线点按题意保留或去掉；最后得到的点按逆时针排列。",
            "浮点比较用 eps；能整数叉积就不要开根号。",
        ],
        "code": """struct P { double x, y; };
double cross(P a, P b, P c) {
    return (b.x-a.x)*(c.y-a.y) - (b.y-a.y)*(c.x-a.x);
}
vector<P> convexHull(vector<P> p) {
    sort(p.begin(), p.end(), [](P a, P b) {
        return a.x != b.x ? a.x < b.x : a.y < b.y;
    });
    p.erase(unique(p.begin(), p.end(), [](P a, P b) {
        return fabs(a.x-b.x) < 1e-9 && fabs(a.y-b.y) < 1e-9;
    }), p.end());
    vector<P> h;
    for (auto pt : p) {
        while (h.size() >= 2 && cross(h[h.size()-2], h.back(), pt) <= 0) h.pop_back();
        h.push_back(pt);
    }
    int lower = h.size();
    for (int i = p.size()-2; i >= 0; i--) {
        while ((int)h.size() > lower && cross(h[h.size()-2], h.back(), p[i]) <= 0) h.pop_back();
        h.push_back(p[i]);
    }
    h.pop_back();
    return h;
}""",
        "example": "给 n 个点，求凸包顶点数和周长：先 Andrew 求凸包，再按顺序累加相邻点距离。",
        "pitfalls": [
            "重复点没去重，导致凸包多出零长度边。",
            "所有点共线时凸包只剩两个点，按题意处理。",
            "叉积符号写反，或者浮点比较没用 eps。",
        ],
        "links": [("洛谷 P2742 二维凸包", "https://www.luogu.com.cn/problem/P2742")],
    },
]

PAGE = """<!doctype html>
<html lang="zh-CN"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>{title} · 蓝桥技能树补课讲义</title>
<link rel="stylesheet" href="../../assets/topic.css">
</head><body><div class="w">
<header class="masthead"><div class="masthead-inner">
<a class="brand" href="../../技能树.html"><span class="brand-mark">C++</span>算法通关之路</a>
<nav class="nav"><a href="../../技能树.html">技能树</a><a href="../../考试范围.html">考试范围</a><a href="../../路线.html">学习路线</a><a href="../../题库.html">题库</a></nav>
</div></header>
<section class="hero"><p class="eyebrow">无对应课程 · 自学补课</p><h1>{title}</h1><p>{essence}</p></section>
<article>
<h2>什么时候会用到</h2><p>{when}</p>
<h2>手写步骤</h2><ol>{steps}</ol>
{code}
<h2>拿一道题走一遍</h2><p>{example}</p>
<h2>学完到哪一步</h2><p>{gap}</p>
<h2>易错点</h2><ul>{pitfalls}</ul>
<div class="links"><a href="../../技能树.html">← 回技能树</a><a href="../../考试范围.html">看省赛/国赛/复试范围</a>{links}</div>
</article>
<footer>这是技能树的“无课程节点”补课讲义，不冒充左神原课；先把步骤和模板写熟，再用节点里的题单验收。</footer>
</div></body></html>"""

GAPS = {
    "zs-intro-warmup": "这页的目标是能独立完成输入输出和调试；节点里的三题都是入门题，做完应该比较顺。如果还会卡，只练读入方式和边界，不要提前看算法。",
    "zs-intro-basics": "这页覆盖循环、判断、数组和函数，节点里的洛谷入门题与两道蓝桥省赛题可以直接做；如果蓝桥题读起来卡，先按“输入—模拟—输出”拆成三段，不要硬想整题。",
    "zs-intro-arrays": "这页覆盖一维/二维数组、下标和边界，节点里的题以数组扫描为主，正常可以顺利做；日期统计这种题多一步“把日期转成数字”，先手算再写循环。",
    "zs-intro-strings": "这页覆盖读入、遍历和字符统计，节点里的标题统计、ISBN、单词数都够用；LQ 聚合如果卡，先按题意把字符串拆成字段，再逐段处理。",
    "zs-complexity": "这页只给“看范围选复杂度”的判断框架，不替代具体算法。节点里的 01 串熵、类斐波那契循环数需要枚举/剪枝，做之前先估操作数；如果超时，先换枚举对象，不是背更多模板。",
    "zs-recursion": "这页够做递归定义、DFS 入口和简单回溯；节点里的“红黑树”“数字接龙”含复杂模拟/搜索，不是学完递归就无压力，建议先做前面的递归题，再把这俩当挑战。",
    "zs-simulation": "这页够写规则清晰的时间线模拟；节点里的“劲舞团”“产值调整”细节多，建议先写状态表再写代码，做完用样例和极端数据对拍。模拟题的压力通常来自漏规则，不是算法难度。",
    "zs-bigint": "这页够做加减和基础乘法；节点里的 R 格式是“高精度 + 格式/小数”综合，先把整数部分写对，再处理小数位。A*B 如果超时，检查是否用了 O(n²) 的双层循环和进位。",
    "zs-constructive": "这页给构造题的基本检查流程；节点里的 XR-2、XR-4 是构造性质题，难度明显高于“平方差”“可分解的正整数”，不要要求自己学完一页就全顺。先做后两题找规律，再回来看前两题。",
    "zs-graph-basic": "这页够做邻接表、DFS/BFS、连通块和网格遍历；节点里的 Trick or Treat 是基环树/函数图，单靠 BFS 不够，先做信息传递和扫地机器人，再补基环树。",
    "zs-toposort": "这页够做 Kahn 拓扑、判环和 DAG 上的简单递推；节点里的“车站分级”“神经网络”会把拓扑和分层/DP 结合，先写拓扑序，再在序上做第二遍。",
    "zs-mst": "这页只到 Kruskal/Prim 和连通性判断；节点里的“严格次小生成树”需要 LCA/倍增，属于进阶，不要学完本页就硬刚。先做模板和 Building Roads，再补次小生成树。",
    "zs-shortest-path": "这页覆盖 Dijkstra、Floyd 和负权判断；节点里的 Johnson 全源最短路需要势能和负权处理，本页没有展开，先做弱化版/标准版，再单独补 Johnson。",
    "zs-hash": "这页够做 unordered_map 计数、判重和字符串前缀哈希；节点里的两道蓝桥题更偏“哈希 + 题意转换”，先想清楚 key 是什么，再写哈希。",
    "zs-comb": "这页只到阶乘逆元求组合数；节点里的卢卡斯定理用于模数较小、n 很大的情况，本页没有展开，先做组合数问题，再补 Lucas。",
    "zs-prob-ev": "这页只到期望定义、线性性和简单方程；节点里的“随机树”“换教室”是期望 DP/树形 DP，难度高于本页，先做红包和甲壳虫，再补期望 DP。",
    "zs-mat": "这页够做矩阵乘法、快速幂和线性递推；节点里的“矩阵求逆”需要高斯-约当，本页没有展开，先做模板和数列加速，再补求逆。",
    "zs-convex": "这页只到 Andrew 凸包和叉积；节点里的“最佳包裹”“信用卡凸包”需要旋转卡壳或几何变换，先做模板和围栏，再补进阶。",
}


def main():
    for t in TOPICS:
        steps = "".join(f"<li>{html.escape(x)}</li>" for x in t["steps"])
        pitfalls = "".join(f"<li>{html.escape(x)}</li>" for x in t["pitfalls"])
        code = ""
        if t.get("code"):
            code = ('<h2>模板 / 代码</h2><pre><code>' + html.escape(t["code"]) +
                    '</code></pre><div class="note">先理解每一行的作用，再默写；不要只复制。</div>')
        links = "".join(f'<a href="{u}" target="_blank" rel="noopener">{html.escape(title)}</a>'
                        for title, u in t.get("links", []))
        page = PAGE.format(
            title=html.escape(t["title"]),
            essence=html.escape(t["essence"]),
            when=html.escape(t["when"]),
            steps=steps,
            code=code,
            example=html.escape(t["example"]),
            gap=html.escape(GAPS.get(t["id"], "这页覆盖基础模型和模板；节点里的进阶题如果卡住，先补对应前置节点，不要硬刚。")),
            pitfalls=pitfalls,
            links=links,
        )
        path = OUT / f"foundation-{t['id']}.html"
        path.write_text(page, encoding="utf-8")
    print(f"wrote {len(TOPICS)} foundation pages to {OUT}")


if __name__ == "__main__":
    main()