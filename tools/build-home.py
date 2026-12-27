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
STAGE_TITLE = {
    "算法入门": "语言与基础算法",
    "数据结构与经典算法": "数据结构与算法主干",
    "国赛进阶与压轴训练": "算法专题进阶",
    "拔高选学": "高阶专题与拓展",
}
STAGE_DESC = {
    "算法入门": "001–033：语言、复杂度、链表/栈/队列、二叉树、排序、位运算、STL；后面所有专题的地基。",
    "数据结构与经典算法": "034–088：链表/二叉树高频、递归回溯、前缀和/差分、双指针、二分答案、并查集、图论基础，以及 DP 主干。",
    "国赛进阶与压轴训练": "089–135：贪心、博弈、数论/组合、字符串、树状数组、线段树、树上问题、DP 优化、高斯消元；按左神原课顺序排，考试范围看每集徽章。",
    "拔高选学": "136–212：线性基、分数规划、组合计数、有序表/左偏树、图论进阶、树套树等；以竞赛拔高为主，也穿插少量国赛核心/选学，按徽章取舍。",
}
STAGE_NUM = {name: i + 1 for i, name in enumerate(STAGES)}
SCOPE = {
    "province": ("省赛核心", "s-province"),
    "core": ("国赛核心", "s-core"),
    "optional": ("国赛选学", "s-optional"),
    "reexam": ("复试", "s-reexam"),
    "beyond": ("竞赛拔高", "s-beyond"),
}
# 分类依据：第十五届蓝桥杯软件赛知识点大纲（B 组 = C 组初级 + B 组中级）
# + 2020–2026 省赛 B 组 / 2022–2025 国赛 B 组真题。
# 官方大纲本身不区分省赛/国赛；这里按“哪一阶段先用到 + 真题频次/难度”归类。
TOPIC_SCOPE = {
    # 入门
    "语言与准备": "province", "二进制与位运算": "province", "二分搜索": "province",
    "复杂度与基础": "province", "链表": "province", "栈与队列": "province",
    "二叉树遍历": "province", "机试输入输出": "province", "递归与复杂度": "province",
    "排序、分治与选择": "province", "堆、哈希与有序表": "province",
    # 数据结构与经典算法
    "链表高频": "province", "数据结构设计": "reexam", "二叉树高频": "province",
    "递归与回溯": "province", "数学基础": "province", "打表与复杂度选型": "province",
    "前缀树 Trie": "core", "前缀和与差分": "province", "滑动窗口与双指针": "province",
    "二分答案": "province", "单调栈与单调队列": "province", "并查集": "province",
    "图搜索与图论": "province", "DP 入门": "province", "子数组与递增子序列": "province",
    "背包 DP": "province", "区间 DP": "province", "树形 DP": "core",
    "状压 DP": "province", "DP 优化与观察": "province", "数位 DP": "core",
    "DP 专项与总结": "core",
    # 国赛进阶与压轴训练
    "贪心": "province", "博弈": "optional", "数论与组合": "optional",
    "字符串算法": "optional", "哈希与面试算法": "reexam", "树状数组": "core",
    "线段树": "core", "多数投票与水王问题": "optional", "倍增与 ST 表": "province",
    "树上问题": "core", "Morris 与特殊 DP": "optional", "DP 优化专题": "optional",
    "高斯消元": "optional",
    # 拔高选学
    "线性基": "beyond", "分数规划与数论进阶": "beyond", "组合数学": "optional",
    "有序表": "beyond", "左偏树与可持久化": "beyond", "树套树与树链剖分": "beyond",
    "树上启发式合并": "beyond", "重构树与线段树分治": "beyond", "整体二分与 CDQ": "beyond",
    "分块": "beyond", "莫队": "beyond", "虚树": "beyond", "线段树合并与分裂": "beyond",
    "点分治与点分树": "beyond", "欧拉序与边分治": "beyond", "图论进阶": "optional",
    "圆方树与 2-SAT": "beyond", "动态树 LCT": "beyond", "K-D 树": "beyond",
    "全源最短路": "beyond", "网络流": "beyond",
}

