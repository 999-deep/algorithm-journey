# cxx-notes 笔记重写规范（196 集）

本文件是给每个批次执行者的唯一标准。样板：`md/class009.md`、`md/class067.md`、`md/class122.md`（已按本规范重写，先读这三篇再动手）。

## 1. 数据来源与事实边界

- 原 Java 全集：`zuo-src/algorithm-journey-main/src/classNNN/`（只读，禁止修改、禁止复制进本项目）。
- C++ 实现：`cpp/classNNN/*.cpp`（一 java 一 cpp；只有实现文件，别新建）。
- PPT 前置知识：`zuo-src/algorithm-journey-main/ppt/` 下该集 pptx，解压后读 `ppt/slides/slide1.xml`，取「前置知识：」后面的原话（常见写法「讲解0xx 标题」）。**必须原话**，没写就说「PPT 未标注」。
- 已有笔记：`md/classNNN.md` 是重写前的旧稿，可参考题名、复杂度、易错点，但**不能照抄，旧结论要重新核对**。
- 题目链接：只保留已核对过的原题链接（LeetCode cn、洛谷、牛客 acm 模式）；不确定的宁可不写，并在验证记录里标「待核实」。

## 2. Markdown 结构（必须照此排）

```
# NNN【难度】标题

> **适用范围**：…（沿用旧稿这一行，别改硬事实）

**本集解决什么**：2~3 句，说清这一集把哪个问题一次性解决。

**先学什么**：PPT 原话 + 必要的 `[NNN 标题](../notes/classNNN.html)` 链接（前置课必须存在且指向真实集号）。

## 题目目录

- [题名](#p1)
- [题名](#p2)

**文件**：每题给 `[文件名.cpp](../cpp/classNNN/文件名.cpp)` 可点链接；本集还有 tests.cpp 就一起给。

---

## 一、Code01：题名

**关键观察**：…
**为什么按这几版演进**（有多版时）：…
**状态与不变量**：…
**关键一步**：贴那几行而不是大段抄源码。
**边界与易错**：…
**自测**：输入 + 预期输出 + 能抓到什么错（跑过的写「本次已运行」）。
**复杂度**：…

（每题一节，编号 一、二、三…）

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
…

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：…
- 自测实跑：…

</details>
```

硬性约定：

- 题目标题用 `## 一、CodeNN：题名`，`##` 会在渲染时变成 `<h3>` 并自动带 `id="pN"`，目录里 `#pN` 必须与之一一对应。
- 如果一集有一节纯原理铺垫（不对应任何 Code），它也可以占一个 `##` 编号，但必须排在最前并进目录（如 122）。
- 每集题目数量与顺序以实际 cpp 文件为准，不凭空加题、不合并多版文件（多版在各题正文里说明）。
- 没有 cpp 文件的集（如 008/029/088 纯理论）：只写原理小节，不造例题、不造链接，目录可写「本集无配套题」。

## 3. 内容要求（用户明确提过的）

- 课内例题按原视频顺序讲，不额外列「回做」建议。
- 每题自测 1~2 个，优先选能区分典型错误的样例；常规重复自测可省。
- 只用实际跑过的检查标「通过/已运行」；没跑的写「建议自测」。
- 保留前置课、关键观察与推导、适用条件、数据范围、独立源码、原有原题链接。
- 入门题用小例子讲清（手推第一步）；高阶题保留推导深度。
- 疑点就地标「待核实：…」，不许编。

## 4. 编译与自测（必须真跑）

工具链：`../toolchain/w64devkit/bin/g++.exe`（GCC 16.2）。

```powershell
$env:TMP="C:\Users\16581\Desktop\deeoseek\cxx-notes\tmpdir\tmp"; $env:TEMP=$env:TMP
New-Item -ItemType Directory -Force -Path $env:TMP | Out-Null
& "..\toolchain\w64devkit\bin\g++.exe" -std=c++17 -O2 -Wall -o tmpdir\xxx.exe cpp\classNNN\Code0X_YYYY.cpp
```

- 栈溢出风险集加 `"-Wl,--stack,268435456"`（PowerShell 里要整体加引号）。
- 跑 tests：`g++ ... tests.cpp -o tmpdir\t.exe` 后 `.\tmpdir\t.exe`，应输出 `all pass`。
- **只重跑改动过或能抓具体风险的代码**，不必把没动过的全套重跑。
- 把真实输出原样记进文末折叠区，不美化。

## 5. 锚点与链接（生成器已处理，别手改 html）

- 只写 `md/`，然后跑 `node ../toolchain/build-notes.js md/classNNN.md` 生成 `notes/classNNN.html`。
- `../index.html` 的「讲解」链接靠 `cxx-notes/jishi/route-guides.json` 的 `sections` 绑定，`toolchain/gen-route4.js` 会自动在对应标题处插 `id="problem-…"`。**不要手工改 notes 的 html**，重跑 build-notes 后由 gen-route4 重新绑定。
- md 里的内部跳转只允许 `../notes/classNNN.html`（存在的集）和 `#pN`。

## 6. 交付格式（每批）

改完一批，回报：

1. 处理了哪些集号（逗号分隔）；
2. 每集编译结果（0 error / 0 warning 或具体报错）；
3. 每集自测实跑输出摘要；
4. 标了「待核实」的点清单；
5. 有没有改 cpp（原则上不允许改；必要改要单独列出原因）。

## 7. 禁止

- 不提交 git、不推送线上、不动 `zuo-src`、不改 `cpp/` 里的实现（除非确认为 bug 且单独报告）。
- 不生成新的页面文件、不改 `toolchain` 下的生成器（除非用户另行要求）。
