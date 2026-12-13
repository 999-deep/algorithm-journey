# 生成网页

重新生成 `路线.html`、`notes/` 或 `jishi/` 的网页后，在发布前从仓库根目录运行 `python tools/update-source-links.py`。网页里的 C++ 入口应打开 `source.html?file=cpp/...`，这样中文注释能按 UTF-8 显示，读者可以复制或下载源码。Markdown 的本地源码链接继续保留。
