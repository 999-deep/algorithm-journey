from lecture_lib import S

TOPICS = [
{
    "id": "zs-cpp-intro",
    "file": "foundation-zs-cpp-intro.html",
    "eyebrow": "入门铺垫 · 零基础语法 + 机试速成",
    "title": "C++ 入门：从第一行代码到能写题（含机试速成）",
    "essence": "这条路线里所有课都默认你会 C++：会读入、会循环、会数组、会写函数、会用 vector 和 sort。这一篇把这条默认补齐：从 main 骨架、变量、分支循环，讲到机试要用的四种输入格式、vector、string、sort、map/set、栈队列堆、链表、二叉树、类与重载，再对照 408 答题纸的类 C 写法；覆盖《C++ 速成（机试）》15 讲的全部内容。",
    "toc": True,
    "sections": [
        S("一、它解决什么问题，怎么用这一篇", p=[
            "这条路线里所有课都默认你会 C++：能看懂 int main()，能写 for 循环，会用数组、函数、vector 和 sort。如果你还停在“知道大概意思、自己写就卡住”的阶段，先在这一篇停下来，把语法补到能独立写完一段 50 行的程序，再回去看 001 集和真题。",
            "两条战线的写法不同，但语法同源：蓝桥 / 复试上机写 C++17，可以放心用 vector、string、sort，机试还要自己处理五花八门的输入格式；408 初试算法题写在答题纸上，题干是 C 风格的结构体和数组，要会写 typedef struct、int A[]、malloc。这一篇以 C++17 为主线，第二十一节集中对照 408 的类 C 写法。",
            "下表是本篇与《C++ 速成（机试）》15 讲的对应：课程里讲的每一块都在正文里有落点，另外多了 408 的类 C 写法、手推和调试。"
        ], table={"head": ["C++ 速成（机试）的讲", "本篇对应节"], "rows": [
            ["00 从零开始的 C++ 程序", "二、三"],
            ["01 条件和循环", "四、五"],
            ["02 四种输入格式", "十"],
            ["03 vector 数组", "七"],
            ["04 二维 vector", "八"],
            ["05 整数溢出、小数误差", "三、二十三"],
            ["06 字符和字符串", "九"],
            ["07 读一整行、读一个字符", "十"],
            ["08 函数、引用和递归", "十一"],
            ["09 结构体和 sort", "十二、十三"],
            ["10 map 和 set", "十四"],
            ["11 栈、队列、优先队列", "十五、十六"],
            ["12 链表和二叉树", "十七、十八、十九"],
            ["13 类和运算符重载", "二十"],
            ["14 位运算、常用函数和交卷检查", "二十三、二十四"]
        ]}, ul=[
            "先看每节的“为什么”，再把代码抄进编译器跑一遍，最后合上书自己默写一次；已经会的节可以直接跳。",
            "所有代码都能直接编译：g++ -std=c++17 -O2 -Wall a.cpp -o a，然后运行 ./a（Windows 下是 a.exe）。",
            "看代码不能只看不写：每节至少默写一次，卡住的地方就是你要回来的地方。"
        ]),
        S("二、程序骨架：一行代码怎么跑起来", p=[
            "C++ 程序从 main 函数的第一行开始执行，按顺序往下走，遇到 return 0; 结束。#include 把标准库的工具搬进来，using namespace std; 让我们可以直接写 cin、cout，不用每次写 std::cin。"
        ], code=r"""#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b;
    cin >> a >> b;          // 从输入读两个整数
    cout << a + b << '\n';  // 输出和，再换行
    return 0;
}""", note="\\n 是换行符，比 endl 快：输出大量数据时一律用 '\\n'，不要用 endl。", warn="最常见的第一批报错：分号写成中文“；”、括号或引号用了中文全角、上一行漏分号、main 拼错。看报错时先找行号和它上一行，改完立刻重新编译。"),
        S("三、变量、类型、范围与溢出", p=[
            "变量是内存里一块有名字的空间；类型决定它占几个字节、能存多大、怎么运算。选错类型最直接的后果是溢出：结果超出范围后会绕回负数或变成错误值。"
        ], table={"head": ["类型", "大约范围 / 精度", "什么时候用"], "rows": [
            ["int", "±2.1×10^9", "计数、下标、普通整数"],
            ["long long", "±9.2×10^18", "求和、累乘、10^18 级数据"],
            ["double", "约 15 位有效数字", "小数、平均值、坐标、开方"],
            ["char", "一个字符（ASCII 码 0~127）", "字符判断、字符串"],
            ["bool", "true / false", "标记、判断结果"]
        ]}, code=r"""#include <bits/stdc++.h>
using namespace std;
const int MOD = 1000000007;

int main() {
    int n = 10;
    long long sum = 0;              // 求和用 long long，防止溢出
    bool ok = true;                 // 布尔标记
    char c = 'A';                   // 一个字符
    int mx = INT_MIN, mn = INT_MAX; // 最大值 / 最小值初值
    long long modSum = 0;           // 边算边取余
    for (int i = 1; i <= n; i++) {
        sum += i;
        mx = max(mx, i);
        mn = min(mn, i);
        modSum = (modSum + 1LL * i * i) % MOD;  // 1LL 把乘法提升成 long long
    }
    double avg = 1.0 * sum / n;     // 1.0 把除法变成小数除法
    cout << sum << ' ' << mx << ' ' << mn << ' ' << modSum << '\n';
    cout << fixed << setprecision(2) << avg << ' ' << c << ' ' << ok << '\n';
    return 0;
}""", note="变量定义时就给初值：int cnt = 0;。局部变量不初始化时里面是随机值，累加、计数、求最大值都会错。const int N = 100005; 用来定义常量（数组大小、模数、无穷大）。double 有精度误差：0.1 + 0.2 不一定等于 0.3，比较两个小数用 abs(a - b) < 1e-9；输出小数用 printf(\"%.2f\") 或 fixed setprecision。max / min 常用来更新最大值、最小值。边算边取余：连加、连乘、阶乘每做一步就 % MOD，不能算完再取。", warn="整数除法 5 / 2 等于 2（向零取整），要得到 2.5 必须写 5.0 / 2 或 1.0 * sum / n；int 上限约 2.1×10^9，n 个 10^9 相加或两个 10^9 相乘，提前开 long long，乘法写 1LL * a * b。"),
        S("四、运算符与优先级：表达式怎么写对", p=[
            "下表按常用程度列；优先级记不准时直接加括号，括号永远不出错。"
        ], table={"head": ["类别", "运算符", "说明"], "rows": [
            ["算术", "+ - * / %", "整数除法会丢小数；% 取余，只对整数用"],
            ["自增 / 自减", "++ --", "单独成句时 i++ 和 ++i 一样；别在同一个表达式里混用"],
            ["比较", "== != > >= < <=", "结果是 true / false"],
            ["逻辑", "&& || !", "&& 两边都真才真；|| 一边真就真；左边能定结果时右边不再算（短路）"],
            ["赋值", "= += -= *= /= %=", "a += 3 等价于 a = a + 3"],
            ["三目", "条件 ? A : B", "条件为真取 A，否则取 B"],
            ["位运算", "& | ^ ~ << >>", "按二进制位算：x & 1 判奇偶，x << 1 乘 2，x >> 1 除 2；^ 是异或"]
        ]}, code=r"""#include <bits/stdc++.h>
using namespace std;

int main() {
    int x = 7;
    cout << (x % 2 == 1 ? "odd" : "even") << '\n';  // 三目：奇数输出 odd
    cout << (x & 1) << '\n';                        // 位运算判奇偶：1
    cout << (x >> 1) << '\n';                       // 右移一位 = 除以 2 向下取整：3
    if (x > 0 && x < 10) cout << "in range\n";       // 逻辑与：两个条件都要满足
    return 0;
}""", warn="= 是赋值，== 才是比较；^ 是按位异或，不是乘方（2^3 不等于 8）；&、| 的优先级比 ==、< 低，混用时要加括号，写成 (x & 1) == 0。"),
        S("五、分支与循环：让程序会判断、会重复", p=[
            "程序的三种基本流程：顺序、分支（if / else、switch）、循环（for / while / do-while）。break 跳出当前循环，continue 跳过本轮剩下的语句进入下一轮。"
        ], code=r"""#include <bits/stdc++.h>
using namespace std;

int main() {
    int n = 100, sum = 0;
    for (int i = 1; i <= n; i++) sum += i;          // 1 到 n 求和
    cout << sum << '\n';

    int x = 97;                                     // 判断质数
    bool prime = x >= 2;
    for (int i = 2; 1LL * i * i <= x; i++) {        // 只需试到 sqrt(x)
        if (x % i == 0) { prime = false; break; }
    }
    cout << (prime ? "prime" : "not prime") << '\n';

    int t = 12345, cnt = 0;
    while (t > 0) { cnt++; t /= 10; }               // 拆位：数一数有几位
    cout << cnt << '\n';
    return 0;
}""", note="拆数字：while (x > 0) { int d = x % 10; x /= 10; ... }，取每一位。找约数：for (int i = 1; 1LL * i * i <= x; i++) if (x % i == 0) { i 与 x / i 是一对约数 }，只枚举到 sqrt(x)。循环边界只有两条规矩：从 0 开始就写 i < n（访问 0..n-1），从 1 开始就写 i <= n，整份代码统一一种；把 n=1 代进去看循环执行几次，是检查边界最快的办法。do { ... } while (条件); 先执行一次再判断，注意最后有分号；switch 用于整数分支，记得每个 case 后写 break。", warn="死循环三件套：while 条件里的变量没更新、for 漏写 i++、i-- 写成 i++ 导致条件永远成立。"),
        S("六、数组：一维、二维与数组作参数", p=[
            "数组是一段连续的存储空间，靠下标访问：int a[100]; 的合法下标是 0..99，a[0] 是第一个，a[99] 是最后一个。数组本身不检查越界，访问 a[100] 是未定义行为——可能本地没事，提交就 RE 或改掉别的变量。所以比赛里习惯多开几个：const int N = 100005; int a[N];。",
            "初始化：int a[5] = {0}; 把元素全部清 0；写在 main 外面的全局数组默认全 0，而且能开得比局部数组大（局部大数组会爆栈）。二维数组 int g[105][105]; 就是矩阵 / 网格，g[i][j] 表示第 i 行第 j 列；图的邻接矩阵 int Edge[MAXV][MAXV]; 也是这个写法。"
        ], code=r"""#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
const int MAXN = 105;
int a[N];            // 全局数组：默认全 0，容量大
int g[MAXN][MAXN];   // 二维数组：矩阵 / 网格 / 邻接矩阵

int sumArray(int a[], int n) {   // 数组作参数：a 实际是指针，必须另外传长度
    int s = 0;
    for (int i = 0; i < n; i++) s += a[i];
    return s;
}

int main() {
    int n, m; cin >> n >> m;               // 读入 n 行 m 列矩阵
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) cin >> g[i][j];
    int row0 = 0;
    for (int j = 0; j < m; j++) row0 += g[0][j];   // 第 0 行求和
    cout << "row0=" << row0 << '\n';

    int k; cin >> k;
    int mx = INT_MIN;
    for (int i = 0; i < k; i++) { cin >> a[i]; mx = max(mx, a[i]); }
    cout << "max=" << mx << " sum=" << sumArray(a, k) << '\n';
    for (int i = 0, j = k - 1; i < j; i++, j--) swap(a[i], a[j]);  // 逆置
    for (int i = 0; i < k; i++) cout << a[i] << ' ';
    cout << '\n';
    return 0;
}""", note="数组作函数参数：void f(int a[], int n) 里的 a[] 实际是指针，函数里改 a[i] 会影响原数组；但函数不知道长度，必须再传一个 n——这是 408 最常见的手写函数签名。二维数组作参数要写第二维长度：void f(int g[][MAXN], int n)，或者干脆用全局数组。", warn="数组越界不会报错，而是悄悄改到旁边的变量：int a[5]; a[5] = 1; 可能改掉别的局部变量。结果莫名其妙变了，先查下标有没有多走一步。"),
        S("七、vector：动态数组、计数数组、前缀和、差分与双指针", p=[
            "vector 是会自己变长的数组：vector<int> a(n); 开 n 个 0，a.push_back(x) 在末尾追加，a.size() 是长度，a[i] 照样按下标访问，for (int x : a) 是范围 for。相对普通数组，它不用提前猜大小，也不会因为开在函数里太大而爆栈。",
            "三个高频用法：计数数组——用数值当下标，cnt[x]++ 统计出现次数（值域不大时比 map 快）；前缀和——pre[i] = pre[i-1] + a[i]，区间 [l, r] 的和 = pre[r] - pre[l-1]；差分——区间 [l, r] 每个数加 x，就写 d[l] += x; d[r+1] -= x;，最后对 d 求前缀和还原。两个下标一起走（双指针）：有序数组里 i 从头、j 从尾，向中间收。"
        ], code=r"""#include <bits/stdc++.h>
using namespace std;

int main() {
    int n; cin >> n;                        // 示例假设 n >= 1
    vector<int> a(n + 1), pre(n + 1, 0);    // 下标 1..n 存数，pre[0] = 0
    vector<int> cnt(1005, 0);               // 计数数组：值域 0..1004
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        pre[i] = pre[i - 1] + a[i];         // 前缀和：pre[i] = a[1]+...+a[i]
        if (a[i] >= 0 && a[i] < 1005) cnt[a[i]]++;
    }
    int l = 1, r = n;
    cout << "sum[l..r]=" << pre[r] - pre[l - 1] << '\n';

    vector<int> d(max(n + 2, 6), 0);        // 差分：a[2..4] 每个数加 10
    d[2] += 10; d[5] -= 10;
    int cur = 0;
    for (int k = 1; k <= n; k++) {
        cur += d[k];
        cout << a[k] + cur << ' ';
    }
    cout << '\n';

    vector<int> b = {1, 2, 4, 7, 9};        // 有序数组上两个下标一起走
    int i = 0, j = (int)b.size() - 1;
    while (i < j) {
        int s = b[i] + b[j];
        if (s == 11) { cout << b[i] << '+' << b[j] << '\n'; break; }
        if (s < 11) i++; else j--;
    }
    cout << "cnt[3]=" << cnt[3] << '\n';
    return 0;
}""", note="前缀和和差分成对：区间查询用前缀和，区间修改用差分；计数数组要求值域不大（几百万以内），值域大就用 map 或排序。双指针只对有序数组保证正确。vector 的常用操作还有 pop_back() / back() / empty() / clear()，清空用 fill(a.begin(), a.end(), 0) 或 a.assign(n, 0)。", warn="vector 下标从 0 开始；用前缀和时习惯把 a 开成 n+1 并从 1 存，pre[r] - pre[l-1] 才不会在 l=1 时越界。vector 不要用 memset 清空（它里面存的是地址）。"),
        S("八、二维 vector：矩阵读写、下标换算与方向数组", p=[
            "二维 vector：vector<vector<int>> g(n, vector<int>(m, 0)); 就是 n 行 m 列的矩阵。读入按行列两层循环，g[i][j] 表示第 i 行第 j 列；下标习惯从 0 开始。",
            "下标换算：把二维下标 (i, j) 压成一个整数 id = i * m + j，一维数组就能当二维用；反过来 i = id / m，j = id % m。状态压成一维后，BFS 的 visited、DP 的数组都更好开。",
            "方向数组：网格题（迷宫、连通块）都写一组 dx / dy，循环 k = 0..3 算 nx = x + dx[k]、ny = y + dy[k]，再用 if 判断出界。方向数组把“上下左右”变成循环，比写四遍 if 干净。"
        ], code=r"""#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m; cin >> n >> m;              // 示例假设 n >= 2, m >= 3
    vector<vector<int>> g(n, vector<int>(m));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) cin >> g[i][j];

    // 下标换算：二维 (i, j) <-> 一维 id
    int id = 1 * m + 2;                   // 第 1 行第 2 列
    cout << "id=" << id << " g[1][2]=" << g[id / m][id % m] << '\n';

    // 方向数组：4 个方向（上下左右）
    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};
    int x = 1, y = 1, sum = 0;
    for (int k = 0; k < 4; k++) {
        int nx = x + dx[k], ny = y + dy[k];
        if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;  // 出界跳过
        sum += g[nx][ny];
    }
    cout << "neighbors sum=" << sum << '\n';
    return 0;
}""", note="静止的矩阵、图邻接矩阵也可以用普通二维数组 int g[105][105]；vector 版不用提前定大小。8 方向版：dx[8] = {-1,-1,-1,0,0,1,1,1}，dy[8] = {-1,0,1,-1,1,-1,0,1}，同样是循环 + 出界判断。", warn="读入时注意题目给的是 n 行 m 列还是 m 行 n 列；二维 vector 的每一行长度要一样，别把矩形写成方阵。"),
        S("九、char 与 string：拼接、子串、查找与高精度", p=[
            "char 存一个字符，本质是 1 字节的整数（ASCII 码）：'0' 是 48，'A' 是 65，'a' 是 97。所以 'c' - '0' 能把字符转成数字，'a' + 1 就是 'b'。",
            "string 常用操作：+ 拼接、== / < 比较字典序、s.size() 长度、s[i] 取字符、s.substr(pos, len) 取子串、s.find(t) 找子串（找不到返回 string::npos）、to_string(x) / stoi(s) 互转、reverse(s.begin(), s.end()) 反转。",
            "C 风格字符串是 char 数组，末尾多存一个 '\\0' 表示结束：strlen(s) 数到 '\\0' 为止，strcmp(a, b) 比较，strcpy(a, b) 复制（需要 <cstring>）；408 读 C 代码时会见到。",
            "高精度：long long 装不下的整数（几十、几百位）用 string 存，竖式从末尾逐位加、进位。数组题（大数加法）套路一样：从末尾开始逐位算，carry 最后再补一位。"
        ], code=r"""#include <bits/stdc++.h>
using namespace std;

string addBig(string a, string b) {       // 高精度加法：从末尾逐位加
    string res;
    int i = (int)a.size() - 1, j = (int)b.size() - 1, carry = 0;
    while (i >= 0 || j >= 0 || carry) {
        int s = carry;
        if (i >= 0) s += a[i--] - '0';
        if (j >= 0) s += b[j--] - '0';
        res.push_back(char('0' + s % 10));
        carry = s / 10;
    }
    reverse(res.begin(), res.end());
    return res;
}

int main() {
    string s = "hello world";
    cout << s.size() << ' ' << s.substr(0, 5) << ' ' << s.find("world") << '\n';
    cout << addBig("123456789123456789", "987654321987654321") << '\n';
    string t = "abc";
    t += "def";                       // 拼接
    cout << t << ' ' << (t == "abcdef" ? "equal" : "not equal") << '\n';
    char c = '7';
    cout << c - '0' << ' ' << to_string(123) << ' ' << stoi("456") << '\n';
    return 0;
}""", note="读入规则：cin >> s 遇到空格就停；带空格的一整行用 getline(cin, s)；cin >> n 后紧跟 getline 会读到空行，先 cin.ignore(numeric_limits<streamsize>::max(), '\\n'); 把行尾吃掉。s.size() 是无符号数，和 int 混用先转 (int)s.size()。", warn="substr(pos, len) 的第二个参数是长度，不是结束下标；find 找不到返回 string::npos（一个很大的无符号数），判断写 s.find(t) != string::npos。"),
        S("十、机试输入：四种输入格式、整行、单字符与切分", p=[
            "机试和 408 最大的不同是：要自己读入，而且输入格式五花八门。读题时先圈出输入有几行、每组几个数、有没有 T、什么时候结束。最常见的几种："
        ], table={"head": ["输入格式 / 需求", "写法"], "rows": [
            ["一组数据", "int n; cin >> n; for (...) cin >> a[i];"],
            ["T 组数据", "int T; cin >> T; while (T--) { ... }"],
            ["读到文件末尾（EOF）", "while (cin >> a >> b) { ... }"],
            ["读到 0 或 -1 结束", "while (cin >> n && n != 0) { ... }"],
            ["每组数据前有 n", "while (cin >> n) { ... }"],
            ["读一整行（可含空格）", "getline(cin, s);（前面有 >> 时先 cin.ignore 吃掉换行）"],
            ["读单个字符", "char c; cin >> c;（跳过空白）或 cin.get(c)（不跳过）"],
            ["按分隔符切分一行", "stringstream ss(line); while (getline(ss, token, ',')) ..."]
        ]}, code=r"""#include <bits/stdc++.h>
using namespace std;

int main() {
    // 1) 读一行，再按逗号切分
    string line;
    getline(cin, line);
    stringstream ss(line);
    string token;
    while (getline(ss, token, ',')) {       // 按逗号切分
        cout << '[' << token << ']';
    }
    cout << '\n';

    // 2) 多组数据：每组先给 n，再给 n 个数，一直读到文件末尾
    int n;
    while (cin >> n) {
        vector<int> a(n);
        int sum = 0;
        for (int i = 0; i < n; i++) { cin >> a[i]; sum += a[i]; }
        cout << "group sum=" << sum << '\n';
    }
    return 0;
}""", note="多组数据每轮开始前要把计数数组、标记数组清空（fill / assign），否则上一组的数据会残留；每组数据尽量定义在循环内部。scanf 读单个字符写 \" %c\"（前面加空格跳过空白）；scanf / printf 和 cin / cout 只选一套，别混用；输出大量数据用 '\\n' 不用 endl。", warn="多组数据最经典的错：第二组开始答案变大——上一轮的数组、cnt、vis 没清空。整行读入得到空串——cin >> 后缓冲区里留着换行，先 cin.ignore。"),
        S("十一、函数、引用与递归：值、指针、引用、const 引用与回溯", p=[
            "函数把一段逻辑封起来：返回类型 函数名(参数列表) { 函数体; return 结果; }。没有返回值写 void。主函数只负责读入—调用—输出，具体逻辑交给函数，既清楚也方便单独测试。",
            "C++ 有三种传参方式，区别在于函数里改参数会不会影响外面：值传递（int x）只是复印一份，改不到原变量；指针传递（int *p，调用时传 &x）通过地址改原变量；引用传递（int &x，C++ 特有）相当于给原变量起了个外号，函数里写 x = 1 就是改外面。",
            "const 引用：const vector<int> &a —— 既不拷贝整个容器，又保证函数里不改它，传大数组、大字符串、结构体时都这么写。",
            "回溯：做选择 → 递归 → 撤销选择，全排列、子集、N 皇后都是这个骨架。"
        ], code=r"""#include <bits/stdc++.h>
using namespace std;

void swapByPtr(int *a, int *b) { int t = *a; *a = *b; *b = t; }  // 指针：传地址
void swapByRef(int &a, int &b) { int t = a; a = b; b = t; }       // 引用：函数里改就是改外面
int sumArray(int a[], int n) {            // 数组作参数：实际是指针，必须再传长度
    int s = 0;
    for (int i = 0; i < n; i++) s += a[i];
    return s;
}
int fact(int n) {                          // 递归：先写出口，再写本层
    if (n <= 1) return 1;
    return n * fact(n - 1);
}
void perm(vector<int> &a, int pos) {       // 回溯：做选择 → 递归 → 撤销选择
    if (pos == (int)a.size()) {
        for (int x : a) cout << x;
        cout << '\n';
        return;
    }
    for (int i = pos; i < (int)a.size(); i++) {
        swap(a[pos], a[i]);
        perm(a, pos + 1);
        swap(a[pos], a[i]);                // 撤销选择
    }
}
int main() {
    int x = 1, y = 2;
    swapByPtr(&x, &y); cout << x << ' ' << y << '\n';   // 2 1
    swapByRef(x, y);   cout << x << ' ' << y << '\n';   // 1 2
    int a[3] = {1, 2, 3};
    cout << sumArray(a, 3) << ' ' << fact(5) << '\n';  // 6 120
    vector<int> v = {1, 2, 3};
    perm(v, 0);                                         // 输出 6 个排列
    return 0;
}""", note="const 引用：const vector<int> &a / const string &s，函数里只读不拷贝，既快又安全；数组参数等价于指针，函数内改 a[i] 会影响原数组，但拿不到长度。回溯三步：做选择、递归、撤销选择；全排列的 swap 写法就是先换到当前位置、递归完再换回来。408 答题纸上的算法通常写成 int f(int A[], int n) 或 void f(LNode *L) 这样的函数，不写 main、不写 cin/cout。", warn="递归没有出口或出口到不了，会不断压栈直到栈溢出（RE）；递归深度超过几千层就要改写成循环。"),
        S("十二、结构体、typedef 与构造函数", p=[
            "结构体把几项数据绑成一个整体：链表结点要有数据 data 和指向下一个结点的指针 next；一个学生要有姓名和成绩。用 . 访问普通结构体变量的成员，用 -> 访问结构体指针的成员。",
            "408 题干和答案的标准写法是 typedef struct ... 别名, *指针别名;，LinkList 就是 LNode * 的别名；机试里更常用 new 和 C++ 构造函数。两种都要会认、会写。"
        ], code=r"""#include <bits/stdc++.h>
using namespace std;

typedef struct LNode {     // 408 常见写法：typedef 给结构体和指针起别名
    int data;
    struct LNode *next;    // 指向同类结点的指针
} LNode, *LinkList;

struct Student {           // 机试写法：结构体数组 + 比较规则
    string name;
    int score;
};

int main() {
    LNode *p = (LNode *)malloc(sizeof(LNode));  // C 风格建结点
    p->data = 5; p->next = NULL;
    printf("%d\n", p->data);
    free(p);

    Student a[3] = {{"Tom", 85}, {"Amy", 92}, {"Bob", 78}};
    sort(a, a + 3, [](const Student &x, const Student &y) {
        return x.score > y.score;               // 按成绩从高到低
    });
    for (int i = 0; i < 3; i++) cout << a[i].name << ' ' << a[i].score << '\n';
    return 0;
}""", note="typedef struct LNode {...} LNode, *LinkList; 之后，LNode 是结点类型，LinkList 是 LNode * 类型。上面 malloc 那一行在 C++ 里也可以写 LNode *p = new LNode;（C++ 合法，408 允许用 C 或 C++ 描述）。C++ 还可以在结构体里写构造函数：struct Node { int val; Node *next; Node(int v) : val(v), next(nullptr) {} };，之后 Node *q = new Node(5);。结构体数组用 a[i].score 访问；排序比较函数写 const Student &x 避免拷贝。", warn="结构体变量用 .、结构体指针用 ->，写反会编译错误；malloc 返回 void *，C++ 里要强转 (LNode *)，而且它不会调用构造函数、不会自动清零。"),
        S("十三、sort 与二分：比较函数、多关键字、去重、lower_bound / upper_bound", p=[
            "sort 把区间从小到大排：sort(a.begin(), a.end());；从大到小 sort(a.begin(), a.end(), greater<int>());；自定义规则传 lambda 或比较函数。",
            "多关键字排序：先按成绩从高到低，成绩相同按姓名升序——比较函数里先判第一关键字，相等再判第二关键字，最后要满足“少于”的严格弱序，不能写 <=。",
            "去重：先排序，再用 unique 把重复元素挪到末尾，最后 erase 掉：sort → erase(unique(...), end)。",
            "二分：lower_bound 返回第一个 >= x 的位置，upper_bound 返回第一个 > x 的位置（都要有序）；找不到时返回 end()。手写二分 mid = l + (r - l) / 2，防止 l + r 溢出。"
        ], code=r"""#include <bits/stdc++.h>
using namespace std;

struct Student { string name; int score; };

int main() {
    vector<Student> v = {{"Tom", 85}, {"Amy", 92}, {"Bob", 85}};
    sort(v.begin(), v.end(), [](const Student &x, const Student &y) {
        if (x.score != y.score) return x.score > y.score;   // 第一关键字：成绩降序
        return x.name < y.name;                              // 第二关键字：姓名升序
    });
    for (auto &s : v) cout << s.name << ' ' << s.score << '\n';

    vector<int> a = {5, 1, 3, 3, 2, 5};
    sort(a.begin(), a.end());                                // 1 2 3 3 5 5
    a.erase(unique(a.begin(), a.end()), a.end());           // 去重：1 2 3 5
    int p = lower_bound(a.begin(), a.end(), 3) - a.begin();  // 第一个 >=3
    int q = upper_bound(a.begin(), a.end(), 3) - a.begin();  // 第一个 >3
    cout << "lower=" << p << " upper=" << q << '\n';
    return 0;
}""", note="比较函数只回答“x 是否应该排在 y 前面”，相等要返回 false；lower_bound 前数组必须有序，用完要检查 it != end() 且 *it == x 再确认找到了。手写二分：while (l < r) { int mid = l + (r - l) / 2; if (check(mid)) r = mid; else l = mid + 1; }，边界 l 闭 r 闭或 l 闭 r 开要统一。", warn="比较函数写 <= 会破坏严格弱序，std::sort 可能崩溃或死循环；去重前一定要先排序。"),
        S("十四、map 与 set：计数、遍历、有序、去重与二分", p=[
            "map 是按键有序的键值表：mp[x]++ 统计出现次数，mp.count(x) 判断有没有，for (auto &kv : mp) 按 key 升序遍历（kv.first 是 key，kv.second 是值）。适合值域大（10^9）不能开计数数组的场景。",
            "set 是有序集合，自动去重：insert / erase / count / lower_bound，遍历也是从小到大。要存重复元素用 multiset。unordered_map / unordered_set 是哈希版，平均 O(1) 更快，但元素无序、比赛可能被卡。",
            "复杂度：map / set 每次操作 O(log n)，遍历 O(n)；计数数组是 O(1)，所以值域小优先用数组。"
        ], code=r"""#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<int> a = {3, 1, 3, 2, 1, 3};
    map<int, int> cnt;                 // 值 -> 出现次数，按 key 升序
    for (int x : a) cnt[x]++;
    for (auto &kv : cnt) cout << kv.first << ':' << kv.second << ' ';
    cout << '\n';

    set<int> s(a.begin(), a.end());     // 去重并排序：1 2 3
    for (int x : s) cout << x << ' ';
    cout << "\ncount(2)=" << s.count(2) << " count(9)=" << s.count(9) << '\n';

    auto it = s.lower_bound(2);         // 第一个 >=2
    if (it != s.end()) cout << "lower_bound(2)=" << *it << '\n';
    s.insert(5); s.erase(1);            // 插入 5，删除 1
    cout << "size=" << s.size() << '\n';
    return 0;
}""", note="map 的 mp[x] 在 key 不存在时会自动插入 0（并占用空间）；只查不改用 mp.count(x) 或 find。遍历 map 用 auto &kv，别用下标从 0 循环。", warn="map / set 的迭代器在 erase 后失效：循环里删除写 for (auto it = s.begin(); it != s.end(); ) { if (...) it = s.erase(it); else ++it; }。"),
        S("十五、stack 与 queue：括号匹配与 BFS", p=[
            "stack 栈是后进先出：push 入栈、top 看栈顶、pop 出栈、empty 判空。括号匹配：左括号入栈，右括号看栈顶是否配对；最后栈空才算合法。",
            "queue 队列是先进先出：push 入队、front 看队头、pop 出队、empty 判空。BFS 一层层走，第一次到达就是无权图最短路；队列里存状态（坐标 pair、结点编号或层数）。"
        ], code=r"""#include <bits/stdc++.h>
using namespace std;

bool ok(string s) {                     // 括号匹配：左括号入栈，右括号配对
    stack<char> st;
    for (char c : s) {
        if (c == '(' || c == '[') st.push(c);
        else if (c == ')' || c == ']') {
            if (st.empty()) return false;
            char t = st.top(); st.pop();
            if (c == ')' && t != '(') return false;
            if (c == ']' && t != '[') return false;
        }
    }
    return st.empty();
}

int main() {
    cout << (ok("([])") ? "yes" : "no") << ' ' << (ok("([)]") ? "yes" : "no") << '\n';

    // BFS 迷宫最短路：0 可走 1 墙，从 (0,0) 到 (n-1,m-1)
    int n, m; cin >> n >> m;
    vector<string> g(n);
    for (string &row : g) cin >> row;
    vector<vector<int>> dist(n, vector<int>(m, -1));
    const int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
    queue<pair<int, int>> q;
    dist[0][0] = 0; q.push({0, 0});
    while (!q.empty()) {
        auto [x, y] = q.front(); q.pop();
        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if (g[nx][ny] == '1' || dist[nx][ny] != -1) continue;
            dist[nx][ny] = dist[x][y] + 1;
            q.push({nx, ny});
        }
    }
    cout << "dist=" << dist[n - 1][m - 1] << '\n';
    return 0;
}""", note="BFS 的 dist 初始化为 -1（没访问过），起点 dist = 0；第一次到达终点就是最短步数；起点终点重合要特判。括号匹配也可以在右括号来时和栈顶不配对就直接 return false。", warn="超时（TLE）先看是不是把 O(n^2) 写进了 n=10^5 的题；BFS 别忘 visited（dist != -1）判断，否则死循环。"),
        S("十六、priority_queue：堆、Dijkstra 与表达式求值", p=[
            "priority_queue 是堆：默认大根堆，top() 是最大值；小根堆写 priority_queue<int, vector<int>, greater<int>>。它只支持 push / top / pop / empty，不能遍历——要按顺序取出就一个个 pop。",
            "Dijkstra：dist[] 初始 INF，起点 0；优先队列存 pair<dist, u>（小根堆），每次弹出最小值，如果 d != dist[u] 就跳过（过期状态），再松弛邻居。",
            "表达式求值：两个栈——数字栈和运算符栈；从左到右扫，遇到数字压栈，遇到运算符按优先级弹出栈顶运算符计算，括号单独处理；或者先把中缀转后缀再逐个算。"
        ], code=r"""#include <bits/stdc++.h>
using namespace std;

int calc(int a, int b, char op) {       // 两个数做一次运算
    if (op == '+') return a + b;
    if (op == '-') return a - b;
    if (op == '*') return a * b;
    return a / b;
}
int priority(char op) { return (op == '+' || op == '-') ? 1 : 2; }

int eval(string s) {                    // 双栈法：数字栈 + 运算符栈
    stack<int> num;
    stack<char> op;
    auto apply = [&]() {                // 弹出两个数和一个运算符，算完压回数字栈
        int b = num.top(); num.pop();
        int a = num.top(); num.pop();
        num.push(calc(a, b, op.top())); op.pop();
    };
    for (int i = 0; i < (int)s.size(); i++) {
        if (isdigit(s[i])) {
            int x = 0;
            while (i < (int)s.size() && isdigit(s[i])) { x = x * 10 + s[i] - '0'; i++; }
            i--;
            num.push(x);
        } else if (s[i] == '(') op.push(s[i]);
        else if (s[i] == ')') {
            while (op.top() != '(') apply();
            op.pop();
        } else {
            while (!op.empty() && op.top() != '(' && priority(op.top()) >= priority(s[i])) apply();
            op.push(s[i]);
        }
    }
    while (!op.empty()) apply();
    return num.top();
}

int main() {
    cout << eval("3+5*2-(4-1)") << '\n';                // 3 + 10 - 3 = 10

    priority_queue<int, vector<int>, greater<int>> pq;  // 小根堆
    for (int x : {5, 1, 4, 2}) pq.push(x);
    while (!pq.empty()) { cout << pq.top() << ' '; pq.pop(); }   // 1 2 4 5
    cout << '\n';

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq2;
    pq2.push({3, 1}); pq2.push({1, 2});                 // Dijkstra 里存 {dist, node}
    cout << "min=" << pq2.top().first << ' ' << pq2.top().second << '\n';  // 1 2
    return 0;
}""", note="priority_queue 默认大根堆：取最大值直接 top()，取最小值写成 priority_queue<int, vector<int>, greater<int>>。Dijkstra 的松弛：if (d + w < dist[v]) { dist[v] = d + w; pq.push({dist[v], v}); }。", warn="priority_queue 不能遍历，也不能删除任意元素；pop 之前先判 empty()。默认大根堆，别把 top 当成最小值。"),
        S("十七、指针、数组与动态内存", p=[
            "指针变量存的是内存地址。int x = 3; int *p = &x; 中 &x 是取地址，p 指向 x；*p 是解引用，*p = 5 就把 x 改成了 5。指针的两种常见用法：在函数里通过地址改实参（上一节 swapByPtr），以及在链表 / 树里串起结点。",
            "数组和指针是亲戚：数组名 a 就是首元素地址，a[i] 等价于 *(a + i)；int *p = a; p++ 会让 p 指向下一个元素。结构体指针 p->next 等价于 (*p).next。",
            "动态内存：运行时才决定要几个结点，就用 malloc（C）或 new（C++）申请，不用了要 free / delete。申请后先判空（if (p == NULL)），再使用。"
        ], code=r"""#include <bits/stdc++.h>
using namespace std;

// 408 风格：带头结点的单链表，头插法建表 + 遍历
typedef struct LNode {
    int data;
    struct LNode *next;
} LNode, *LinkList;

LinkList create(int n) {             // 返回新链表的头指针
    LinkList head = (LNode *)malloc(sizeof(LNode));
    head->next = NULL;
    for (int i = 1; i <= n; i++) {
        LNode *p = (LNode *)malloc(sizeof(LNode));
        p->data = i;
        p->next = head->next;        // 头插：先连后面，再断前面
        head->next = p;
    }
    return head;
}
int main() {
    LinkList L = create(5);
    for (LNode *p = L->next; p != NULL; p = p->next) {
        printf("%d ", p->data);       // 输出 5 4 3 2 1
    }
    printf("\n");
    return 0;
}""", note="指针改头指针：链表插入 / 删除可能会换掉第一个结点。两种写法二选一：函数返回新的头指针（上面的 create）；或者用二级指针 void insert(LNode **L, ...) / C++ 的指针引用 void insert(LNode *&L, ...)，调用时传 &L。408 参考答案更常见的是“返回新头指针”或“带头结点不用改头”。NULL 是 C 的空指针，nullptr 是 C++ 的空指针；判空别漏：while (p != NULL && p->next != NULL) 先判 p 再访问 p->next。", warn="三类指针事故：① 野指针 / 未初始化指针直接解引用；② 改 p->next 之前没保存原来的 next，链表断掉；③ free(p) 之后又访问 p。画图检查每一步的箭头，比盯着代码看更快。"),
        S("十八、单链表：遍历、反转与 dummy 头结点", p=[
            "单链表由结点串起来：每个结点存数据和指向下一个结点的指针 next。遍历：for (Node *p = head; p != nullptr; p = p->next)。",
            "反转：prev / cur 两个指针边走边改方向——先保存 cur->next，再让 cur->next = prev，最后 prev = cur、cur = nxt。",
            "dummy（假头结点）：在真正的第一个结点前加一个空结点，这样“删除第一个结点”“在开头插入”和中间操作写法完全一样，不用特判。"
        ], code=r"""#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val;
    Node *next;
    Node(int v) : val(v), next(nullptr) {}   // 构造函数：new Node(5) 就带初值
};

Node *reverseList(Node *head) {              // 反转链表：三个指针依次后移
    Node *prev = nullptr, *cur = head;
    while (cur != nullptr) {
        Node *nxt = cur->next;               // 先保存 next
        cur->next = prev;                    // 反转指针
        prev = cur;
        cur = nxt;
    }
    return prev;
}

int main() {
    Node *dummy = new Node(0);               // 假头结点：统一插入 / 删除操作
    Node *tail = dummy;
    for (int i = 1; i <= 5; i++) {
        tail->next = new Node(i);            // 尾插：1 2 3 4 5
        tail = tail->next;
    }
    // 删除值等于 3 的结点：dummy 让头结点也按同一套写
    Node *prev = dummy;
    while (prev->next != nullptr) {
        if (prev->next->val == 3) {
            Node *del = prev->next;
            prev->next = del->next;
            delete del;
        } else prev = prev->next;
    }
    Node *head = reverseList(dummy->next);   // 反转后：5 4 2 1
    for (Node *p = head; p != nullptr; p = p->next) cout << p->val << ' ';
    cout << '\n';
    return 0;
}""", note="反转的三步顺序不能乱：先保存 cur->next，再改 cur->next = prev，最后 prev = cur、cur = nxt；改指针前不保存后继，链表就断了。408 写法把 new Node(v) 换成 (LNode *)malloc(sizeof(LNode)) 并手动赋 val / next。", warn="空指针解引用和野指针是最常见 RE；delete / free 之后不要再访问该结点。"),
        S("十九、二叉树：三种递归遍历、递归建树与数组存树", p=[
            "二叉树结点：值 + 左孩子指针 + 右孩子指针。三种递归遍历只差“访问根”放在哪：先序（根左右）、中序（左根右）、后序（左右根）。",
            "递归建树：读入先序序列（用 0 或 '#' 表示空），按“建根 → 递归建左 → 递归建右”返回根指针。",
            "数组存树：完全二叉树可以用 2i（左）、2i+1（右）下标存（从 1 开始）；普通二叉树用 lc[i] / rc[i] 两个数组存左右孩子编号，省掉指针。"
        ], code=r"""#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
};

int seq[7] = {1, 2, 0, 0, 3, 0, 0};      // 先序序列，0 表示空
int pos = 0;
TreeNode *build() {                        // 递归建树：先根，再左，再右
    int v = seq[pos++];
    if (v == 0) return nullptr;
    TreeNode *t = new TreeNode(v);
    t->left = build();
    t->right = build();
    return t;
}
void preorder(TreeNode *root) {            // 先序：根 左 右
    if (root == nullptr) return;
    cout << root->val << ' ';
    preorder(root->left);
    preorder(root->right);
}
void inorder(TreeNode *root) {             // 中序：左 根 右
    if (root == nullptr) return;
    inorder(root->left);
    cout << root->val << ' ';
    inorder(root->right);
}

int main() {
    TreeNode *root = build();
    preorder(root); cout << '\n';          // 1 2 3
    inorder(root);  cout << '\n';          // 2 1 3

    vector<int> tree = {0, 1, 2, 3, 4, 5, 6, 7};  // tree[0] 不用，1 号是根
    for (int i = 1; i <= 3; i++) {
        cout << tree[i] << " -> L=" << (2 * i < (int)tree.size() ? tree[2 * i] : 0)
             << " R=" << (2 * i + 1 < (int)tree.size() ? tree[2 * i + 1] : 0) << '\n';
    }
    return 0;
}""", note="层序遍历用 queue：根入队，每次弹出队头并输出，再把非空的左右孩子入队；BFS 一层层出的就是这个顺序（queue<TreeNode*> q; q.push(root); while (!q.empty()) { TreeNode *t = q.front(); q.pop(); ... }）。递归建树要保证序列和空标记对得上：每次 build 先取一个值，0 就返回空，否则新建结点再递归左右。", warn="递归遍历不要漏 root == nullptr 的出口；new 出来的结点不会自动释放，机试题量小一般不用管，但别在循环里无限 new。"),
        S("二十、类、构造函数、运算符重载与继承", p=[
            "类是把数据和操作捆在一起，struct 也能有（struct 默认 public，class 默认 private）。构造函数在创建对象时自动调用；private 让外面不能直接改成员，只能通过函数访问。",
            "运算符重载：给类型加上运算符的行为，例如 operator+ 做向量相加；operator< 让结构体放进 sort / set；operator<< 让自定义类型能直接 cout。",
            "继承和虚函数：class Dog : public Animal 让 Dog 继承 Animal 的成员；虚函数 virtual 让通过基类指针调用时执行子类的实现（多态）。机试几乎不考，但看懂题解和 STL 源码要会。"
        ], code=r"""#include <bits/stdc++.h>
using namespace std;

struct Point {
    int x, y;
    Point(int x = 0, int y = 0) : x(x), y(y) {}      // 构造函数
    Point operator+(const Point &o) const {           // 重载 +：向量相加
        return Point(x + o.x, y + o.y);
    }
    bool operator<(const Point &o) const {            // 重载 <：先比 x 再比 y
        if (x != o.x) return x < o.x;
        return y < o.y;
    }
};
ostream &operator<<(ostream &out, const Point &p) {   // 重载 <<：直接 cout
    return out << '(' << p.x << ',' << p.y << ')';
}

class Counter {
private:
    int v;                                            // 外部不能直接改
public:
    Counter(int init = 0) : v(init) {}
    void add(int d) { v += d; }
    int get() const { return v; }
};

class Animal {
public:
    virtual void speak() const { cout << "...\n"; }   // 虚函数
    virtual ~Animal() {}                              // 虚析构函数
};
class Dog : public Animal {                           // 继承
public:
    void speak() const override { cout << "wang\n"; }
};

int main() {
    Point a(1, 2), b(3, 4);
    cout << a + b << '\n';                            // (4,6)
    vector<Point> ps = {{2, 1}, {1, 3}};
    sort(ps.begin(), ps.end());                       // 用 operator<
    for (auto &p : ps) cout << p << ' ';
    cout << '\n';                                     // (1,3) (2,1)

    Counter c; c.add(5);
    cout << c.get() << '\n';                          // 5

    Animal *ar = new Dog();
    ar->speak();                                      // wang（多态）
    delete ar;
    return 0;
}""", note="机试里类相关的内容考得很少，重点看懂构造函数、operator< 和 operator<<；把上面 struct Point 改成 class Point 就要加 public: 才能从外面访问。", warn="类里写了构造函数后，就不能再用大括号逐个成员初始化（除非没写任何构造函数）；运算符重载的参数和返回类型照着模板写，别自己发明。"),
        S("二十一、C++ 机试写法 vs 408 类 C 写法对照", p=[
            "408 大纲允许用 C 或 C++ 描述算法，但题干给的结构体、函数原型、数组全是 C 风格，参考答案也是手写逻辑；机试则怎么快怎么写。同一道题两边写法对照如下："
        ], table={"head": ["场景", "机试 C++17（蓝桥 / 复试）", "408 答题纸（类 C）"], "rows": [
            ["动态结点", "new Node(v); delete p;", "(LNode *)malloc(sizeof(LNode)); free(p);"],
            ["空指针", "nullptr", "NULL"],
            ["可变数组", "vector<int> a(n);", "int *a = (int *)malloc(sizeof(int) * (n + 1)); 或全局 int a[N];"],
            ["字符串", "string s; getline(cin, s);", "char s[100]; scanf(\"%s\", s);（'\\0' 结尾）"],
            ["传参改值", "引用 int &x", "指针 int *x，调用传 &x"],
            ["改头指针", "返回新头指针 或 Node *&L", "返回新头指针 或 LNode **L"],
            ["排序", "sort(a.begin(), a.end());", "手写插入 / 快排 / 堆 / 归并"],
            ["栈和队列", "stack<int> / queue<int>", "数组 + 栈顶 top / 队头队尾 head, tail"]
        ]}, note="两边的底层语法（循环、数组、函数、结构体、指针、递归）完全一样，只是容器和内存申请方式不同。准备 408 时用类 C 写法刷真题；准备蓝桥 / 机试时用 C++17 写快。408 题干一定会把 typedef struct ... 和函数原型写全，照抄即可，不要自己另起类型名；int A[] 参数、int Edge[MAXV][MAXV] 邻接矩阵、LNode *p 都是标准写法。",
          warn="408 答题纸只写算法函数（含必要的结构体定义），不写 main、不写输入输出；机试要写完整 main 并用 cin/cout 或 scanf/printf。"),
        S("二十二、手推一个完整程序", p=[
            "输入 5 个数：3 -2 7 0 -5，求最大值、最小值、总和。拿它逐轮跟踪变量，你就知道变量是怎么变的："
        ], table={"head": ["读入", "sum", "mx", "mn"], "rows": [
            ["初始", "0", "INT_MIN", "INT_MAX"],
            ["3", "3", "3", "3"],
            ["-2", "1", "3", "-2"],
            ["7", "8", "7", "-2"],
            ["0", "8", "7", "-2"],
            ["-5", "3", "7", "-5"]
        ]}, note="手推的价值：以后代码结果不对，你可以逐轮打印变量，和手推表对照，立刻知道哪一步错了。"),
        S("二十三、位运算与常用函数", p=[
            "位运算把整数当二进制按位操作，常用：x & 1 判奇偶；x >> 1 除以 2；x << 1 乘 2；x & (x - 1) 去掉最低位的 1（判 2 的幂、数 1 的个数）；x ^ y 异或（相同为 0、不同为 1，常用来找唯一出现奇数次的数）；__builtin_popcount(x) 数二进制里 1 的个数。",
            "常用函数：abs / llabs 绝对值；sqrt / sqrtl 开方；max / min / swap；gcd / lcm（C++17 <numeric>）；pow 返回浮点，整数幂建议手写快速幂；isdigit / isalpha / tolower / toupper 字符判断；printf(\"%.2f\") 或 fixed setprecision 控制小数位。"
        ], code=r"""#include <bits/stdc++.h>
using namespace std;

int main() {
    int x = 12;                                                      // 二进制 1100
    cout << (x & 1) << ' ' << (x >> 1) << ' ' << (x << 1) << '\n';    // 0 6 24
    cout << (x & (x - 1)) << ' ' << __builtin_popcount(x) << '\n';    // 8 2
    cout << (5 ^ 5) << ' ' << (5 ^ 3) << '\n';                       // 0 6
    cout << abs(-3) << ' ' << (int)sqrt(16) << ' ' << std::gcd(12, 18) << '\n';  // 3 4 6
    cout << max(3, 7) << ' ' << min(3, 7) << '\n';                   // 7 3
    double d = 1.0 / 3;
    printf("%.2f\n", d);                                              // 0.33
    return 0;
}""", note="位运算优先级比比较低：写 (x & 1) == 0 要加括号。sqrt 返回 double，开方范围大时用 sqrtl；整数平方根最好手调修正。pow(2, 3) 返回 8.0（浮点），不要直接和整数比较相等。", warn="不要把 ^ 当乘方；不要把 | 和 ||、& 和 && 写混；负数右移在 C++ 里是实现定义，别依赖它。"),
        S("二十四、交卷前检查：CE / WA / TLE / RE 与调试三招", p=[
            "报错分四类，处理顺序不同：编译错误（CE）先看行号和第一个报错，常见是漏分号、中文标点、变量没定义、类型不匹配；答案错误（WA）是能跑但结果不对，先查变量初值、整型溢出、循环边界和输出格式；运行错误（RE）是程序崩了，常见是数组越界、空指针、递归爆栈、除以 0；超时（TLE）是循环次数太多，先估数据范围对应的复杂度（约 10^8 次简单操作是 1 秒的上限）。",
            "调试三招：① 在可疑位置临时 cout << i << ' ' << x << '\\n'; 打印中间量，和手推表对照；② 自己造边界数据（n=1、全相同、全负数、最大值）；③ 还找不到就用暴力程序对拍（见《对拍与调试速查》）。"
        ], ul=[
            "交卷前：数组开大 5~10 个位置；大数组放全局；所有变量有初值；循环边界 0 基配 <、1 基配 <=。",
            "数据范围到 10^9 的求和 / 乘法换 long long，乘法写 1LL * a * b。",
            "多组数据每轮清空 cnt / vis / 数组（fill 或 assign）。",
            "输出格式和样例逐字符对上：空格、换行、小数位数。",
            "混用 cin 和 getline 时，中间加 cin.ignore。",
            "sort 比较函数不写 <=；lower_bound 前确认有序；map/set erase 后迭代器失效。"
        ], warn="不要同时改三四个地方再编译——每次只改一个猜测，改完立刻重测，否则你永远不知道是哪一处起了作用。")
    ],
    "problems": [
        ("A+B Problem", "https://www.luogu.com.cn/problem/P1001", [
            "题意：输入两个整数 a、b，输出 a+b。它没有任何算法，专门验收本篇第二节的骨架：include、main、cin、cout。",
            "写法：long long a, b; cin >> a >> b; cout << a + b << '\\n';。数据到 10^9 时 int 也够，但养成用 long long 的习惯，后面求和题不用改。",
            "坑点：输出只保留一个换行；不要多输出提示语。"
        ]),
        ("【深基2.练习2】三角形面积", "https://www.luogu.com.cn/problem/P5708", [
            "题意：给三角形三边 a、b、c，求面积，保留一位小数。",
            "写法：海伦公式 p = (a + b + c) / 2; area = sqrt(p * (p - a) * (p - b) * (p - c));，再用 printf(\"%.1f\\n\", area); 输出。a、b、c 要用 double，才能保住小数。",
            "坑点：p 和 area 定义成 int 会丢小数；sqrt 需要 <cmath>（bits 头文件已包含）。"
        ]),
        ("【深基2.例7】数字反转", "https://www.luogu.com.cn/problem/P5705", [
            "题意：输入一个 100 到 1000 之间、带一位小数的数（如 123.4），翻转输出（4.321）。",
            "写法：把它当字符串读入 string s; cin >> s;，然后从后往前输出 for (int i = (int)s.size() - 1; i >= 0; i--) cout << s[i];。",
            "坑点：用 int / double 算数位又麻烦又丢精度；s.size() 是无符号数，先转 int 再减 1。"
        ]),
        ("【模板】排序", "https://www.luogu.com.cn/problem/P1177", [
            "题意：给 n 个数，从小到大输出。验收 sort 和输入输出：vector<int> a(n); sort(a.begin(), a.end()); 再按空格输出。",
            "写法：n 到 10^5，用 cin 就先写 ios::sync_with_stdio(false); cin.tie(nullptr);",
            "坑点：最后一个数后面不要多输出空格；数据有重复值时 sort 照样正确，不用去重。"
        ]),
        ("【模板】堆", "https://www.luogu.com.cn/problem/P3378", [
            "题意：三种操作：1 x 插入 x；2 输出最小值；3 删除最小值。验收 priority_queue。",
            "写法：priority_queue<int, vector<int>, greater<int>> pq; 操作 1 就 pq.push(x)，操作 2 输出 pq.top()，操作 3 就 pq.pop()。",
            "坑点：默认 priority_queue 是大根堆，取最小值要写 greater<int>；删除最小值前堆保证非空。"
        ])
    ],
    "pitfalls": [
        "编译报 expected ';' → 上一行漏分号，或分号写成中文“；” → 看报错行和它上一行，把输入法切到英文。",
        "本地能跑，提交 RE → 数组越界、野指针、递归太深或除以 0 → 用边界数据测，检查下标最大值和 p != NULL。",
        "结果全错但不崩 → 局部变量没初始化，值是随机的 → 定义变量时立即写初值 0 / -INF / 1。",
        "求和、乘法结果变成负数或很小 → int 溢出 → 把 sum 或参与乘法的变量改成 long long，乘法写 1LL * a * b。",
        "小数题答案差一点或整数位被吞 → 整数除法 5/2=2，或 double 输出没设精度 → 先写 1.0*，输出用 printf(\"%.2f\") 或 fixed setprecision。",
        "链表改完指针就断了 → 改 p->next 前没保存原来的 next → 先 q = p->next; 再改。",
        "if (a = b) 条件永远成立 → 把比较写成了赋值 → 编译加 -Wall 看警告，比较一律用 ==。",
        "读完整行得到空串 → cin >> 后缓冲区里留着换行 → getline 前先 cin.ignore(numeric_limits<streamsize>::max(), '\\n');。",
        "多组数据第二组答案变大 → 上一轮的数组 / 计数器没清空 → 每组循环开头 fill 或 assign 清空。",
        "priority_queue 弹出的是最大值 → 默认大根堆 → 要最小的先加 greater<int>。",
        "sort 后程序崩溃或死循环 → 比较函数写了 <=，不满足严格弱序 → 相等返回 false。",
        "lower_bound 找不到还直接取值 → 没判断 it != end() 或 *it == x → 先判再取。"
    ],
    "selfcheck": [
        ("int a = 3; int *p = &a; *p = 5; 之后 a 是多少？", "5。p 存的是 a 的地址，*p 就是 a 本身。"),
        ("int 和 long long 大概能装多大？什么时候必须用 long long？", "int 约 ±2.1×10^9，long long 约 ±9.2×10^18；求和、累乘、两个大数相乘前先换 long long。"),
        ("for (int i = 0; i < n; i++) 和 for (int i = 1; i <= n; i++) 各执行几次？n=1 时呢？", "都执行 n 次；n=1 时都执行 1 次。从 0 配 <，从 1 配 <=，不要混。"),
        ("void f(int a[], int n) 里改 a[0] 会影响调用处的数组吗？为什么还要传 n？", "会。数组形参退化成了指针；函数内拿不到数组长度，所以必须额外传 n。"),
        ("多组数据：第一组答案正确，第二组开始变怪，先查什么？", "查上一轮的计数数组、vis、标记有没有清空（fill / assign），以及变量有没有定义在循环里。"),
        ("priority_queue<int> 默认是大根堆还是小根堆？怎么取最小值？", "默认大根堆；小根堆写 priority_queue<int, vector<int>, greater<int>>。"),
        ("stringstream 有什么用？", "把一行字符串当成输入流，配 getline(ss, token, ',') 按分隔符切分。"),
        ("408 答题纸上建链表结点、空指针、排序分别怎么写？机试 C++17 呢？", "408：(LNode *)malloc(sizeof(LNode))、NULL、手写排序；机试：new LNode、nullptr、sort。"),
        ("cin >> n; getline(cin, s); 为什么 s 可能是空串？", ">> 留下了 n 后面的换行，getline 立刻读到它；在中间先 ignore 掉这一行的剩余内容。")
    ],
    "links": [("C++ 常用写法速查", "foundation-zs-cpp-cheatsheet.html"), ("试机题：先把输入输出跑顺", "foundation-zs-intro-warmup.html"), ("STL 容器与常用接口", "stl.html"), ("对拍与调试速查", "foundation-zs-debug-cheatsheet.html")]
},
]