# 032【必备】位图

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

本集只有两个文件，但恰好是位图这条线的两端：

- `Code01_Bitset` 是**位图结构本身**——用 `int[]` 按位存 `0 ~ n-1` 的存在性，配一个和 `HashSet` 对拍的对数器 `main`；
- `Code02_DesignBitsetTest` 是 **LeetCode 2166「设计位集」**——在位图之上加 `flip()`（整体取反），并且要求 `all / one / count` 都是 `O(1)`。

两者共用同一套地址换算：`num / 32` 找字、`num % 32` 找位。区别在于 `Code02` 多了一个 `reverse` 懒标记和 `zeros / ones` 两个计数器，这三点是本集真正的考点。

题目标题取自 PPT 文件名 `算法讲解032【必备】位图.pptx`。

## 文件索引

| 题目 | 平台/题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 位图的实现（add / remove / reverse / contains） | 无外链，原 java 自带对数器 main | [Code01_Bitset.cpp](../cpp/class032/Code01_Bitset.cpp) | ACM 风格：无输入，跑 1 万次随机操作与 `HashSet` 对拍，打印「测试开始 … 测试结束」 |
| 2166. 设计位集 | LeetCode 2166 | [Code02_DesignBitsetTest.cpp](../cpp/class032/Code02_DesignBitsetTest.cpp) | LeetCode 接口类（无输入输出）；cpp 里补了本地 main，读 `n` + 指令流 |
| 本集对拍/边界测试 | — | [tests.cpp](../cpp/class032/tests.cpp) | 暴力模型对拍 + 10^6 位边界，输出 `all pass` |

类名、方法名、变量名（`set`、`zeros`、`ones`、`reverse`、`size`、`index`、`bit`）和中文注释都按原 java 保留。`Code02` 是 LeetCode 模式，**提交时把内层 `Bitset` 提到顶层**——这题要求的类名就是 `Bitset`，不是 `Solution`，文件头注释已写明。

---

## 一、位图：`num / 32` 找字，`num % 32` 找位

### 题目描述

维护一个 `0 ~ n-1` 的集合，只支持四种操作：

```
Bitset(int size)
void add(int num)        // 加入
void remove(int num)     // 删除
void reverse(int num)    // 存在则删、不存在则加（按位异或）
boolean contains(int num)
```

原 java 注释里写死了使用约束：「使用时 num 不要超过初始化的大小」。这句话不是客套——`add` 直接拿 `num / 32` 当下标写数组，越界就是 `ArrayIndexOutOfBoundsException`；C++ 里则是静默踩内存，连异常都没有。

### 思路推导（保留原作者顺序）

原作者给的第一个知识点是**向上取整**：

> a/b如果结果想向上取整，可以写成 : (a+b-1)/b
> 前提是a和b都是非负数

`n` 个位需要 `ceil(n/32)` 个 `int`。`n = 32` 时 `32/32 = 1` 恰好够；但 `n = 33` 时 `33/32 = 1` 就不够，所以必须 `(33 + 31)/32 = 2`。写成 `(n + 31) >> 5` 也对，但 `(n+31)/32` 更直白，编译器自己会优化成移位。

接着是四个操作怎么落到位运算上。设 `index = num / 32`、`bit = num % 32`、`mask = 1 << bit`：

| 操作 | 位运算 | 为什么 |
| --- | --- | --- |
| `add` | `set[index] \|= mask` | 或上 1，无论原来是 0 还是 1，结果都是 1（幂等） |
| `remove` | `set[index] &= ~mask` | 与上「除这一位以外全 1」的掩码，这一位必清 0（幂等） |
| `reverse` | `set[index] ^= mask` | 异或 1 就是取反；异或两次回原值（自反） |
| `contains` | `((set[index] >> bit) & 1) == 1` | 把目标位挪到最低位，与 1 取出 |

`add`/`remove` 的幂等性很重要：对同一个 `num` 连做两次 `add`，`ones` 这种计数不会翻倍（`Code01` 没有计数，但 `Code02` 有，所以 `Code02` 的 `fix` 必须先判断这一位原本是不是 0）。`reverse` 的自反性则保证「翻转两次等于没翻」。

`~(1 << bit)` 里的 `~` 不能省：`set[index] & (1 << bit)` 只是取出这一位，其他位保持原样，起不到清零作用。

### 状态定义

