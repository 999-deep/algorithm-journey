"""讲义数据的公共小工具与 HTML 渲染。"""
import html


def S(h, p=None, ul=None, ol=None, code=None, code_title=None, note=None, warn=None, table=None):
    return {"h": h, "p": p, "ul": ul, "ol": ol, "code": code,
            "code_title": code_title, "note": note, "warn": warn, "table": table}


def _paras(p):
    if not p:
        return ""
    if isinstance(p, str):
        p = [p]
    return "".join("<p>" + html.escape(x) + "</p>" for x in p)


def _list(tag, items):
    if not items:
        return ""
    return "<" + tag + ">" + "".join("<li>" + html.escape(x) + "</li>" for x in items) + "</" + tag + ">"


def _table(tb):
    if not tb:
        return ""
    head = "".join("<th>" + html.escape(x) + "</th>" for x in tb["head"])
    rows = "".join("<tr>" + "".join("<td>" + html.escape(c) + "</td>" for c in r) + "</tr>" for r in tb["rows"])
    return '<div class="tbl"><table><thead><tr>' + head + "</tr></thead><tbody>" + rows + "</tbody></table></div>"


def render_section(sec):
    out = ["<h2>" + html.escape(sec["h"]) + "</h2>"]
    out.append(_paras(sec.get("p")))
    out.append(_list("ul", sec.get("ul")))
    out.append(_list("ol", sec.get("ol")))
    out.append(_table(sec.get("table")))
    if sec.get("code"):
        if sec.get("code_title"):
            out.append("<h3>" + html.escape(sec["code_title"]) + "</h3>")
        out.append("<pre><code>" + html.escape(sec["code"]) + "</code></pre>")
    if sec.get("note"):
        out.append('<div class="note">' + html.escape(sec["note"]) + "</div>")
    if sec.get("warn"):
        out.append('<div class="note warn">' + html.escape(sec["warn"]) + "</div>")
    return "\n".join(x for x in out if x)


NAV = ('<nav class="nav"><a href="../../技能树.html">技能树</a>'
       '<a href="../../考试范围.html">考试范围</a><a href="../../路线.html">学习路线</a>'
       '<a href="../../题库.html">题库</a></nav>')


def render_page(topic):
    eyebrow = topic.get("eyebrow", "无对应课程 · 自学补课")
    title = topic["title"]
    parts = [
        '<!doctype html>\n<html lang="zh-CN"><head><meta charset="utf-8">',
        '<meta name="viewport" content="width=device-width,initial-scale=1">',
        "<title>" + html.escape(title) + " · 蓝桥技能树补充讲义</title>",
        '<link rel="stylesheet" href="../../assets/topic.css">',
        '</head><body><div class="w">',
        '<header class="masthead"><div class="masthead-inner">',
        '<a class="brand" href="../../技能树.html"><span class="brand-mark">C++</span>算法通关之路</a>',
        NAV, "</div></header>",
        '<section class="hero"><p class="eyebrow">' + html.escape(eyebrow) + "</p>",
        "<h1>" + html.escape(title) + "</h1><p>" + html.escape(topic["essence"]) + "</p></section>",
        "<article>",
    ]
    if topic.get("toc"):
        parts.append('<nav class="toc"><b>本篇目录</b><ol>' + "".join(
            '<li><a href="#s%d">%s</a></li>' % (i + 1, html.escape(s["h"])) for i, s in enumerate(topic["sections"])
        ) + "</ol></nav>")
    for i, sec in enumerate(topic["sections"]):
        parts.append('<section id="s%d">' % (i + 1) + render_section(sec) + "</section>")
    if topic.get("problems"):
        parts.append('<h2 class="big">典型题拆解</h2><div class="problems">')
        for idx, pr in enumerate(topic["problems"], 1):
            title_, url_, body_ = pr[0], pr[1], pr[2]
            link = ' <a class="src" href="%s" target="_blank" rel="noopener">题目链接</a>' % html.escape(url_) if url_ else ""
            parts.append('<div class="prob"><h3>例 %d：%s%s</h3>' % (idx, html.escape(title_), link))
            for p in (body_ if isinstance(body_, list) else [body_]):
                parts.append("<p>" + html.escape(p) + "</p>")
            parts.append("</div>")
        parts.append("</div>")
    if topic.get("pitfalls"):
        parts.append("<h2>易错点清单（症状 → 原因 → 检查）</h2><ul class=\"pitfalls\">" +
                     "".join("<li>" + html.escape(x) + "</li>" for x in topic["pitfalls"]) + "</ul>")
    if topic.get("selfcheck"):
        parts.append("<h2>自测题：先自己答，再展开答案</h2><div class=\"qa\">")
        for i, (q, a) in enumerate(topic["selfcheck"], 1):
            parts.append("<details><summary>%d. %s</summary><p>%s</p></details>" %
                         (i, html.escape(q), html.escape(a)))
        parts.append("</div>")
    links = "".join('<a href="%s" target="_blank" rel="noopener">%s</a>' %
                    (html.escape(u), html.escape(t)) for t, u in topic.get("links", []))
    parts.append('<div class="links"><a href="../../技能树.html">← 回技能树</a>'
                 '<a href="../../考试范围.html">看省赛/国赛/复试范围</a>' + links + "</div>")
    parts.append("</article><footer>" + html.escape(topic.get(
        "footer", "这是技能树补课讲义，不冒充左神原课；先读透推导与模板，再用节点里的题单验收。")) + "</footer>")
    parts.append("</div></body></html>")
    return "\n".join(parts)


def validate(topic):
    for key in ("id", "title", "essence", "sections", "pitfalls"):
        if not topic.get(key):
            raise ValueError("topic %r missing %s" % (topic.get("id"), key))