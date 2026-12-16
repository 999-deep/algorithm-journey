from lecture_lib import S

TOPICS = [
{
    "id": "stl",
    "file": "stl.html",
    "eyebrow": "补充专题 · 无对应课程集数",
    "title": "STL 容器与常用接口：比赛里的现成工具箱",
    "essence": "STL 不是万能模板，而是帮你省时间的标准容器与算法。会选 vector/queue/priority_queue/set/map，会用 sort、lower_bound、unique，写题速度会快一倍。",
    "toc": True,
    "sections": [
        S("一、STL 是什么，什么时候该用", p=[
            "STL 是 C++ 自带的标准模板库，里面最常用的有两块：容器（存一组数据的结构）和算法（排序、查找等函数）。它们已经处理好扩容、排序和内存，不需要你手写。",
            "但 STL 不是越高级越好：数组能解决的就用数组，需要队列/堆/有序字典时再换容器。每个容器都有时间常数和内存开销，选错可能比手写还慢。"
        ], table={"head": ["需求", "容器/函数", "关键复杂度"], "rows": [
            ["动态数组", "vector", "随机访问 O(1)，尾部插入均摊 O(1)"],
            ["先进先出", "queue / deque", "push/pop O(1)"],
            ["后进先出", "stack", "push/pop O(1)"],
            ["每次取最大/最小", "priority_queue（堆）", "push/pop O(log n)，查看堆顶 O(1)"],
            ["有序集合/去重", "set", "插入/查询 O(log n)"],
            ["有序映射/计数", "map", "插入/查询 O(log n)"],
            ["无序快速查", "unordered_map / unordered_set", "平均 O(1)"],
            ["排序/去重/二分", "sort/unique/lower_bound", "O(n log n) / O(n)"]
        ]}),
        S("二、vector：最常用的动态数组", p=[
            "vector 可以随元素数量自动扩容，适合事先不知道长度、或者需要动态加删容器。支持下标访问和范围 for 遍历。",
            "常用操作：push_back 尾插、pop_back 尾删、size 大小、empty 判空、clear 清空、resize 改大小、begin/end 首尾迭代器。",
            "二维 vector：`vector<vector<int>> g(n+1);` 相当于邻接表，每个 g[u] 是一个可变长数组。注意 vector< vector<int> > 开大的二维数组比静态二维数组内存开销大。"
        ], code=r"""#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<int> a;
    a.push_back(3);
    a.push_back(1);
    a.push_back(2);
    sort(a.begin(), a.end());            // 1 2 3
    a.erase(unique(a.begin(), a.end()), a.end()); // 去重
    for (int x : a) cout << x << ' ';
    vector<vector<int>> g(5);            // 邻接表
    g[1].push_back(2);
    return 0;
}"""),
        S("三、栈、队列与堆", p=[
            "stack：后进先出，只有 push/pop/top，没有遍历。适合括号匹配、撤销、单调栈。",
            "queue：先进先出，push/pop/front/back。适合 BFS、滑动窗口（deque 双端队列可首尾操作）。",
            "priority_queue：每次取出最大元素（默认大根堆）；改成小根堆写 `priority_queue<int, vector<int>, greater<int>>`。适合 Dijkstra、合并果子、动态取最值。",
            "注意：priority_queue 不能遍历，也不能直接删除指定元素，只能取堆顶。"
        ], code=r"""stack<int> st;
st.push(1); st.push(2);
cout << st.top() << '\n'; // 2
st.pop();

queue<int> q;
q.push(1); q.push(2);
cout << q.front() << '\n'; // 1
q.pop();

priority_queue<int> mx; // 大根堆
priority_queue<int, vector<int>, greater<int>> mn; // 小根堆
mx.push(3); mx.push(9); mn.push(3); mn.push(9);
cout << mx.top() << ' ' << mn.top() << '\n'; // 9 3"""),
        S("四、有序集合 set 与映射 map", p=[
            "set 自动去重+从小到大排序，常用操作 insert、erase、find、count、lower_bound。multiset 允许重复元素（删一个用 erase(find(x))）。",
            "map 是键值对字典，按 key 排序。常见写法：`map<string, int> mp; mp[\"apple\"]++;`。访问不存在的 key 会自动插入 0；只想查询别插入用 find。",
            "lower_bound(x) 返回第一个 ≥x 的位置；upper_bound(x) 返回第一个 >x 的位置。找不到返回 end()。"
        ], code=r"""set<int> s;
s.insert(3); s.insert(1); s.insert(3); // {1,3}
auto it = s.lower_bound(2);
if (it != s.end()) cout << *it << '\n'; // 3

map<string, int> mp;
mp["b"] = 2;
mp["a"]++; // 自动插入 a=0 再 +1
for (auto& [key, val] : mp) cout << key << ':' << val << '\n';

// 不想自动插入：用 find
auto it2 = mp.find("c");
if (it2 == mp.end()) cout << "not found\n";"""),
        S("五、算法函数：sort、二分、去重", p=[
            "sort(a.begin(), a.end()) 默认升序；降序用 greater<int>() 或自定义比较函数。比较函数返回 a 是否应排在 b 前面，严格弱序（不能写 <=）。",
            "unique 只把相邻重复元素移到末尾并返回新结尾（不改变容器大小），所以必须配合 erase 才真正删除。",
            "二分查找：在升序数组上用 lower_bound/upper_bound；如果手写，注意循环条件是 `l <= r` 还是 `l < r`，统一模板。",
            "next_permutation(a.begin(), a.end()) 生成下一个字典序排列，枚举全排列时先 sort 再 do-while。"
        ], code=r"""vector<pair<int,int>> v;
sort(v.begin(), v.end(), [](auto& a, auto& b) {
    if (a.first != b.first) return a.first < b.first;
    return a.second < b.second;
});

int pos = lower_bound(v.begin(), v.end(), make_pair(2, 0)) - v.begin();
// 在升序数组上二分查找第一个 >= x 的下标

vector<int> a = {3,1,1,2,2};
sort(a.begin(), a.end());
a.erase(unique(a.begin(), a.end()), a.end()); // 1 2 3"""),
        S("六、输入输出与常见坑", ul=[
            "关同步：`ios::sync_with_stdio(false); cin.tie(nullptr);` 后 cin/cout 接近 scanf/printf 速度。",
            "按值遍历 map 时用 `for (auto& [k,v] : mp)` 避免拷贝；但不要在遍历时 erase，需先记录后删除。",
            "vector 的 size() 是无符号，倒序遍历要转 `int`。",
            "priority_queue 默认是大根堆，求最短路/合并果子要小根堆。",
            "clear() 对 vector 不清内存容量，但会清元素；多组数据用全新的 vector 或 clear 都行。"
        ])
    ],
    "problems": [
        ("排序", "https://www.luogu.com.cn/problem/P1177", [
            "模板题：给 n 个数排序，n≤10^5。",
            "建模：读入 vector<int>，sort 升序输出。",
            "坑点：用了 cin 就关同步；数字间留空格，末尾不要多空格；不要用冒泡 O(n²)。"
        ]),
        ("合并果子", "https://www.luogu.com.cn/problem/P1090", [
            "题意：每次合并两堆果子，代价是两堆重量和，求总代价最小。",
            "建模：贪心每次取最小的两堆：小根堆 priority_queue`<int, vector<int>, greater<int>>`；弹出两个相加，累加答案，再把新堆压回，直到只剩一堆。",
            "坑点：初始优先级队列要把所有输入都 push；答案用 long long（n 到 10^4、重量到 10^5 时总和可能超过 int）。"
        ]),
        ("查找", "https://www.luogu.com.cn/problem/P2249", [
            "题意：给一个升序数组和若干询问，找每个数第一次出现的下标。",
            "建模：读入后直接 lower_bound(a.begin(), a.end(), x)；若找到且等于 x 输出下标+1，否则 -1。",
            "坑点：lower_bound 返回第一个 ≥x 的位置，要检查 `it != end && *it == x`。"
        ])
    ],
    "pitfalls": [
        "sort 比较函数写了 `<=` → 相等元素不满足严格弱序，可能运行错误 → 写成 `<`。",
        "unique 后没 erase → 去重没生效 → 用 erase(unique(...), end()) 一次写完。",
        "priority_queue 想取最小值却用默认 → 默认大根堆 → 写 greater<int> 小根堆。",
        "map 用 [] 查询不存在的 key → 自动插入导致答案/大小变化 → 查询用 find 或 count。",
        "遍历容器时执行 erase → 迭代器失效 → 先收集要删的，再删或写 it = erase(it)。"
    ],
    "selfcheck": [
        ("vector 去重的标准两行是什么？", "sort 后 `a.erase(unique(a.begin(), a.end()), a.end())`。"),
        ("priority_queue 默认是大根堆还是小根堆？", "大根堆，堆顶最大；小根堆需第三个模板参数 greater<int>。"),
        ("set 和 unordered_set 的区别？", "set 有序，O(log n)；unordered_set 无序，平均 O(1)，最坏可能退化。"),
        ("lower_bound 返回的是什么？", "第一个不小于目标值的位置（迭代器）；找不到返回 end()。")
    ],
    "links": [("洛谷 P1177 排序", "https://www.luogu.com.cn/problem/P1177"), ("洛谷 P1090 合并果子", "https://www.luogu.com.cn/problem/P1090"), ("洛谷 P2249 查找", "https://www.luogu.com.cn/problem/P2249")]
},
{
    "id": "bipartite",
    "file": "bipartite.html",
    "eyebrow": "补充专题 · 无对应课程集数",
    "title": "二分图与匈牙利算法：把配对变成增广路",
    "essence": "二分图是能把点分成左右两半、每条边都跨两边的图。最大匹配问题（尽量多配对）用匈牙利算法不断找增广路；网格/棋盘类模型也常转成二分图匹配。",
    "toc": True,
    "sections": [
        S("一、什么是二分图", p=[
            "把图的所有点分成两个集合 L 和 R，使每条边都连接一个 L 点和一个 R 点，这样的图叫二分图。典型例子：男生和女生之间的好感关系、任务和机器、行与列。",
            "等价判定：一个图是二分图 ⇔ 它不含奇数长度的环。为什么？在二分图中沿边走颜色一定交替，走奇数步回到起点要求同色，矛盾；反之可以 BFS 二染色。"
        ], code=r"""bool isBipartite(vector<vector<int>>& g) {
    int n = g.size();
    vector<int> color(n, -1);
    queue<int> q;
    for (int s = 0; s < n; s++) {
        if (color[s] != -1) continue;
        color[s] = 0; q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : g[u]) {
                if (color[v] == -1) {
                    color[v] = color[u] ^ 1;
                    q.push(v);
                } else if (color[v] == color[u]) return false;
            }
        }
    }
    return true;
}"""),
        S("二、匹配与增广路", p=[
            "匹配：选出若干条边，使任意两条边没有公共端点；每个点最多连一条被选中的边。最大匹配：边数最多的匹配。",
            "如果一条路径从一个未匹配的左点出发，经过“非匹配边—匹配边—非匹配边—…”交替出现，最后到达一个未匹配的右点，这条路径叫增广路。沿增广路把边状态取反（非匹配变匹配，匹配变非匹配），匹配数正好增加 1。",
            "匈牙利算法（Kuhn）：对每个左点 u 尝试找增广路。DFS 搜索右点 v：若 v 还没匹配，或 v 原来的左匹配 can 可以换到别的右点，就把 v 让给 u。记录 vis[v] 防止本次搜索重复访问同一个右点。"
        ], code=r"""int n, m, E;                // 左 n 个点，右 m 个点
vector<int> g[N];           // 只存左到右的边
int matchR[M];               // matchR[v] = 与右点 v 匹配的左点，0 表示未匹配
bool vis[M];

bool dfs(int u) {
    for (int v : g[u]) {
        if (vis[v]) continue;
        vis[v] = true;
        if (matchR[v] == 0 || dfs(matchR[v])) {
            matchR[v] = u;
            return true;
        }
    }
    return false;
}

int hungarian() {
    int res = 0;
    for (int u = 1; u <= n; u++) {
        fill(vis, vis + m + 1, false);
        if (dfs(u)) res++;
    }
    return res;
}"""),
        S("三、手推匹配过程", p=[
            "左点 1 连右点 a,b；左点 2 连右点 a；左点 3 连右点 b。",
            "u=1：先看 a，未匹配 → matchR[a]=1。u=2：看 a，已匹配给 1，尝试 dfs(1)：1 的另一个右点 b 未匹配，于是 matchR[b]=1，matchR[a]=2。u=3：看 b，已匹配给 1，尝试 dfs(1)：a 已匹配给 2，dfs(2) 只有 a 且 vis[a] 已访问，失败；1 无法挪动，u=3 失败。",
            "最终匹配数 2：1-b，2-a。u=3 不是算法错了，而是最大匹配真的只能 2。",
            "复杂度：O(V·E)，每个左点做一次 DFS，每次最多遍历所有边。n,m 到 2000、边数几万时可能吃紧；更大的图用 Hopcroft-Karp（BFS 分层 + DFS 多路增广），复杂度 O(E√V)。"
        ]),
        S("四、常见建模：把题翻译成左右配对", ul=[
            "棋盘/矩阵类：每个格子放棋子且同行同列不能重复 → 行作为左点、列作为右点，可放位置连边，最大匹配就是最多能放几个车/棋子。",
            "人与任务分配：一个人可做多个任务，每个任务需要一个人 → 人左、任务右，最大匹配即最多完成任务数。",
            "网格黑白染色：障碍/格子相邻关系常按 (x+y)%2 分成两类，把网格图变成二分图，再用匹配/最小点覆盖。",
            "如果题目问“至少删掉多少个点破坏所有边”，在二分图中等于最大匹配数（König 定理：最大匹配 = 最小点覆盖）。"
        ]),
        S("五、常见变式与注意", p=[
            "带权匹配（每个配对有收益，求最大权）不是匈牙利算法，需要 KM 算法或费用流；蓝桥国赛偶尔出现，属于更高阶。",
            "如果图不是二分图，不能直接套匈牙利；先二分染色检查。",
            "多重匹配/容量限制：一侧点可以匹配多个对象时，把点拆成多个点或转网络流。",
            "题目要求字典序或其他方案时，匈牙利只给出一种最大匹配，不一定最优；按题意调整搜索顺序或加贪心。"
        ])
    ],
    "problems": [
        ("二分图最大匹配", "https://www.luogu.com.cn/problem/P3386", [
            "模板题：n 个左点，m 个右点，e 条左到右的边，求最大匹配数。",
            "建模：直接套匈牙利；邻接表只存左到右的边。",
            "坑点：每次 DFS 前清 vis；点下标从 1 开始；n,m≤500，O(VE) 足够。"
        ]),
        ("矩阵游戏", "https://www.luogu.com.cn/problem/P1129", [
            "题意：给 n×n 的 0/1 矩阵，每次可以交换两行，问能否通过交换使主对角线全为 1。",
            "建模：把行看作左点、列看作右点，a[i][j]=1 就连边 i→j。交换行等价于给每一行选一个不同列上的 1，即要求存在完美匹配（匹配数 = n）。",
            "坑点：多组数据要清空邻接表和 match 数组；n≤200，匈牙利 O(n^3) 可过。"
        ])
    ],
    "pitfalls": [
        "每次 DFS 忘记清空 vis → 增广路探索不完整 → 每次调用 hungarian 循环内 fill vis。",
        "matchR 只记录右点、忘记更新导致匹配冲突 → 在找到增广路后立即 matchR[v]=u。",
        "对非二分图直接跑匈牙利 → 图可能不是二分结构，找增广路理论不成立 → 先二染色。",
        "把“最小点覆盖”误当最大独立集 → 二分图中最大匹配=最小点覆盖，最大独立集=顶点数-最小点覆盖。",
        "多组数据没有清空 g / matchR → 上一组残留 → 每组重新初始化数组。"
    ],
    "selfcheck": [
        ("二分图的等价判定是什么？", "图中不含奇环（可用 BFS/DFS 二染色判断）。"),
        ("增广路是指什么路径？", "从非匹配左点出发，非匹配边与匹配边交替，到非匹配右点结束的路径。"),
        ("匈牙利算法复杂度是多少？", "O(V·E)，每个左点做一次 DFS。"),
        ("二分图中最大匹配与最小点覆盖的关系？", "两者数量相等（König 定理）。")
    ],
    "links": [("洛谷 P3386 二分图最大匹配", "https://www.luogu.com.cn/problem/P3386"), ("洛谷 P1129 矩阵游戏", "https://www.luogu.com.cn/problem/P1129")]
},
{
    "id": "suffix-array",
    "file": "suffix-array.html",
    "eyebrow": "补充专题 · 无对应课程集数",
    "title": "后缀数组：把所有后缀按字典序排好",
    "essence": "后缀数组 sa[i] 表示第 i 小的后缀起点，配合 LCP 数组，可以 O(1) 查询任意两后缀的最长公共前缀，解决重复子串、不同子串数、子串比较等问题。",
    "toc": True,
    "sections": [
        S("一、后缀数组在解决什么", p=[
            "字符串 s 的后缀 s[i..n-1] 有 n 个。后缀数组 sa 把这 n 个后缀按字典序从小到大排列，sa[i] 是排名第 i 的后缀的起始位置（0-index）。",
            "直接给每个后缀排序要 O(n² log n)（每个比较 O(n)），n 到 2×10^5 时不够。倍增法利用“第 k 轮已经排好长度 2^k 的前缀”，用两个长度 2^k 的排名拼出 2^(k+1) 的排名，O(n log n) 完成。",
            "LCP 数组：lcp[i] 表示 sa[i] 和 sa[i-1] 的最长公共前缀长度；配合 height 数组的 RMQ，可以求任意两后缀的 LCP（它们排名之间的最小 lcp）。"
        ]),
        S("二、倍增法的思路", p=[
            "先只按每个后缀的第一个字符排序，得到长度 1 的排名 rank。",
            "假设已经知道长度 k 的排名，那么长度 2k 的字符串可以拆成“从 i 开始长度 k 的前半”和“从 i+k 开始长度 k 的后半”，用二元组 (rank[i], rank[i+k]) 排序就能得到长度 2k 的排名；i+k 越界时第二项视为 -1（比任何字符都小）。",
            "每轮按第二关键字排序（把 i+k 越界的先放、再按上一轮 sa 顺序错位），再按第一关键字计数排序，复杂度 O(n) 每轮，总 O(n log n)。"
        ], code=r"""// 后缀数组（0-index），s 为字符串
vector<int> build_sa(const string& s) {
    int n = s.size();
    vector<int> sa(n), x(n), y(n), c(max(256, n));
    int m = 256;
    for (int i = 0; i < n; i++) c[x[i] = (unsigned char)s[i]]++;
    for (int i = 1; i < m; i++) c[i] += c[i-1];
    for (int i = n - 1; i >= 0; i--) sa[--c[x[i]]] = i;

    for (int k = 1; k < n; k <<= 1) {
        int p = 0;
        for (int i = n - k; i < n; i++) y[p++] = i;
        for (int i = 0; i < n; i++)
            if (sa[i] >= k) y[p++] = sa[i] - k;

        fill(c.begin(), c.begin() + max(m, p), 0);
        for (int i = 0; i < n; i++) c[x[y[i]]]++;
        for (int i = 1; i < max(m, p); i++) c[i] += c[i-1];
        for (int i = n - 1; i >= 0; i--) sa[--c[x[y[i]]]] = y[i];

        swap(x, y); // y 变成旧 rank
        x[sa[0]] = 0; p = 1;
        for (int i = 1; i < n; i++) {
            int a = sa[i-1], b = sa[i];
            int a2 = a + k < n ? y[a+k] : -1;
            int b2 = b + k < n ? y[b+k] : -1;
            if (y[a] == y[b] && a2 == b2) x[b] = p - 1;
            else x[b] = p++;
        }
        m = p;
        if (p >= n) break;
    }
    return sa;
}"""),
        S("三、手推一个短串", p=[
            "s = \"abab\"，后缀为：0:\"abab\", 1:\"bab\", 2:\"ab\", 3:\"b\"。",
            "按字典序：\"ab\"(2) < \"abab\"(0) < \"b\"(3) < \"bab\"(1)，所以 sa = [2,0,3,1]。",
            "相邻 LCP：lcp[0]=0（没有前一个）；lcp[1]=LCP(\"ab\",\"abab\")=2；lcp[2]=LCP(\"abab\",\"b\")=0；lcp[3]=LCP(\"b\",\"bab\")=1。所以 lcp = [0,2,0,1]。",
            "以后比较任意两个后缀 s[i..],s[j..] 的字典序，不需要逐字符比：直接比较 rank[i] 与 rank[j] 即可；求 LCP 则是两个排名区间内 lcp 的最小值。"
        ]),
        S("四、LCP 的线性求法（Kasai）", p=[
            "利用性质：LCP(suffix(i), suffix(j)) 若为 h，那么 LCP(suffix(i+1), suffix(j+1)) ≥ h-1。于是按原串顺序求每个后缀和排名前一个的 LCP，h 每次最多加 1、减 1，总 O(n)。",
            "rank[i] 是后缀 i 的排名；height 通常定义为 height[rank[i]] = LCP(sa[rank[i]], sa[rank[i]-1])，height[0]=0。"
        ], code=r"""vector<int> build_lcp(const string& s, const vector<int>& sa) {
    int n = s.size();
    vector<int> rank(n), lcp(n, 0);
    for (int i = 0; i < n; i++) rank[sa[i]] = i;
    int h = 0;
    for (int i = 0; i < n; i++) {
        if (rank[i] == 0) { h = 0; continue; }
        int j = sa[rank[i] - 1];
        while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
        lcp[rank[i]] = h;
        if (h > 0) h--;
    }
    return lcp;
}"""),
        S("五、后缀数组常见应用", ul=[
            "子串比较：s[i..i+len) 与 s[j..j+len) 是否相等，可用哈希 O(1)，也可用后缀 LCP ≥ len 判断。",
            "不同子串个数：总数 n(n+1)/2 减去所有相邻 LCP 之和（每个后缀新贡献 n-sa[i]-lcp[i] 个）。",
            "最长重复子串：max(lcp[i])（至少出现两次的子串）。",
            "可重叠/不可重叠重复子串、循环节、字典序第 k 小子串等可在 LCP 上二分或单调栈处理。",
            "如果题目只问字符串相等/回文，哈希或 Manacher 更简单，不必硬上后缀数组。"
        ])
    ],
    "problems": [
        ("后缀排序", "https://www.luogu.com.cn/problem/P3809", [
            "模板题：给一个长度 ≤10^6 的字符串，输出后缀数组（按题意通常要求 1-index 排名）。",
            "建模：套 build_sa，注意字符集可能包含数字/字母，用 unsigned char 作为初始排名；若 n 很大，O(n log n) 常数要小，数组开全局。",
            "坑点：n=1 时直接返回 sa=[0]；输出位置从 1 开始；不要用 O(n²) 的 string 排序。"
        ]),
        ("不同子串个数", "https://www.luogu.com.cn/problem/P2408", [
            "题意：求长度不超过 10^5 的字符串里不同（非空）子串个数。",
            "公式：每个后缀 sa[i] 贡献 n - sa[i] - lcp[i] 个新子串（相对前一个后缀多出来的部分），求和即为答案。",
            "坑点：答案可能到 n(n+1)/2≈5×10^9，用 long long；lcp[0]=0；字符串可能包含空格时用 getline。"
        ])
    ],
    "pitfalls": [
        "初始排名直接用 signed char 导致负数 → 用 unsigned char 或 s[i]-'a'+1。",
        "倍增里 k 翻倍溢出/提前结束条件错 → 用 k < n 且每轮 k <<= 1，p==n 时 break。",
        "计数排序的桶范围用 n 还是 256 搞混 → 初始 m=256，之后 m=p，数组 c 开 max(256,n) 并每轮清够范围。",
        "Kasai 中 rank 0 没处理 → 直接访问 sa[-1] → rank[i]==0 时 h=0 跳过。",
        "不同子串个数忘用 long long → n=1e5 时答案约 5e9 溢出 int。"
    ],
    "selfcheck": [
        ("sa[i] 存的是后缀本身还是起始下标？", "起始下标（位置），后缀本身是 s.substr(sa[i])。"),
        ("为什么倍增法每轮复杂度 O(n)？", "用计数排序按第一/第二关键字排，不需要比较字符串。"),
        ("两个后缀的 LCP 怎么用 lcp 数组求？", "若 rank[i]<rank[j]，LCP = min(lcp[rank[i]+1..rank[j]])，可用 RMQ/线段树。"),
        ("n 个字符的不同子串数公式？", "n(n+1)/2 - Σ lcp[i]（i 从 1 到 n-1，lcp[0]=0）。")
    ],
    "links": [("洛谷 P3809 后缀排序", "https://www.luogu.com.cn/problem/P3809"), ("洛谷 P2408 不同子串个数", "https://www.luogu.com.cn/problem/P2408")]
},
{
    "id": "geometry",
    "file": "geometry.html",
    "eyebrow": "补充专题 · 无对应课程集数",
    "title": "计算几何基础：点、向量、叉积与位置判断",
    "essence": "计算几何的底座是向量点积/叉积和浮点精度处理；判断方向、线段相交、点在多边形内、面积，都靠它们。",
    "toc": True,
    "sections": [
        S("一、点与向量", p=[
            "平面上的点 P=(x,y) 也可看作从原点出发的向量。两点 A、B 之间的向量是 B-A=(B.x-A.x, B.y-A.y)。",
            "距离：|AB| = sqrt(dx²+dy²)。比较距离大小时，能比较平方就不开根，避免精度误差。",
            "常用的两个运算：点积 dot(a,b)=a.x*b.x+a.y*b.y；叉积 cross(a,b)=a.x*b.y-a.y*b.x。"
        ], code=r"""struct Pt {
    double x, y;
    Pt operator+(const Pt& o) const { return {x+o.x, y+o.y}; }
    Pt operator-(const Pt& o) const { return {x-o.x, y-o.y}; }
    Pt operator*(double k) const { return {x*k, y*k}; }
};
double dot(Pt a, Pt b) { return a.x*b.x + a.y*b.y; }
double cross(Pt a, Pt b) { return a.x*b.y - a.y*b.x; }
double cross(Pt p, Pt a, Pt b) { return cross(a-p, b-p); }
double dist(Pt a, Pt b) { return hypot(a.x-b.x, a.y-b.y); }
const double EPS = 1e-9;"""),
        S("二、点积和叉积分别能判断什么", ul=[
            "点积 >0：两向量夹角为锐角；=0 垂直；<0 钝角。可用于投影、判断垂直、求夹角余弦。",
            "叉积 >0：b 在 a 的逆时针（左侧）；=0 共线；<0 在右侧。可用于判断转向、求三角形面积。",
            "三角形面积 = |cross(a,b)|/2（向量 a,b 从同一点出发）；多边形面积可用鞋带公式。",
            "点到直线距离：|cross(p-q, d)|/|d|，其中 d 是直线方向向量。"
        ], code=r"""// 三点方向：>0 逆时针，<0 顺时针，0 共线
double orient(Pt a, Pt b, Pt c) { return cross(a, b, c); }
// 三角形面积
double area3(Pt a, Pt b, Pt c) { return fabs(cross(a, b, c)) / 2.0; }
// 点 p 到直线 ab 的距离
double distToLine(Pt p, Pt a, Pt b) {
    return fabs(cross(a, p, b)) / dist(a, b);
}"""),
        S("三、浮点误差与比较", p=[
            "double 运算有精度误差（如 0.1+0.2 != 0.3），几何题比较大小/是否相等时不能直接用 ==。",
            "约定一个 EPS（如 1e-9）：判断 a==b 写成 fabs(a-b)<EPS；判断 >0 写 a>EPS；<0 写 a<-EPS；绝对值 <EPS 视为 0。",
            "当点数多、结果累积时要适当放大 EPS（1e-8）；坐标绝对值大时 EPS 可相对放大。输出小数一般用 fixed setprecision(6/10)。"
        ], code=r"""int sgn(double x) {
    if (fabs(x) < EPS) return 0;
    return x > 0 ? 1 : -1;
}
// 判断三点是否共线：sgn(cross(p,a,b)) == 0"""),
        S("四、线段相交判断", p=[
            "两条线段 AB 和 CD 相交，分两步：",
            "1）快速排斥：如果两个线段的外接矩形都不重叠（A、B 都在 C、D 的同侧，或 C、D 都在 A、B 的同侧按坐标分离），一定不相交。",
            "2）跨立判断：C、D 在直线 AB 的两侧（或在线段 AB 上），且 A、B 在直线 CD 的两侧（或在线段 CD 上）。即 cross(A,B,C) 与 cross(A,B,D) 异号或为零，且另一侧同样。",
            "注意共线重叠的情况：如果所有叉积为 0，还要判断端点是否落在线段内（按坐标区间检查）。"
        ], code=r"""bool onSeg(Pt p, Pt a, Pt b) { // p 是否在线段 ab 上
    return fabs(cross(a, b, p)) < EPS &&
           min(a.x,b.x) - EPS <= p.x && p.x <= max(a.x,b.x) + EPS &&
           min(a.y,b.y) - EPS <= p.y && p.y <= max(a.y,b.y) + EPS;
}
bool segIntersect(Pt a, Pt b, Pt c, Pt d) {
    double d1 = cross(a, b, c), d2 = cross(a, b, d);
    double d3 = cross(c, d, a), d4 = cross(c, d, b);
    if (((d1 > EPS && d2 < -EPS) || (d1 < -EPS && d2 > EPS)) &&
        ((d3 > EPS && d4 < -EPS) || (d3 < -EPS && d4 > EPS))) return true;
    if (fabs(d1) < EPS && onSeg(c, a, b)) return true;
    if (fabs(d2) < EPS && onSeg(d, a, b)) return true;
    if (fabs(d3) < EPS && onSeg(a, c, d)) return true;
    if (fabs(d4) < EPS && onSeg(b, c, d)) return true;
    return false;
}"""),
        S("五、点是否在多边形内", p=[
            "多边形按顶点顺序给出（通常顺时针或逆时针）。最常用的射线法：从点 P 向右水平射一条射线，统计与多边形边的交点个数，奇数为内、偶数为外。",
            "注意特殊情况：点刚好在边界上要单独判断（返回边界/算作在内按题目要求）；射线经过顶点只算一次（常用的半开区间规则：边跨越 y 值且交点在 P 右侧）。",
            "如果多边形是凸的且顶点逆时针，可用 O(log n) 二分判断点是否在所有边的左侧（比 O(n) 扫描快），但需要先处理凸包/顶点顺序。"
        ], code=r"""bool pointInPolygon(const vector<Pt>& p, Pt q) {
    int n = p.size();
    bool inside = false;
    for (int i = 0, j = n - 1; i < n; j = i++) {
        // 点在边上
        if (onSeg(q, p[i], p[j])) return true;
        bool cond = (p[i].y > q.y) != (p[j].y > q.y);
        if (cond) {
            double xint = p[i].x + (q.y - p[i].y) * (p[j].x - p[i].x) / (p[j].y - p[i].y);
            if (q.x < xint) inside = !inside;
        }
    }
    return inside;
}"""),
        S("六、面积与凸包入门", p=[
            "任意简单多边形面积（鞋带公式）：S = |1/2 Σ (x_i*y_{i+1} - x_{i+1}*y_i)|，顶点按顺序（顺/逆时针结果仅差符号）。",
            "凸包在专门页面详讲，这里只要知道求凸包后常用叉积判断转向；如果要判断给定点是否在凸包内，可先求凸包再按二分或扫描。",
            "整数坐标尽量用 long long 叉积避免精度问题（坐标到 1e9 时叉积到 1e18，注意上限），只有开根号/角度/交点才用 double。"
        ], code=r"""double polygonArea(const vector<Pt>& p) {
    double s = 0;
    int n = p.size();
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        s += p[i].x * p[j].y - p[j].x * p[i].y;
    }
    return fabs(s) / 2.0;
}""")
    ],
    "problems": [
        ("二维凸包", "https://www.luogu.com.cn/problem/P2742", [
            "用来练叉积与排序：按 x 再 y 排序后维护上下凸壳，最后计算相邻点距离之和。",
            "关键：cross(h[k-2], h[k-1], p[i]) <= 0 时弹栈；所有点共线和重复点要特判。",
            "精度：坐标整数时用 long long 叉积最稳；输出周长保留两位小数。"
        ]),
        ("神秘大三角（点与三角形位置）", "https://www.luogu.com.cn/problem/P1355", [
            "题意类型：给三角形三个顶点和一个点，判断点在三角形内/边上/外。",
            "方法：用三个叉积 cross(A,B,P)、cross(B,C,P)、cross(C,A,P) 的符号是否一致判断（三角形顶点顺序可能顺/逆时针，统一取绝对值或比较同号）；若有点共线还要判断是否在边上。",
            "坑点：点恰在边上、三角形退化（三点共线）按题目要求输出；坐标可能为整数，使用 long long 叉积。"
        ])
    ],
    "pitfalls": [
        "浮点数直接用 == 比较 → 误差导致判断相反 → 统一用 EPS 的 sgn 函数。",
        "叉积符号判断方向写反 → 凸包/线段相交结果错 → 用手算简单三角形验证正负。",
        "点积和叉积混用 → 该用叉积判断左右却用了点积 → 记住“点积看角度，叉积看方向/面积”。",
        "射线法没处理射线经过顶点 → 交点重复计数 → 用 (p[i].y > q.y) != (p[j].y > q.y) 半开判断。",
        "坐标乘积溢出 int → 叉积/面积错误 → 用 long long 或 double，坐标 1e9 时慎用乘法。"
    ],
    "selfcheck": [
        ("叉积 cross(a,b)>0 表示什么？", "b 在 a 的逆时针方向（左侧）；三角形有向面积为正。"),
        ("点积 dot(a,b)=0 表示什么？", "两向量垂直，夹角 90°。"),
        ("为什么几何比较要引入 EPS？", "浮点运算有舍入误差，直接 == 可能把本应相等判成不等或反之。"),
        ("鞋带公式求面积需要顶点有序吗？", "需要按多边形边界顺序（顺或逆时针都可以，最后取绝对值）。")
    ],
    "links": [("洛谷 P2742 二维凸包", "https://www.luogu.com.cn/problem/P2742"), ("洛谷 P1355 神秘大三角", "https://www.luogu.com.cn/problem/P1355")]
}
]