| 名字 | 含义 |
| --- | --- |
| `set[k]` | 第 `k` 个 32 位字，`set[k]` 的第 `j` 位表示数字 `32k + j` 是否存在 |
| `n`（构造函数参数） | 位图容量，合法下标 `0 ~ n-1`；数组长度 `(n + 31) / 32` |

没有 dp 表，也没有递归，状态就是这一整个数组：**一个 `int` 装 32 个布尔值**。相比 `bool[]` 省 32 倍空间（严格说 C++ 的 `bool` 占 1 字节，省 8 倍；相比 `HashSet<Integer>`，每个元素至少一个哈希桶 + 装箱对象，省得更多）。

### 转移

四个操作都是**单点状态转移**，没有循环：

```
add(num)      : set[num/32] |=  (1 << (num%32))
remove(num)   : set[num/32] &= ~(1 << (num%32))
reverse(num)  : set[num/32] ^=  (1 << (num%32))
contains(num) : (set[num/32] >> (num%32)) & 1
```

一次操作只碰一个 `int`，读写各一次，所以是严格 `O(1)`，且和 `n` 无关。这正是位图存在的意义：`n = 10^6` 时数组只有 31250 个 `int`（125 KB），全部落在 CPU cache 里。

### 复杂度

- 时间：构造 `O(n/32)`，`add` / `remove` / `reverse` / `contains` 均 `O(1)`。
- 空间：`O(n/32)` 个 `int`，即 `n` 个位 = `n/8` 字节。

### 易错点

1. **`1 << 31` 是未定义行为**。`num % 32` 可以等于 31，Java 的 `1 << 31` 恰好是 `Integer.MIN_VALUE`（合法），C++ 的 `int` 左移 31 位按标准是 UB。移植时统一写 `(int)(1u << bit)`。
2. **`contains` 里的 `>>`**：Java 的 `>>` 是算术右移（补符号位），C++ 对负数右移是实现定义行为。`& 1` 之后结果虽然一样，但严格说也是 UB 边缘，所以这里先转 `unsigned` 再右移。
3. **不检查越界**：原注释「num 不要超过初始化的大小」就是提醒，`Code01` 保持原样不检查（调用方保证），`tests.cpp` 里也没有越界用例。

### 正确性验证

原 java 的 `main` 本身就是对数器：`n = 1000`，`10000` 次随机操作，每次按 `Math.random()` 落进 `[0, 0.333)` / `[0.333, 0.666)` / `[0.666, 1)` 三个区间分别做 `add` / `remove` / `reverse`，同时用 `HashSet` 记录同样的语义，最后逐个下标比对 `contains`。这个 `main` 完整保留成了 `Code01_Bitset::test()`，本地跑过输出「测试开始 / 调用阶段开始 / 调用阶段结束 / 验证阶段开始 / 验证阶段结束 / 测试结束」，没有「出错了!」。

完整代码见 [Code01_Bitset.cpp](../cpp/class032/Code01_Bitset.cpp)。

---

## 二、LeetCode 2166：`reverse` 懒标记 + `zeros/ones` 双计数

### 题目描述

```
Bitset(int n)        // n 个位，初始全 0
void fix(int i)      // 第 i 位置 1
void unfix(int i)    // 第 i 位置 0
void flip()          // 所有位取反
bool all()           // 是否全 1
bool one()           // 是否至少一个 1
int count()          // 1 的个数
string toString()    // 返回这 n 位的状态串（第 0 位在最左边）
```

原 java 注释没写数据范围。LeetCode 上这题 `size` 到 `10^5` 量级、操作数到几万次——这个量级决定了 `flip` 不能真的去翻每一位，`count` 也不能每次去数。

### 思路推导（保留原作者顺序）

原作者先用注释把**位的含义**说清楚，这是整个设计的钥匙：

> 位图所有位的状态，维持原始含义
> 0 : 不存在
> 1 : 存在

然后是翻转之后：

> 位图所有位的状态，翻转了
> 0 : 存在
> 1 : 不存在

也就是说，结构里存的是**物理位**，用户看到的逻辑值是 `物理位 ^ reverse`。`reverse = true` 时两者恰好相反，`fix` 要做的就变成「把物理位清 0」而不是「置 1」。

于是 `fix` 被拆成两个互补分支，判据也反过来：

