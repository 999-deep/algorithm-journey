#!/usr/bin/env python3
"""把左神 212 集课程整理成首页：按阶段/专题折叠，并标注适用范围。"""
import html
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "index.html"
DATA = ROOT / "jishi" / "zuo-data.json"
ROUTE = ROOT / "路线.html"

STAGES = ["算法入门", "数据结构与经典算法", "国赛进阶与压轴训练", "拔高选学"]
STAGE_DESC = {
    "算法入门": "语言、复杂度、链表栈队列、二叉树、排序、位运算。后面所有东西都长在这上面。",
    "数据结构与经典算法": "链表与二叉树高频、递归套路、双指针、前缀和、滑动窗口、并查集、图论基础，以及 DP 主干。",
    "国赛进阶与压轴训练": "面向蓝桥杯 C++ B 组国赛。按专题补前置知识，结合真题练习；复试机试按目标院校真题单独验收。",
    "拔高选学": "根据国赛真题和错题选择补强。复试机试按目标院校真题的考点取舍。",
}
STAGE_NUM = {name: i + 1 for i, name in enumerate(STAGES)}
SCOPE = {
    "province": ("省赛核心", "s-province"),
    "core": ("国赛核心", "s-core"),
    "optional": ("国赛选学", "s-optional"),
    "beyond": ("复试/拔高", "s-beyond"),
}
TOPIC_SCOPE = {
    "DP 优化专题": "optional",
    "高斯消元": "optional",
    "树套树与树链剖分": "optional",
    "可持久化": "optional",
    "分块": "optional",
    "莫队": "optional",
    "网络流": "optional",
    "图论进阶": "optional",
}


def esc(s):
    return html.escape(str(s or ""), quote=True)


def clean(s):
    return re.sub(r"<[^>]+>", "", html.unescape(s)).strip()


def clean_title(s):
    return re.sub(r"^【[^】]+】", "", clean(s)).strip()


def parse_route():
    """返回 lesson -> {stage, topic, title}，覆盖没有题目的 8/29/88 集。"""
    s = ROUTE.read_text(encoding="utf-8")
    stages = list(re.finditer(
        r'<details class="st" id="s(\d)"><summary>.*?<span class="stt">(.*?)</span>', s, re.S))
    result = {}
    for i, m in enumerate(stages):
        stage_name = clean(m.group(2))
        end = stages[i + 1].start() if i + 1 < len(stages) else len(s)
        chunk = s[m.start():end]
        topics = list(re.finditer(
            r'<details class="tp" id="t\d+-\d+"><summary>.*?<span class="tn">(.*?)</span>', chunk, re.S))
        for j, tm in enumerate(topics):
            topic_name = clean(tm.group(1))
            tend = topics[j + 1].start() if j + 1 < len(topics) else len(chunk)
            tchunk = chunk[tm.start():tend]
            for lm in re.finditer(
                    r'<details class="les" id="l(\d{3})"><summary>.*?<span class="lt">(.*?)</span>', tchunk, re.S):
                lesson = int(lm.group(1))
                result[lesson] = {
                    "lesson": lesson,
                    "stage": stage_name,
                    "topic": topic_name,
                    "title": clean_title(lm.group(2)),
                }
    return result


