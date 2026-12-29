# 编辑和发布

- `md/class006.md` 是第 006 集的笔记源文件。用编辑器修改并保存为 UTF-8。
- `cpp/class006/Code01_FindNumber.cpp` 是这一集的二分查找源码。其他章节同样按编号分目录，每题的实现单独保存。
- 从仓库根目录运行 `npm install`，再运行 `node tools/sync-notes.js --preview` 可重新生成刚修改的笔记。运行 `python serve.py 8000 127.0.0.1`，访问 `http://localhost:8000` 预览。
- Windows 下双击 `同步到GitHub.bat`。脚本检查远程更新、重新生成改过的笔记，并列出要提交的文件。输入 `y` 后提交并推送当前 `main`，GitHub Pages 随后更新。需使用有仓库写权限的 Git 登录。
- 修改题目的小标题时，同步更新 `jishi/route-guides.json` 里该题对应的标题。生成器会检查标题和跳转，避免链接落到另一道题。

外部工具重新生成 `index.html`、`notes/` 或 `jishi/` 网页后，从仓库根目录运行 `python tools/update-source-links.py`，再运行 `python tools/update-source-links.py --check`。C++ 网页链接统一打开 UTF-8 预览，读者可以复制或下载 `.cpp`。Markdown 里保留相对的源码文件路径。

左神题单以 `index.html` 为唯一数据源（集号、题名、平台题号、阶段/专题归属都取自它，同一题的多个 C++ 版本已合并成一行）。`npm run build:zuo:html` 解析路线页生成 `jishi/zuo-data.json`、`jishi/zuo-data2.json`，并从 `jishi/zuo-probs-curated.json` 按「集号 + 题目代号」回填人工整理的真实难度和题面，再生成页面。改了 `index.html` 或新增课程后再跑一次，题单才会同步。

笔记页（`notes/classNNN.html`）是**生成**出来的，不要手改：`npm run build:notes` 把 `md/classNNN.md` 渲染成 HTML，数学公式走 KaTeX，标题锚点 `p1/p2…` 和题目锚点 `problem-…` 由 `jishi/route-guides.json` 注入。只重建改过的那几集可以写 `node tools/build-notes.js md/class006.md`。

`npm run build:all` 依次跑笔记、题单数据与页面、题库页三段，改完 md 或路线页后用这一条就够。

题库页（`题库.html`）上三个卡片的题数由 `npm run build:bank` 从数据算出，不要手改；`tools/build-bank-index.js` 只重写 `<!-- banks:start -->` 到 `<!-- banks:end -->` 之间的内容。

`index.html` 是手写的，`npm run fix:route` 会把每集/每专题/每阶段的题数文案改成实际行数，并列出「cpp 里有、路线页没挂成例题」的文件供人工判断（不自动加行，题名和讲解锚点是人工校对过的）。

路线页每题的「原题」和 md 里写的链接是两份独立文稿，`npm run check:links` 会把它们归一成「平台 + 题目号」再比对（洛谷 P2704 与牛客上同一题、POJ 3417 与 vjudge 的 POJ-3417、洛谷 CF438D 与 Codeforces 438D 都算一致）。确认过的「同题不同平台」写进 `jishi/link-aliases.json`，工具会当成同一道题；它只对「一边评测站、一边资料页」这种混挂报错。

**改完东西、提交之前，跑一次 `npm run check`。** 它会检查路线页计数与 C++ 链接、题库页数字、题单条数与路线页是否一致、每条题目的 md 笔记是否存在、全站每条题目的外链，以及 212 篇笔记是否还等于 md 的渲染结果（改了 md 忘了重新生成会被这条抓住）。检查不过就不要提交。CI（`.github/workflows/check.yml`）在每次 push 和 PR 时会跑同一个命令，所以忘了本地跑也会被拦下来。