```cpp
if (!reverse) {
    if ((set[index] & (int)(1u << bit)) == 0) {   // 物理 0 → 置 1
        zeros--; ones++;
        set[index] |= (int)(1u << bit);
    }
} else {
    if ((set[index] & (int)(1u << bit)) != 0) {   // 物理 1 → 清 0
        zeros--; ones++;
        set[index] ^= (int)(1u << bit);
    }
}
```

两个分支的共同点是**只有真的改变了才动 `zeros/ones`**。如果不加判断直接改，重复 `fix` 同一个位置会让 `ones` 一路涨到超过 `size`，`all()` 和 `count()` 全跟着错。这也解释了为什么「`fix` 是幂等的」在位图层面是免费（`|=`），在计数器层面必须自己保证。

第二个关键决定：**`flip()` 不去翻数组，只翻标记**。

```cpp
void flip() {
    reverse = !reverse;
    int tmp = zeros;
    zeros = ones;
    ones = tmp;
}
```

`flip` 之后每一位的逻辑值都取反，所以「1 的个数」和「0 的个数」正好互换——`zeros/ones` 交换一下就是新答案，`set[]` 一个字节都不用动。这里如果忘了交换 `zeros/ones`，`count()` 立刻错；如果真去遍历数组取反，单次 `flip` 就是 `O(n/32)`，几万次 `flip` 直接超时。

第三个决定：**查询全部用计数器，不扫数组**。

- `all()` = `ones == size`；
- `one()` = `ones > 0`；
- `count()` = `ones`。

注意 `all()` 用的是 `ones == size` 而**不是**「每个字都是 `0xFFFFFFFF`」。原因是最后一字可能只用了前 `size % 32` 位，末尾多出来的位在 `reverse = true` 时会变成 1，此时「字全 1」和「逻辑全 1」不再等价。用计数器就绕开了这个坑，代价是 `zeros/ones` 必须时刻准确。

`toString` 是唯一 `O(n)` 的操作，因为题目就要这个长度。原作者的循环是「外层走字、内层走位」：

```cpp
for (int i = 0, k = 0, number, status; i < size; k++) {
    number = set[k];
    for (int j = 0; j < 32 && i < size; j++, i++) {
        status = ((unsigned)number >> j) & 1;
        status ^= reverse ? 1 : 0;
        builder.push_back((char)('0' + status));
    }
}
```

`i < size` 这个截断条件**不能删**。若 `n = 33`、`flip()` 之后不截断，就会把第 33 ~ 63 位（物理位全 1）也输出成 `'1'`，串长从 33 变成 64。这是这题最容易漏的边界。

### 状态定义

| 名字 | 含义 |
| --- | --- |
| `set[k]` | 第 `k` 个字的**物理位**；逻辑值 = 物理位 `^ reverse` |
| `size` | 位数（原 java `private final int size`） |
| `zeros` | 逻辑值为 **0** 的位数 |
| `ones` | 逻辑值为 **1** 的位数 |
| `reverse` | 懒翻转标记：`false` 物理 = 逻辑，`true` 物理 = 逻辑取反 |

不变式：**`zeros + ones == size`，且 `zeros/ones` 始终按逻辑值计数**。所有 `O(1)` 查询都建立在这个不变式上。

### 转移

| 操作 | 条件 | 动作 |
| --- | --- | --- |
| `fix(i)`，`reverse = false` | 物理位 0 | `zeros--, ones++, set |= mask` |
| `fix(i)`，`reverse = true` | 物理位 1 | `zeros--, ones++, set ^= mask` |
| `unfix(i)`，`reverse = false` | 物理位 1 | `ones--, zeros++, set ^= mask` |
| `unfix(i)`，`reverse = true` | 物理位 0 | `ones--, zeros++, set \|= mask` |
| `flip()` | 总是 | `reverse ^= 1`，`swap(zeros, ones)` |

四个分支合起来就是一句话：**`fix` 让逻辑位变 1，`unfix` 让逻辑位变 0，物理位怎么动取决于 `reverse`**。

### 复杂度

- 构造：`O(n/32)` 时间与空间。
- `fix` / `unfix` / `flip` / `all` / `one` / `count`：全部 `O(1)`。
- `toString`：`O(n)`，且只在查询时付一次，不是每次修改都付。

对比「`flip` 真翻转」的写法：单次 `O(n/32)`，几万次 `flip` 就是 `10^9` 量级，必然 TLE；再把 `count` 写成每次扫数组，又叠加一层 `O(n/32)`。懒标记 + 计数器是这题唯一能过的方式。

