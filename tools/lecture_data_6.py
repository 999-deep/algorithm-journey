from lecture_lib import S

TOPICS = [
{
    "id": "zs-cpp-intro",
    "file": "foundation-zs-cpp-intro.html",
    "eyebrow": "入门铺垫 · 零基础语法",
    "title": "C++ 入门：从第一行代码到能写题",
    "essence": "这条路线里所有课都默认你会 C++：会读入、会循环、会数组、会写函数、会用 vector 和 sort。这一篇把这条默认补齐：按“先跑起来，再懂为什么”的顺序，从 main 函数、变量、分支循环讲到数组、字符串、函数、结构体、指针、vector 和 sort；每节同时给出蓝桥机试的 C++17 写法和 408 答题纸的类 C 写法。",
    "toc": True,
    "sections": [
        S("一、它解决什么问题，怎么用这一篇", p=[
            "这条路线里所有课都默认你会 C++：能看懂 int main()，能写 for 循环，会用数组、函数、vector 和 sort。如果你还停在“知道大概意思、自己写就卡住”的阶段，先在这一篇停下来，把语法补到能独立写完一段 50 行的程序，再回去看 001 集和真题。",
            "两条战线的写法不同，但语法同源：蓝桥 / 复试机试写 C++17，可以放心用 vector、string、sort；408 初试算法题写在答题纸上，题干给的是 C 风格的结构体和数组，要会写 typedef struct、int A[]、malloc。这一篇以 C++17 为主线（先保证代码能编译、能跑），第十二节集中对照 408 的类 C 写法。"
        ], ul=[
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
        S("三、变量、类型与范围：数据放在哪", p=[
            "变量是内存里一块有名字的空间；类型决定它占几个字节、能存多大、怎么运算。选错类型最直接的后果是溢出：结果超出范围后会绕回负数或变成错误值。"
        ], table={"head": ["类型", "大约范围 / 精度", "什么时候用"], "rows": [
            ["int", "±2.1×10^9", "计数、下标、普通整数"],
            ["long long", "±9.2×10^18", "求和、累乘、10^18 级数据"],
            ["double", "约 15 位有效数字", "小数、平均值、坐标、开方"],
            ["char", "一个字符（ASCII 码 0~127）", "字符判断、字符串"],
            ["bool", "true / false", "标记、判断结果"]
        ]}, code=r"""#include <bits/stdc++.h>
using namespace std;

int main() {
    int n = 10;
    long long sum = 0;          // 求和用 long long，防止溢出
    bool ok = true;             // 布尔标记
    char c = 'A';               // 一个字符
    for (int i = 1; i <= n; i++) {
        sum += i;
    }
    double avg = 1.0 * sum / n; // 1.0 把除法变成小数除法
    cout << sum << ' ' << fixed << setprecision(2) << avg << '\n';
    cout << (ok ? "yes" : "no") << ' ' << c << '\n';
    return 0;
}""", note="变量定义时就给初值：int cnt = 0;。局部变量不初始化时里面是随机值，累加、计数、求最大值都会错。const int N = 100005; 用来定义常量（数组大小、模数、无穷大）。", warn="整数除法 5 / 2 等于 2（向零取整），要得到 2.5 必须写 5.0 / 2 或 1.0 * sum / n；int 上限约 2.1×10^9，n 个 10^9 相加或两个 10^9 相乘，提前开 long long，乘法写 1LL * a * b。"),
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
}""", note="循环边界只有两条规矩：从 0 开始就写 i < n（访问 0..n-1），从 1 开始就写 i <= n，整份代码统一一种；把 n=1 代进去看循环执行几次，是检查边界最快的办法。do { ... } while (条件); 先执行一次再判断，注意最后有分号；switch 用于整数分支，记得每个 case 后写 break。", warn="死循环三件套：while 条件里的变量没更新、for 漏写 i++、i-- 写成 i++ 导致条件永远成立。"),
        S("六、数组：一排连续的格子", p=[
            "数组是一段连续的存储空间，靠下标访问：int a[100]; 的合法下标是 0..99，a[0] 是第一个，a[99] 是最后一个。数组本身不检查越界，访问 a[100] 是未定义行为——可能本地没事，提交就 RE 或改掉别的变量。所以比赛里习惯多开几个：const int N = 100005; int a[N];。",
            "初始化：int a[5] = {0}; 把元素全部清 0；写在 main 外面的全局数组默认全 0，而且能开得比局部数组大（局部大数组会爆栈）。二维数组 int g[105][105]; 就是矩阵 / 网格，g[i][j] 表示第 i 行第 j 列；图的邻接矩阵 int Edge[MAXV][MAXV]; 也是这个写法。"
        ], code=r"""#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
int a[N];  // 全局数组：默认全 0，容量大

int main() {
    int n; cin >> n;
    int mx = INT_MIN, sum = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        mx = max(mx, a[i]);
        sum += a[i];
    }
    cout << "max=" << mx << " sum=" << sum << '\n';
    for (int i = 0, j = n - 1; i < j; i++, j--) swap(a[i], a[j]);  // 逆置
    for (int i = 0; i < n; i++) cout << a[i] << ' ';
    cout << '\n';
    return 0;
}""", note="数组作函数参数：void f(int a[], int n) 里的 a[] 实际是指针，函数里改 a[i] 会影响原数组；但函数不知道长度，必须再传一个 n——这是 408 最常见的手写函数签名。二维数组作参数要写第二维长度：void f(int g[][MAXV], int n)，或者干脆用全局数组。", warn="数组越界不会报错，而是悄悄改到旁边的变量：int a[5]; a[5] = 1; 可能改掉别的局部变量。结果莫名其妙变了，先查下标有没有多走一步。"),
        S("七、char 与字符串：读入、遍历、比较", p=[
            "char 存一个字符，本质是 1 字节的整数（ASCII 码）：'0' 是 48，'A' 是 65，'a' 是 97。所以 'c' - '0' 能把字符转成数字，'a' + 1 就是 'b'。",
            "C 风格字符串是 char 数组，末尾多存一个 '\\0' 表示结束：char s[100] = \"abc\";。strlen(s) 数到 '\\0' 为止，strcmp(a, b) 比较，strcpy(a, b) 复制（需要 <cstring>）。C++ 的 string 更好用：可以 + 拼接、== 比较、s[i] 取字符、s.size() 取长度、s.substr(1, 3) 取子串、s.find(\"ab\") 找位置（找不到返回 string::npos）。"
        ], code=r"""#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    getline(cin, s);                 // 读一整行（可含空格）
    int digits = 0;
    for (char c : s) {               // 范围 for：依次取每个字符
        if (c >= '0' && c <= '9') digits++;
    }
    cout << "len=" << s.size() << " digits=" << digits << '\n';

    char c = '7';
    int v = c - '0';                 // 字符转数字：7
    string t = to_string(v);         // 数字转字符串："7"
    int w = stoi("123");             // 字符串转整数：123
    cout << v << ' ' << t << ' ' << w << '\n';
    return 0;
}""", note="读入规则：cin >> s 遇到空格就停，只能读一个词；要读带空格的一整行用 getline(cin, s)。如果前面用 cin >> n 读过整数，后面紧跟 getline 会读到空行——先写一句 cin.ignore(numeric_limits<streamsize>::max(), '\\n'); 把行尾吃掉。408 初试的串（KMP、模式匹配）主要考选择题，手写算法题里字符串很少出现；蓝桥机试 string 足够，了解 char 数组和 '\\0' 是为了看懂 C 代码。", warn="s.size() 是无符号数，和 int 比较或参与减法时先转 (int)s.size()，否则 s.size() - 1 在 s 为空时会变成一个很大的正数。"),
        S("八、函数、引用与递归", p=[
            "函数把一段逻辑封起来：返回类型 函数名(参数列表) { 函数体; return 结果; }。没有返回值写 void。主函数只负责读入—调用—输出，具体逻辑交给函数，既清楚也方便单独测试。",
            "C++ 有三种传参方式，区别在于函数里改参数会不会影响外面：值传递（int x）只是复印一份，改不到原变量；指针传递（int *p，调用时传 &x）通过地址改原变量；引用传递（int &x，C++ 特有）相当于给原变量起了个外号，函数里写 x = 1 就是改外面。"
        ], code=r"""#include <bits/stdc++.h>
using namespace std;

void swapByPtr(int *a, int *b) { int t = *a; *a = *b; *b = t; }  // 指针：传地址
void swapByRef(int &a, int &b) { int t = a; a = b; b = t; }       // 引用：函数里改就是改外面
int sumArray(int a[], int n) {            // 数组作参数：a 实际是指针，必须另外传长度
    int s = 0;
    for (int i = 0; i < n; i++) s += a[i];
    return s;
}
int fact(int n) {                          // 递归：先写出口，再写本层
    if (n <= 1) return 1;
    return n * fact(n - 1);
}
int main() {
    int x = 1, y = 2;
    swapByPtr(&x, &y); cout << x << ' ' << y << '\n';
    swapByRef(x, y);   cout << x << ' ' << y << '\n';
    int a[3] = {1, 2, 3};
    cout << sumArray(a, 3) << ' ' << fact(5) << '\n';
    return 0;
}""", note="递归就是函数调用自己：必须有能停下来的出口（if (n <= 1) return 1;），并且每一层都要向出口靠近（n - 1）。手推 fact(4) = 4 * 3 * 2 * 1 = 24：从 fact(4) 展开到 fact(1)，再一层层乘回来。408 答题纸上的算法通常写成 int f(int A[], int n) 或 void f(LNode *L) 这样的函数，不写 main、不写 cin/cout。", warn="递归没有出口或出口到不了，会不断压栈直到栈溢出（RE）；递归深度超过几千层就要改写成循环。"),
        S("九、结构体、typedef 与构造函数", p=[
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
        S("十、指针、数组与动态内存", p=[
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
        S("十一、vector、sort 与常用容器", p=[
            "机试里最常用的不是原生数组，而是 vector：会自己变长的数组。vector<int> a(n); 开 n 个 0；a.push_back(x) 在末尾加一个；a.size() 是长度；a[i] 照样用；for (int x : a) 可以遍历。二维用 vector<vector<int>> g(n, vector<int>(m));。",
            "sort 把区间从小到大排：sort(a.begin(), a.end());；从大到小 sort(a.begin(), a.end(), greater<int>());；自定义规则就传 lambda。lower_bound 在有序数组里二分找第一个 >= x 的位置。"
        ], table={"head": ["容器 / 工具", "常用写法", "什么时候用"], "rows": [
            ["vector 变长数组", "vector<int> a; push_back / size / clear / 范围 for", "动态长度、图邻接表、大多数题"],
            ["string", "substr / find / to_string / stoi", "字符串、数字与字符串互转"],
            ["pair", "pair<int,int> p = {1, 2}; p.first / p.second", "捆两个数、存坐标 / 边权"],
            ["stack 栈", "stack<int> st; push / top / pop / empty", "括号匹配、单调栈、表达式求值"],
            ["queue 队列", "queue<int> q; push / front / pop / empty", "BFS、层序遍历"],
            ["priority_queue 堆", "priority_queue<int> pq;（默认大根堆，小根堆加 greater<int>）", "Dijkstra、取最值"],
            ["map / set", "map<int,int> mp; mp[x]++ / set<int> s; insert / count", "计数、自动排序去重（机试用）"]
        ]}, code=r"""#include <bits/stdc++.h>
using namespace std;

int main() {
    int n; cin >> n;
    vector<int> a(n);
    for (int &x : a) cin >> x;        // 引用遍历，读入到数组里
    sort(a.begin(), a.end());          // 升序
    int p = lower_bound(a.begin(), a.end(), 5) - a.begin();  // 第一个 >=5 的下标
    cout << "first>=5 pos=" << p << '\n';
    map<int, int> cnt;                 // 统计每个数出现次数
    for (int x : a) cnt[x]++;
    for (auto &kv : cnt) cout << kv.first << ':' << kv.second << ' ';
    return 0;
}""", note="什么时候不能用 STL：408 初试要你手写排序、手写栈队列、手写链表结点，答题纸上是类 C 写法；机试（蓝桥、复试上机）才用 vector / sort / map。两种场景别混。", warn="vector 不要用 memset 清空（它里面存的是地址），用 fill(a.begin(), a.end(), 0) 或 a.assign(n, 0)；排序前确认数组确实有序再用 lower_bound，否则结果是错的。"),
        S("十二、C++ 机试写法 vs 408 类 C 写法对照", p=[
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
        S("十三、手推一个完整程序，认识三类报错", p=[
            "输入 5 个数：3 -2 7 0 -5，求最大值、最小值、总和。拿它逐轮跟踪变量，你就知道变量是怎么变的："
        ], table={"head": ["读入", "sum", "mx", "mn"], "rows": [
            ["初始", "0", "INT_MIN", "INT_MAX"],
            ["3", "3", "3", "3"],
            ["-2", "1", "3", "-2"],
            ["7", "8", "7", "-2"],
            ["0", "8", "7", "-2"],
            ["-5", "3", "7", "-5"]
        ]}),
        S("十四、三类报错与调试三招", p=[
            "报错分三类，处理顺序不同：编译错误（CE）先看行号和第一个报错，常见是漏分号、中文标点、变量没定义；运行时错误（RE）是程序崩了，常见是数组越界、空指针、递归爆栈、除以 0；答案错误（WA）是能跑但结果不对，先查变量初值、整型溢出、循环边界和输出格式。",
            "调试三招：① 在可疑位置临时 cout << i << ' ' << x << '\\n'; 打印中间量，和手推表对照；② 自己造边界数据（n=1、全相同、全负数、最大值）；③ 还找不到就用暴力程序对拍（见《对拍与调试速查》）。"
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
        "读完整行得到空串 → cin >> 后缓冲区里留着换行 → getline 前先 cin.ignore(numeric_limits<streamsize>::max(), '\\n');。"
    ],
    "selfcheck": [
        ("int a = 3; int *p = &a; *p = 5; 之后 a 是多少？", "5。p 存的是 a 的地址，*p 就是 a 本身。"),
        ("int 和 long long 大概能装多大？什么时候必须用 long long？", "int 约 ±2.1×10^9，long long 约 ±9.2×10^18；求和、累乘、两个大数相乘前先换 long long。"),
        ("for (int i = 0; i < n; i++) 和 for (int i = 1; i <= n; i++) 各执行几次？n=1 时呢？", "都执行 n 次；n=1 时都执行 1 次。从 0 配 <，从 1 配 <=，不要混。"),
        ("void f(int a[], int n) 里改 a[0] 会影响调用处的数组吗？为什么还要传 n？", "会。数组形参退化成了指针；函数内拿不到数组长度，所以必须额外传 n。"),
        ("408 答题纸上建链表结点、空指针、排序分别怎么写？机试 C++17 呢？", "408：(LNode *)malloc(sizeof(LNode))、NULL、手写排序；机试：new LNode、nullptr、sort。"),
        ("cin >> n; getline(cin, s); 为什么 s 可能是空串？", ">> 留下了 n 后面的换行，getline 立刻读到它；在中间先 ignore 掉这一行的剩余内容。")
    ],
    "links": [("C++ 常用写法速查", "foundation-zs-cpp-cheatsheet.html"), ("试机题：先把输入输出跑顺", "foundation-zs-intro-warmup.html"), ("STL 容器与常用接口", "stl.html"), ("对拍与调试速查", "foundation-zs-debug-cheatsheet.html")]
},
]