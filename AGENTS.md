# 编辑和发布

- `md/class006.md` 是第 006 集的笔记源文件。用编辑器修改并保存为 UTF-8。
- `cpp/class006/Code01_FindNumber.cpp` 是这一集的二分查找源码。其他章节同样按编号分目录，每题的实现单独保存。
- 从仓库根目录运行 `npm install`，再运行 `node tools/sync-notes.js --preview` 可重新生成刚修改的笔记。运行 `python serve.py 8000 127.0.0.1`，访问 `http://localhost:8000` 预览。
- Windows 下双击 `同步到GitHub.bat`。脚本检查远程更新、重新生成改过的笔记，并列出要提交的文件。输入 `y` 后提交并推送当前 `main`，GitHub Pages 随后更新。需使用有仓库写权限的 Git 登录。
- 修改题目的小标题时，同步更新 `jishi/route-guides.json` 里该题对应的标题。生成器会检查标题和跳转，避免链接落到另一道题。

外部工具重新生成 `路线.html`、`notes/` 或 `jishi/` 网页后，从仓库根目录运行 `python tools/update-source-links.py`，再运行 `python tools/update-source-links.py --check`。C++ 网页链接统一打开 UTF-8 预览，读者可以复制或下载 `.cpp`。Markdown 里保留相对的源码文件路径。

左神题单的数据来自 `md/` 和 `cpp/`：`node tools/build-zuo-data.js` 会把人工基线 `jishi/zuo-probs-curated.json` 与「基线没覆盖的集」合并成 `jishi/zuo-data.json`、`jishi/zuo-data2.json`，再跑 `node toolchain/gen-zuo-html4.js` 生成页面；两步合起来是 `npm run build:zuo:html`。新写完一集笔记、加了 `cpp/classNNN/` 源码后再跑一次，题单才会出现这一集。