### 易错点

1. **`flip()` 忘交换 `zeros/ones`**：`count()` 直接返回旧值。
2. **`fix`/`unfix` 的两个分支写反**：`zeros/ones` 会持续漂移，`all()` 错得很隐蔽（小数据随机测都未必立刻抓到，必须靠对拍）。
3. **条件判断写成 `!=` 而不是 `==`**：`fix` 在非翻转态要判断「原本是 0 才动计数」，写反就变成「原本是 1 才动」，计数器立刻错位。
4. **`all()` 用字全 1 判断**：末尾多余的位会骗过它，必须用 `ones == size`。
5. **`toString` 漏 `i < size` 截断**：见上，`n` 不是 32 的倍数且 `flip` 过就会串长错。
6. **`size` 是 `final`**：C++ 的 `const` 成员只能在初始化列表里赋值，写成 `size = n;` 直接编译报错（这正是本次移植时实际撞到的第一个 error）。

完整代码见 [Code02_DesignBitsetTest.cpp](../cpp/class032/Code02_DesignBitsetTest.cpp)。

---

## 三、C++ 移植要点

| Java 写法 | C++ 写法 | 说明 |
| --- | --- | --- |
| `int[] set = new int[(n+31)/32]` | `vector<int> set; set.assign((n+31)/32, 0);` | Java 数组自动清零；`vector::assign` 也清零，语义一致。保留变量名 `set`（成员作用域内遮蔽 `std::set`，无歧义） |
| `1 << (num % 32)` | `(int)(1u << (num % 32))` | `num % 32` 可以等于 31，`int` 左移 31 位是 UB；先按 `unsigned` 移再转回，位模式与 Java 完全相同 |
| `(set[i] >> b) & 1` | `((unsigned)set[i] >> b) & 1u` | Java 的 `>>` 是算术右移；C++ 对负数右移是实现定义行为，转 `unsigned` 后逻辑右移，取值正确 |
| `Math.random()` | `mt19937` + `uniform_real_distribution<double>(0,1)` | 对数器里 `Math.random()` 既用来取 `decide` 也用来取随机下标，两者都保留 |
| `HashSet<Integer>` | `unordered_set<int>` | `add`/`remove`/`contains` 一一对应为 `insert`/`erase`/`count` |
| `private final int size` | `const int size;` + 初始化列表 | `const` 成员不能构造体内赋值，必须 `Bitset(int n) : size(n)` |
| `boolean reverse` | `bool reverse` | 成员名与 `std::reverse` 同名，成员查找优先，不会歧义；`flip()` 里 `reverse = !reverse` 正常 |
| `StringBuilder builder` | `string builder; builder.push_back(...)` | `append(int)` 在 Java 里拼的是十进制数字，C++ 必须显式 `(char)('0' + status)`，否则会把 0/1 拼成字符串 "0"/"1" 之外的字符 |
| `return builder.toString()` | `return builder;` | C++ 的 `std::string` 直接返回即可；方法名 `toString` 保留 |
| `public static void main` | `#ifndef NO_MAIN` 包住 `main` | `tests.cpp` 用 `#define NO_MAIN` + `#include` 复用同一份实现 |
| `int[]` 长度固定 | `vector<int>` | 本集数组大小构造时定死，`vector` 比裸 `new[]` 更容易写出无内存泄漏的代码；`Bitset` 没有析构负担 |

补充说明：

- **`set` 这个成员名**：`using namespace std;` 之后 `set` 也是 `std::set`，但成员名在类作用域内优先，`set[index]` 一定解析成成员，不会误用容器。为了忠实原 java，保留了这个名字。
- **掩码写法**：`Code01` 把 `(int)(1u << b)` 封装成 `static int bit(int b)`，五个调用点（`add`/`remove`/`reverse`/`contains`）统一用它，省得每处都写一长串强制转换；`Code02` 里 `bit` 已经是 `fix`/`unfix` 的局部变量（原 java 就叫这个名），所以那边直接内联写 `(int)(1u << bit)`，没有额外封装。
- **`Code02` 的本地 main**：读 `n`，之后按行读 `fix i` / `unfix i` / `flip` / `all` / `one` / `count` / `str`，仅用于手动验证，LeetCode 提交时整段删掉（`#ifndef NO_MAIN` 已经把它隔离）。
- **`Code01` 的 `main`**：原 java 的 `main` 就是对数器，没有任何输入，所以 C++ 的 `main` 直接调用 `Code01_Bitset::test()`，输出文字与 java 逐句一致。