# 同一专题里难度/用途差异较大的集数，单独覆盖。
LESSON_SCOPE = {
    24: "optional",   # 随机选择算法（非蓝桥主力）
    32: "optional",   # 位图
    33: "optional",   # 位运算实现加减乘除（前 133 集属于国赛范围，归国赛选学）
    63: "optional",   # 双向广搜
    69: "optional",   # 三维 DP
    86: "core", 87: "province", 88: "core",
    97: "province", 98: "optional", 99: "core",   # 质数筛高频；快速幂/矩阵选学；逆元与容斥国赛核心
    100: "core", 101: "core", 102: "optional", 103: "optional", 104: "optional", 105: "core",   # 前 133 集内不标竞赛拔高
    114: "optional", 115: "optional",   # 动态开点线段树 / 线段树+扫描线，属国赛选学
    118: "province", 119: "province", 122: "province",   # LCA/树上差分在 2023 省 B 压轴考过
    120: "optional", 121: "core", 123: "core",
    124: "optional", 125: "optional", 126: "optional",   # 前 133 集内不标竞赛拔高
    142: "optional",   # 差分约束属 B 组单源最短路大纲
    144: "core", 145: "beyond", 146: "optional", 147: "optional",
    156: "province",   # 带权并查集（省赛/国赛并查集）
    186: "optional",   # dfn/欧拉序求 LCA
}