def main():
    payload = json.loads(DATA.read_text(encoding="utf-8"))
    rows = payload["probs"]
    meta = {}
    for r in rows:
        lesson = int(r["lesson"])
        meta.setdefault(lesson, {
            "lesson": lesson,
            "stage": r["stage"],
            "topic": r["topic"],
            "title": clean_title(r.get("lessonName") or ""),
            "tag": r.get("tag") or "",
        })
    route = parse_route()
    for lesson in range(1, 213):
        if lesson in meta:
            if not meta[lesson].get("title"):
                meta[lesson]["title"] = route.get(lesson, {}).get("title", f"第 {lesson:03d} 集")
        elif lesson in route:
            meta[lesson] = dict(route[lesson], tag="挺难" if lesson >= 136 else "必备")

    # 按阶段/专题组织，保持路线页顺序。
    ordered = []
    for stage in STAGES:
        stage_meta = [m for m in meta.values() if m["stage"] == stage]
        topic_names = sorted(
            {m["topic"] for m in stage_meta},
            key=lambda t: min(m["lesson"] for m in stage_meta if m["topic"] == t))
        topics = []
        for topic in topic_names:
            lessons = sorted(
                (m for m in stage_meta if m["topic"] == topic),
                key=lambda x: x["lesson"])
            if lessons:
                topics.append((topic, lessons))
        ordered.append((stage, topics))

    total = sum(len(lessons) for _, topics in ordered for _, lessons in topics)
    topic_count = sum(len(topics) for _, topics in ordered)
    if total != 212:
        raise RuntimeError(f"课程集数不是 212：{total}")

    sections = []
    counts = {k: 0 for k in SCOPE}
    for stage, topics in ordered:
        stage_lessons = sum(len(ls) for _, ls in topics)
        stage_topic_scopes = []
        topic_html = []
        for topic, lessons in topics:
            topic_scopes = []
            lesson_html = []
            for m in lessons:
                scope = TOPIC_SCOPE.get(topic)
                if not scope:
                    scope = ("province" if stage == "算法入门" else
                             "core" if stage in ("数据结构与经典算法", "国赛进阶与压轴训练") else
                             "beyond")
                counts[scope] += 1
                topic_scopes.append(scope)
                note_exists = (ROOT / "notes" / f"class{m['lesson']:03d}.html").exists()
                note = (f'<a class="lnote" href="notes/class{m["lesson"]:03d}.html">笔记 ↗</a>'
                        if note_exists else '<span class="lnote muted">暂无笔记</span>')
                search = f'{m["lesson"]:03d} {m["title"]} {stage} {topic} {m["tag"]}'.lower()
                lesson_html.append(
                    f'<div class="lesson" data-scope="{scope}" data-search="{esc(search)}">'
                    f'<span class="lnum">{m["lesson"]:03d}</span>'
                    f'<div class="lmain"><a class="ltitle" href="路线.html#l{m["lesson"]:03d}">{esc(m["title"])}</a>'
                    f'<div class="lsub">第 {m["lesson"]:03d} 集 · {esc(m["tag"] or "课程")}</div></div>'
                    f'<span class="scope {SCOPE[scope][1]}">{SCOPE[scope][0]}</span>{note}</div>')
            uniq = sorted(set(topic_scopes), key=lambda x: list(SCOPE).index(x))
            topic_scopes = uniq
            stage_topic_scopes.extend(uniq)
            badges = "".join(f'<span class="scope {SCOPE[x][1]}">{SCOPE[x][0]}</span>' for x in uniq)
            topic_html.append(
                f'<details class="topic" data-topic="{esc(topic)}">'
                f'<summary><span class="tname">{esc(topic)}</span>'
                f'<span class="tcount">{len(lessons)} 集</span>{badges}</summary>'
                f'<div class="tlist">{"".join(lesson_html)}</div></details>')
        stage_scopes = sorted(set(stage_topic_scopes), key=lambda x: list(SCOPE).index(x))
        badges = "".join(f'<span class="scope {SCOPE[x][1]}">{SCOPE[x][0]}</span>' for x in stage_scopes)
        sections.append(
            f'<section class="stage" data-stage="{STAGE_NUM[stage]}">'
            f'<details class="stage-box"{" open" if stage == "算法入门" else ""}>'
            f'<summary class="stage-head"><span class="stage-num">0{STAGE_NUM[stage]}</span>'
            f'<span class="stage-name">{esc(stage)}</span><span class="stage-desc">{esc(STAGE_DESC[stage])}</span>'
            f'<span class="stage-count">{stage_lessons} 集 · {len(topics)} 专题</span>'
            f'<span class="stage-badges">{badges}</span></summary>'
            f'<div class="stage-body">{"".join(topic_html)}</div></details></section>')

    # 范围筛选按钮的计数
    filter_counts = {
        "all": total,
        "province": counts["province"],
        "core": counts["core"],
        "optional": counts["optional"],
        "beyond": counts["beyond"],
    }
    filters = [
        ("all", "全部"), ("province", "省赛核心"), ("core", "国赛核心"),
        ("optional", "国赛选学"), ("beyond", "复试/拔高"),
    ]
    filter_html = "".join(
        f'<button class="fbtn{" active" if key == "all" else ""}" data-filter="{key}" '
        f'aria-pressed="{"true" if key == "all" else "false"}">{label}'
        f'<b>{filter_counts[key]}</b></button>' for key, label in filters)

    page = f'''<!doctype html>
<html lang="zh-CN">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>算法通关之路 · 212 集课程目录与国赛范围</title>
  <meta name="description" content="左程云《算法通关》212 集课程目录，按省赛、国赛核心、国赛选学、复试拔高标注适用范围，附蓝桥真题与技能树。">
  <link rel="canonical" href="https://999-deep.github.io/algorithm-journey/">
  <meta property="og:title" content="算法通关之路 · 212 集课程目录">
  <meta property="og:description" content="212 集左神课按阶段和专题整理，标注国赛核心/选学/复试拔高范围。">
  <meta property="og:url" content="https://999-deep.github.io/algorithm-journey/">
  <link rel="stylesheet" href="assets/home.css">
  <script src="site-home.js" defer></script>
</head>
<body>
  <header class="masthead">
    <div class="shell masthead-inner">
      <a class="brand" href="./" data-local-home="index.html"><span class="brand-mark" aria-hidden="true">C++</span>算法通关之路</a>
      <nav class="nav" aria-label="站点导航">
        <a href="路线.html">学习路线</a>
        <a href="技能树.html">技能树</a>
        <a href="考试范围.html">考试范围</a>
        <a href="题库.html">题库</a>
      </nav>
    </div>
  </header>

  <main class="shell">
    <section class="hero" aria-labelledby="home-title">
      <div class="hero-copy">
        <p class="eyebrow">ZUOSHEN × LANQIAO</p>
        <h1 id="home-title">算法通关之路</h1>
        <p class="intro">左神 212 集课程，按阶段和专题重新编排：先看适用范围，再点开专题，最后用技能树和题单验收。</p>
        <div class="hero-actions">
          <a class="primary" href="#catalog">打开完整课程目录 <span aria-hidden="true">→</span></a>
          <a class="secondary" href="技能树.html">进入蓝桥技能树 <span aria-hidden="true">↗</span></a>
        </div>
      </div>
      <div class="hero-stats" aria-label="课程统计">
        <div><b>212</b><span>集课程</span></div>
        <div><b>67</b><span>个专题</span></div>
        <div><b>4</b><span>个阶段</span></div>
        <div><b>3</b><span>套练习题单</span></div>
      </div>
    </section>

    <section class="catalog" id="catalog" aria-labelledby="catalog-title">
      <div class="section-head">
        <div>
          <p class="kicker">COURSE INDEX</p>
          <h2 id="catalog-title">全部 212 集，按范围选</h2>
          <p class="section-sub">“国赛核心”是优先学；“国赛选学”是国赛可能出现的进阶工具；“复试/拔高”不要求国赛掌握，按目标院校和错题取舍。</p>
        </div>
        <div class="catalog-tools">
          <input id="courseSearch" type="search" placeholder="搜集数、标题、专题，如 115、扫描线" autocomplete="off" aria-label="搜索课程">
          <button class="tool-btn" id="expandAll" type="button">全部展开</button>
          <button class="tool-btn" id="collapseAll" type="button">全部收起</button>
        </div>
      </div>

      <div class="filterbar">
        <div class="filters" role="group" aria-label="按适用范围筛选">{filter_html}</div>
        <span class="result" id="resultCount">共 {total} 集</span>
      </div>
      <p class="scope-note">范围是备考建议，不是官方大纲；国赛真题出现过的进阶工具标成“国赛选学”，其余放到“复试/拔高”。</p>

      <div class="stages">{''.join(sections)}</div>
    </section>

    <section class="practice" aria-labelledby="practice-title">
      <div class="section-head compact">
        <div><p class="kicker">PRACTICE</p><h2 id="practice-title">练习题单</h2></div>
      </div>
      <div class="banks">
        <a class="bank" href="jishi/蓝桥题单.html"><div class="bank-title"><h3>蓝桥杯真题</h3><span aria-hidden="true">↗</span></div><p>按年份、组别和难度筛选省赛、国赛真题。</p></a>
        <a class="bank" href="jishi/C9题单.html"><div class="bank-title"><h3>复试上机</h3><span aria-hidden="true">↗</span></div><p>按院校、年份和题型查找机试题。</p></a>
        <a class="bank" href="jishi/左神题单.html"><div class="bank-title"><h3>左神题单</h3><span aria-hidden="true">↗</span></div><p>按算法专题查找课程原题和对应讲解。</p></a>
      </div>
    </section>
  </main>

  <footer class="site-footer"><div class="shell">课程来自左程云《算法通关之路》C++ 版；范围标注和技能树是个人备考整理，不冒充官方大纲。<a href="技能树.html">技能树</a> · <a href="路线.html">学习路线</a></div></footer>

  <script>
  (function() {{
    var lessons = Array.prototype.slice.call(document.querySelectorAll('.lesson'));
    var topics = Array.prototype.slice.call(document.querySelectorAll('.topic'));
    var stages = Array.prototype.slice.call(document.querySelectorAll('.stage'));
    var buttons = Array.prototype.slice.call(document.querySelectorAll('.fbtn'));
    var search = document.getElementById('courseSearch');
    var result = document.getElementById('resultCount');
    var scope = 'all', q = '';
    function apply() {{
      var shown = 0;
      lessons.forEach(function(el) {{
        var okScope = scope === 'all' || el.dataset.scope === scope;
        var okText = !q || (el.dataset.search || '').indexOf(q) !== -1;
        var ok = okScope && okText;
        el.hidden = !ok;
        if (ok) shown++;
      }});
      topics.forEach(function(t) {{
        var n = t.querySelectorAll('.lesson:not([hidden])').length;
        t.hidden = n === 0;
        if ((scope !== 'all' || q) && n > 0) t.open = true;
      }});
      stages.forEach(function(s) {{
        var n = s.querySelectorAll('.topic:not([hidden])').length;
        s.hidden = n === 0;
        if ((scope !== 'all' || q) && n > 0) {{
          var d = s.querySelector('details');
          if (d) d.open = true;
        }}
      }});
      result.textContent = '共 ' + shown + ' 集';
    }}
    buttons.forEach(function(b) {{
      b.addEventListener('click', function() {{
        scope = b.dataset.filter;
        buttons.forEach(function(x) {{
          var on = x === b;
          x.classList.toggle('active', on);
          x.setAttribute('aria-pressed', on ? 'true' : 'false');
        }});
        apply();
      }});
    }});
    search.addEventListener('input', function() {{
      q = search.value.trim().toLowerCase();
      apply();
    }});
    var requested = new URLSearchParams(location.search).get('scope');
    if (requested) {{
      buttons.forEach(function(b) {{ if (b.dataset.filter === requested) b.click(); }});
    }}
    document.getElementById('expandAll').addEventListener('click', function() {{
      document.querySelectorAll('details').forEach(function(d) {{ d.open = true; }});
    }});
    document.getElementById('collapseAll').addEventListener('click', function() {{
      document.querySelectorAll('details').forEach(function(d) {{ d.open = false; }});
      var first = document.querySelector('.stage details');
      if (first) first.open = true;
    }});
    apply();
  }})();
  </script>
</body>
</html>'''
    OUT.write_text(page, encoding="utf-8")
    print(f"wrote {OUT} ({OUT.stat().st_size} bytes), lessons {total}, topics {topic_count}, scopes {counts}")


if __name__ == "__main__":
    main()