---

## 四、正确性验证

`tests.cpp` 用 `#define NO_MAIN` 同时 include 两个实现，实际跑的检查：

1. **`Code01` 小规模随机对拍**：200 组，`n ∈ [1, 200]`，每组 300 次随机 `add`/`remove`/`reverse`，与 `vector<char>` 暴力模型逐位比对；每 997 步再中途全量校验一次，避免「最后一步凑巧对上」。
2. **`Code01` 字边界穷举**：`n ∈ {1, 2, 31, 32, 33, 63, 64, 65, 96, 127, 128, 129}`，每组 500 次随机操作；另有「逐位 exhaustive」（每次只开一位，全校验 `contains`，再关掉）和「幂等性」（`add` 两次、`reverse` 两次、`remove` 两次），专门打 `num % 32 == 31` 的最高位。
3. **`Code01` 大边界**：`n = 1000` / `100000` / `1000000`，分别 2 万 / 2 万 / 20 万次随机操作后全量比对；另有 `n = 10^6` 只开最后一位 `n-1` 的用例（`n-1` 落在最后一个字的最低位），确认不污染其他位、`reverse` 两次能还原。
4. **`Code02` 随机对拍**：300 组，`n ∈ [1, 70]`，每组 120 次随机 `fix`/`unfix`/`flip`，**每一步**都比较 `all()`、`one()`、`count()`，小规模下每步都比较 `toString()`。
5. **`Code02` 字边界**：`n ∈ {1, 2, 31, 32, 33, 63, 64, 65, 96, 127, 128, 129, 1000}`，每组 400 次操作，同样逐操作对拍。
6. **`Code02` 极端状态**：`n = 1` 走完 `fix → flip → 翻转态 fix → 再 flip` 的完整状态机（验证翻转态下 `fix` 是清物理位）；`n = 32` 全部 `fix` 后 `toString == 32 个 '1'`、`unfix(31)`、再 `flip` 检查第 31 位（`1 << 31` 符号位）；`n = 1000` 全 1 后 `flip` 变全 0 且 `one() == false`。
7. **`Code02` 大边界**：`n = 100000` 跑 2 万次随机操作（每 251 步比一次 `toString`），另有全 `fix` 后逐字符检查 10 万个 `'1'`、`unfix(n-1)`、`flip` 后 `count() == 1`。

实际运行结果：`all pass (558 组检查)`；三个文件用 `g++ -std=c++17 -O2 -Wall`（另外加了 `-Wextra`）编译均 0 error、0 warning。`Code01.exe` 的对数器实际运行输出「测试开始 … 测试结束」，全程没有打印「出错了!」。`Code02.exe` 手动喂了 `5 / fix 0 / fix 4 / str / count / one / flip / str / all`，输出 `10001 / 2 / true / 01110 / false`，与手算一致。

---

## 本集小结

- 位图的核心只有一句：**`num / 32` 定字、`num % 32` 定位**，`add` 用 `|=`、`remove` 用 `&= ~`、`reverse` 用 `^=`、`contains` 用 `>> & 1`。四个操作都是 `O(1)`，空间 `n/8` 字节。
- `(n + 31) / 32` 是向上取整，`n` 不是 32 的倍数时少算一个字就会越界；这是位图第一个必须背对的式子。
- `1 << 31` 是 Java 的合法写法、C++ 的 UB：移植时统一 `(int)(1u << bit)`；负数右移同理，先转 `unsigned`。
- LeetCode 2166 的三个支点：**`reverse` 懒标记**（`flip` 从 `O(n/32)` 降到 `O(1)`）、**`zeros/ones` 互换**（`count`/`all`/`one` 全 `O(1)`）、**只在真正改变时动计数器**（保证幂等，`fix` 两次不会让 `ones` 加两次）。
- `all()` 必须用 `ones == size`，不能用「每个字都是 `0xFFFFFFFF`」——末尾多余的位在翻转态下是 1，会把判断骗过去。
- `toString` 的 `i < size` 截断不能删，否则 `n` 非 32 倍数时串长会错。
- 位图这类「一个 `int` 当 32 个 `bool`」的结构，本质是用位运算换空间局部性；一旦加上「整体翻转」这种批量操作，就要引入懒标记，这和线段树的 lazy tag 是同一个思想。