# 复试是独立考试线：按 C9 复试真题范围（模拟/数学/DP/基础算法/数据结构/图论为主）
# 标出建议复用的课程；它会与省赛核心/国赛核心重叠，所以不是互斥的第五个桶。
# 仅 035、106、107 三集的主范围就是复试/面试；其余重叠项保留原主范围，同时挂“复试”。
REEXAM_LESSONS = (
    set(range(1, 34)) - {24, 32, 33}
    | set(range(34, 63))
    | {64, 65}
    | set(range(66, 69))
    | set(range(70, 78))
    | set(range(89, 95))
    | {97, 99, 100, 101, 105, 106, 107}
    | set(range(108, 114))
)
assert 35 in REEXAM_LESSONS and 106 in REEXAM_LESSONS and 107 in REEXAM_LESSONS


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
                scope = LESSON_SCOPE.get(m["lesson"]) or TOPIC_SCOPE.get(topic)
                if not scope:
                    raise RuntimeError(f"缺少范围分类：第 {m['lesson']} 集 / {topic}")
                counts[scope] += 1
                is_reexam = m["lesson"] in REEXAM_LESSONS
                lesson_scopes = [scope] + (["reexam"] if is_reexam and scope != "reexam" else [])
                topic_scopes.extend(lesson_scopes)
                note_exists = (ROOT / "notes" / f"class{m['lesson']:03d}.html").exists()
                note = (f'<a class="lnote" href="notes/class{m["lesson"]:03d}.html">笔记 ↗</a>'
                        if note_exists else '<span class="lnote muted">暂无笔记</span>')
                search = f'{m["lesson"]:03d} {m["title"]} {stage} {topic} {m["tag"]}'.lower()
                l_badges = "".join(f'<span class="scope {SCOPE[x][1]}">{SCOPE[x][0]}</span>' for x in lesson_scopes)
                lesson_html.append(
                    f'<div class="lesson" data-scope="{scope}" data-reexam="{"1" if is_reexam else "0"}" data-search="{esc(search)}">'
                    f'<span class="lnum">{m["lesson"]:03d}</span>'
                    f'<div class="lmain"><a class="ltitle" href="路线.html#l{m["lesson"]:03d}">{esc(m["title"])}</a>'
                    f'<div class="lsub">第 {m["lesson"]:03d} 集 · {esc(m["tag"] or "课程")}</div></div>'
                    f'<span class="lscopes">{l_badges}</span>{note}</div>')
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
            f'<details class="stage-box">'
            f'<summary class="stage-head"><span class="stage-num">0{STAGE_NUM[stage]}</span>'
            f'<span class="stage-name">{esc(STAGE_TITLE[stage])}</span><span class="stage-desc">{esc(STAGE_DESC[stage])}</span>'
            f'<span class="stage-count">{stage_lessons} 集 · {len(topics)} 专题</span>'
            f'<span class="stage-badges">{badges}</span></summary>'
            f'<div class="stage-body">{"".join(topic_html)}</div></details></section>')

    # 范围筛选按钮的计数
    filter_counts = {
        "all": total,
        "province": counts["province"],
        "core": counts["core"],
        "optional": counts["optional"],
        "reexam": len(REEXAM_LESSONS),
        "beyond": counts["beyond"],
    }
    filters = [
        ("all", "全部", ""), ("province", "省赛核心", ""), ("core", "国赛核心", ""),
        ("optional", "国赛选学", ""),
        ("reexam", "复试", "按 C9 复试真题范围筛选；与省赛/国赛基础重叠，不是竞赛拔高"),
        ("beyond", "竞赛拔高", "A 组/研究生大纲或竞赛提高，不等于复试"),
    ]
    filter_html = "".join(
        f'<button class="fbtn{" active" if key == "all" else ""}" data-filter="{key}" '
        f'aria-pressed="{"true" if key == "all" else "false"}"'
        + (f' title="{esc(title)}"' if title else "")
        + f'>{label}<b>{filter_counts[key]}</b></button>' for key, label, title in filters)

    page = f'''<!doctype html>
<html lang="zh-CN">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>算法通关之路 · 212 集课程目录与国赛范围</title>
  <meta name="description" content="左程云《算法通关》212 集课程目录，按省赛核心、国赛核心、国赛选学、复试、竞赛拔高标注适用范围，附蓝桥真题与技能树。">
  <link rel="canonical" href="https://999-deep.github.io/algorithm-journey/">
  <meta property="og:title" content="算法通关之路 · 212 集课程目录">
  <meta property="og:description" content="212 集左神课按阶段和专题整理，省赛/国赛/复试/竞赛拔高分开标范围。">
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

    <section class="basics-strip" aria-labelledby="basics-title">
      <div class="section-head compact">
        <div><p class="kicker">BASICS</p><h2 id="basics-title">基础入门与速查</h2></div>
      </div>
      <div class="banks">
        <a class="bank" href="notes/topics/foundation-zs-cpp-intro.html"><div class="bank-title"><h3>C++ 入门</h3><span aria-hidden="true">↗</span></div><p>从第一行代码讲起：类型、循环、数组、函数、结构体、指针、vector、string、sort、map/set、栈队列堆、链表、二叉树、类，含机试输入格式与 408 类 C 写法对照。</p></a>
        <a class="bank" href="notes/topics/foundation-zs-cpp-cheatsheet.html"><div class="bank-title"><h3>C++ 常用写法速查</h3><span aria-hidden="true">↗</span></div><p>输入输出、数值处理、枚举、统计、数组、模拟、字符串与防坑清单。</p></a>
        <a class="bank" href="notes/topics/foundation-zs-debug-cheatsheet.html"><div class="bank-title"><h3>对拍与调试速查</h3><span aria-hidden="true">↗</span></div><p>WA/RE/TLE 排查、cerr 打印、随机对拍与边界测试清单。</p></a>
        <a class="bank" href="notes/topics/foundation-zs-math-cheatsheet.html"><div class="bank-title"><h3>数学公式与取模速查</h3><span aria-hidden="true">↗</span></div><p>gcd/lcm、质数筛、快速幂、组合数、负数取模与防溢出。</p></a>
      </div>
    </section>

    <section class="catalog" id="catalog" aria-labelledby="catalog-title">
      <div class="section-head">
        <div>
          <p class="kicker">COURSE INDEX</p>
          <h2 id="catalog-title">全部 212 集，按范围选</h2>
          <p class="section-sub">按第十五届 B 组大纲和 2020–2026 省赛 / 2022–2025 国赛 B 组真题重分：省赛核心是省一必须（含省赛压轴出现过的 LCA、树上差分、组合计数、期望）；国赛核心是国赛高频进阶；国赛选学是 B 组大纲内低频压轴；复试是另一条考试线，按 C9 复试真题范围单独筛选（与省赛/国赛基础重叠）；竞赛拔高是 A 组/研究生大纲或竞赛提高，不等于复试。</p>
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
      <p class="scope-note">分类口径：前 133 集都属于国赛范围，只在省赛核心/国赛核心/国赛选学/复试里分，不标竞赛拔高；竞赛拔高只从 136 集以后选。官方 B 组大纲不按省赛/国赛拆范围，这里按“先在哪一阶段用到 + 历年真题频次/难度”归类。复试是独立考试线，按 C9 复试真题范围标出建议复用集数（以模拟、数学、DP、基础算法/数据结构/图论为主），所以“复试”筛选会与省赛/国赛基础重叠，各范围计数也会有交叉；竞赛拔高只收 A 组/研究生大纲或竞赛提高，不混入复试。</p>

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
        var okScope = scope === 'all' || (scope === 'reexam' ? el.dataset.reexam === '1' : el.dataset.scope === scope);
        var okText = !q || (el.dataset.search || '').indexOf(q) !== -1;
        var ok = okScope && okText;
        el.hidden = !ok;
        if (ok) shown++;
      }});
      topics.forEach(function(t) {{
        var n = t.querySelectorAll('.lesson:not([hidden])').length;
        t.hidden = n === 0;
      }});
      stages.forEach(function(s) {{
        var n = s.querySelectorAll('.topic:not([hidden])').length;
        s.hidden = n === 0;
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