# 《算法通关》C++17 转写规范（内部规范，所有 agent 必须严格遵守）

## 总目标
把 `D:\...\zuo-src\algorithm-journey-main\src\classXXX\*.java` 转成 C++17，
产出 `cxx-notes\cpp\classXXX\*.cpp`（一 Java 一 CPP）和 `cxx-notes\md\classXXX.md`（每集一篇讲解）。

## 硬性目录约定
```
cxx-notes/
  md/class001.md              <- 每集一篇讲解
  cpp/class001/               <- 每集一个目录
    Code01_XXX.cpp            <- 1 个 java 对应 1 个 cpp，文件名 = java 文件名把 .java 换成 .cpp
    ...
    tests.cpp                 <- 该集所有题的对拍/边界测试（单独存放）
```
**不保留 java 副本**，只要 cpp 和 md。

## 禁止事项
1. **禁止把多个 java 合并成一个 cpp**。一个 java 文件 = 一个 cpp 文件。
2. **禁止改题目的类名**。原 Java 类名 `Code01_WindyNumber` 在 C++ 里保留为 `struct Code01_WindyNumber`。
3. **禁止删除原作者的注释、题目链接、多版本实现**。原 Java 里的中文注释逐条保留。
4. **禁止 `/* 见上 */` 之类的占位代码**，每个 cpp 必须能单独编译。
5. **禁止把测试代码塞进实现文件**（除非那就是原作者的 `main`）。

## 单个 cpp 文件模板
```cpp
// ============================================================
// 第 NNN 集【标题】  ·  Code01_XXX
// 题目：<题目名>
//   <1~3 行题意>
// 题目链接：<原 java 里的测试链接>
// 原文件  ：src/classNNN/Code01_XXX.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_XXX.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_XXX {

    static const int MAXN = ...;
    inline static int arr[MAXN];   // 类内静态数组用 inline static（C++17）

    // 原方法，保留方法名和变量名
    static int solve(...) { ... }
};

#ifndef NO_MAIN
int main() {
    // 原 Java main 的输入输出逻辑
    return 0;
}
#endif
```

要点：
- 类内静态成员用 `inline static`，避免类外定义。
- 类内成员函数体可以调用后面才定义的静态成员函数（complete-class context），**不要既写前置声明又写定义**（会报 cannot be overloaded）。
- `#ifndef NO_MAIN` 包住 main，方便 tests.cpp 用 `#define NO_MAIN` + include。

## 输入输出模式
- **洛谷 / 牛客 / ACM 模式**（原 java 里用 BufferedReader/StreamTokenizer 读输入）：
  写完整 `main`，按原 java 的输入格式读、按原格式输出。提交时类名改成 `Main` 即可（原 java 注释里也这么写）。
- **LeetCode 模式**（原 java 里是 `public int xxx(...)` 方法、没有 main）：
  类名保留原名（如 `struct Code04_DigitCount1`），文件头注释写明「提交 LeetCode 时把类名改成 Solution」。
  **不要**在同一文件里同时定义 `class Solution` 和原名类（会和 tests.cpp 的其他题冲突）。
- 需要多个版本的（如 `findIntegers1` / `findIntegers2`），两个都保留，并在注释里说明关系。

## tests.cpp 模板
```cpp
#define NO_MAIN
#include "Code01_XXX.cpp"
#include "Code02_XXX.cpp"

int main() {
    // 暴力对拍 + 边界
    cout << "all pass\n";
    return 0;
}
```
- 每集**必须**有 tests.cpp，且必须真的跑通（编译 + 运行输出 all pass）。
- 小数据暴力对拍 + 大边界（题目允许的最大值）检查。
- 大边界无法暴力的，用另一份独立实现交叉验证，或用数学不变量（如「各数码出现次数之和 == 位数之和」）。

## 编译验证（必须做，做完再交）
```powershell
$env:Path="C:\Users\16581\Desktop\deeoseek\toolchain\w64devkit\bin;"+$env:Path
$env:TEMP="C:\Users\16581\Desktop\deeoseek\toolchain\tmp"; $env:TMP=$env:TEMP
cd "C:\Users\16581\Desktop\deeoseek\cxx-notes\cpp\classNNN"
# 逐个编译（不许有 error，最好没有 warning）
g++ -std=c++17 -O2 -Wall -o X.exe X.cpp
g++ -std=c++17 -O2 -Wall -o tests.exe tests.cpp
.\tests.exe
```
`tests.exe` 必须打印 `all pass`。

## md 规范（md/classNNN.md）
1. 一级标题 `# NNN【标题】`
2. 「文件索引」表格：题目 | 平台/题号 | C++ 文件（相对链接 `../cpp/classNNN/xxx.cpp`）| 输入输出
3. 每题一节：题目描述、思路推导（**保留原作者的推导顺序和关键解释**）、状态定义、转移、复杂度、易错点
4. 代码**不要整段粘贴**到 md（代码在 cpp 里），但关键片段（3~10 行）可以引用，并注明「完整代码见 xxx.cpp」
5. 「C++ 移植要点」小节：写清楚和 Java 的差异（溢出、移位、数据范围、输入输出方式）
6. 「正确性验证」小节：列出 tests.cpp 实际跑了哪些检查
7. 「本集小结」
8. 中文，术语准确；不确定的不要编（如题目数据范围必须核对原 java 注释或题面）

## 质量标准
- 每个 cpp 编译 0 error，0 warning（`-Wall`）。
- tests.cpp 必须通过。
- md 不能是空壳，每题至少 20 行实质推导。
- 修正原 Java 的 bug 时，必须在注释和 md 里明确标注「原版有 X 问题，这里改成 Y，原因 Z」。