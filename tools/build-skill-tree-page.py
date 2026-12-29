#!/usr/bin/env python3
"""把合并后的 74 节点技能树渲染成一张带连线的静态图。"""
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DATA = ROOT / "assets" / "lanqiao-skill-tree-merged.json"
OUT = ROOT / "技能树.html"

payload = json.loads(DATA.read_text(encoding="utf-8"))
domains = sorted(payload["domains"], key=lambda d: d.get("order", 0))
domain_order = {d["id"]: i for i, d in enumerate(domains)}
domain_name = {d["id"]: (d["name"] if isinstance(d["name"], str) else d["name"]["zh"]) for d in domains}
nodes = sorted(payload["nodes"], key=lambda n: (domain_order[n["domain"]], n.get("order", 0)))

COLORS = {
    "intro": "#2f5bea",
    "basics": "#3f78e0",
    "linear": "#4f86d9",
    "trees": "#2f6f8f",
    "dp": "#a15c00",
    "graph": "#6d5a9a",
    "strings": "#a34d6b",
    "math": "#b7791f",
    "ds-adv": "#5b6fd6",
    "geo": "#7d8d84",
}
LEVEL_LABEL = {"province": "省赛核心", "national": "国赛核心", "course": "国赛选学", "extra": "竞赛拔高"}

NODE_W, NODE_H = 188, 62
X0, Y0, XGAP, YGAP = 44, 78, 252, 84

positions = {}
domain_rows = {}
for d in domains:
    xs = X0 + domain_order[d["id"]] * XGAP
    group = [n for n in nodes if n["domain"] == d["id"]]
    domain_rows[d["id"]] = (xs, group)
    for i, n in enumerate(group):
        positions[n["id"]] = (xs, Y0 + i * YGAP)

max_bottom = max(y + NODE_H for _, y in positions.values())
canvas_w = X0 + len(domains) * XGAP + 4
canvas_h = max_bottom + 46


def esc(s):
    return (str(s or "").replace("&", "&amp;").replace("<", "&lt;")
            .replace(">", "&gt;").replace('"', "&quot;").replace("'", "&#39;"))


def ep_label(eps):
    if not eps:
        return ""
    if len(eps) == 1:
        return f"第 {eps[0]} 集"
    if eps == list(range(eps[0], eps[-1] + 1)):
        return f"第 {eps[0]}–{eps[-1]} 集"
    return f"第 {'/'.join(str(e) for e in eps)} 集"


def node_html(n):
    x, y = positions[n["id"]]
    color = COLORS.get(n["domain"], "#2f5bea")
    level = LEVEL_LABEL.get(n["level"], "")
    eps = n.get("episodes") or []
    ep = ep_label(eps) if eps else ("专题讲义" if n["level"] == "extra" else "知识铺垫")
    req = [p for p in n.get("problems", []) if p.get("required")]
    primer = n.get("primer") or {}
    search = " ".join([n["name"], " ".join(n.get("tags", [])), n.get("key", ""),
                       primer.get("why", ""), " ".join(primer.get("how", [])), primer.get("pitfall", ""),
                       " ".join(p.get("title", "") for p in n.get("problems", []))]).lower()
    return (
        f'<button class="node lv-{n["level"]}" data-id="{esc(n["id"])}" '
        f'data-domain="{esc(n["domain"])}" data-order="{n.get("order", 0)}" '
        f'data-search="{esc(search)}" style="left:{x}px;top:{y}px;--nc:{color}">'
        f'<span class="nk">{level}</span><span class="nt">{esc(n["name"])}</span>'
        f'<span class="nm"><b class="nprog">0/{len(req)}</b> · {esc(ep)}</span>'
        f'<span class="nbar"><i></i></span></button>'
    )


def edge_html(n):
    x1, y1 = positions[n["id"]]
    paths = []
    for pid in n.get("prereqs", []):
        if pid not in positions:
            continue
        x2, y2 = positions[pid]
        sy = y2 + NODE_H // 2
        ty = y1 + NODE_H // 2
        if x1 > x2:
            sx = x2 + NODE_W
            tx = x1
            c1, c2 = sx + 48, tx - 48
        elif x1 < x2:
            sx = x2
            tx = x1 + NODE_W
            c1, c2 = sx - 48, tx + 48
        else:
            sx = x2 + NODE_W
            tx = x1 + NODE_W
            c1, c2 = sx + 44, tx + 44
        color = COLORS.get(next(m["domain"] for m in nodes if m["id"] == pid), "#94a3b8")
        paths.append(
            f'<path class="edge" data-from="{esc(pid)}" data-to="{esc(n["id"])}" '
            f'stroke="{color}" d="M {sx} {sy} C {c1} {sy}, {c2} {ty}, {tx} {ty}"/>'
        )
    return "".join(paths)


col_html = []
for d in domains:
    x, group = domain_rows[d["id"]]
    col_html.append(
        f'<div class="colhead" data-col="{esc(d["id"])}" role="button" tabindex="0" title="点击折叠 / 展开这一列" style="left:{x}px"><span class="cnum">{domain_order[d["id"]] + 1:02d}</span>'
        f'<span class="cname">{esc(d["name"] if isinstance(d["name"], str) else d["name"]["zh"])}</span><span class="cprog" data-colprog="{d["id"]}">0/0</span><span class="cfold" aria-hidden="true">−</span></div>'
    )

nodes_html = "".join(node_html(n) for n in nodes)
edges_html = "".join(edge_html(n) for n in nodes)
data_json = json.dumps(payload, ensure_ascii=False, separators=(",", ":")).replace("</", "<\\/")
primer_count = sum(1 for n in nodes if n.get("primer"))

HTML = r'''<!DOCTYPE html>
<html lang="zh-CN"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>蓝桥技能树 · 省赛到国赛</title>
<style>
:root{--bg:#f6f7f9;--card:#fff;--line:#e4e7ec;--fg:#1f2329;--mut:#8a939f;--acc:#2f5bea;--soft:#eef2ff;--ok:#0f7b3f}
*{box-sizing:border-box}
[hidden]{display:none!important}
body{margin:0;background:var(--bg);color:var(--fg);font:15px/1.7 -apple-system,"Segoe UI","PingFang SC","Microsoft YaHei",sans-serif}
.w{max-width:1220px;margin:0 auto;padding:24px 20px 44px}
.topnav{display:flex;gap:6px;flex-wrap:wrap;margin-bottom:20px;font-size:13.5px}
.topnav a{padding:6px 12px;border-radius:8px;color:#444;text-decoration:none}
.topnav a:hover{background:var(--soft);color:var(--acc)}
.topnav a.cur{background:var(--acc);color:#fff}
.hero{display:flex;align-items:flex-end;justify-content:space-between;gap:24px;margin-bottom:16px}
.eyebrow{font-size:11px;letter-spacing:1.8px;color:var(--acc);font-weight:700;margin:0 0 4px}
h1{font-size:30px;line-height:1.25;margin:0 0 6px;letter-spacing:-.4px}
.sub{color:var(--mut);font-size:13.5px;margin:0;max-width:850px}
.hero-stat{flex:none;text-align:right}
.hero-stat b{display:block;font-size:35px;line-height:1.1;color:var(--acc);font-variant-numeric:tabular-nums}
.hero-stat span{font-size:12px;color:var(--mut)}
.toolbar{display:grid;grid-template-columns:minmax(0,1fr) auto;gap:12px;align-items:center;background:var(--card);border:1px solid var(--line);border-radius:14px;padding:10px 12px;margin-bottom:10px;min-width:0}
.progress{display:flex;align-items:center;gap:10px;min-width:0;overflow:hidden}
.track{flex:1 1 90px;height:7px;background:#edf0f5;border-radius:99px;overflow:hidden;min-width:90px}
.fill{height:100%;background:var(--acc);width:0}
.ptext{flex:none;font-size:12.5px;color:var(--mut);white-space:nowrap;font-variant-numeric:tabular-nums}
.tools{display:flex;gap:7px;align-items:center;min-width:0}
#q{width:224px;max-width:30vw;min-width:0;padding:8px 10px;border:1px solid var(--line);border-radius:9px;font:inherit;font-size:13px;background:#fff;color:var(--fg);outline:none}
#q:focus{border-color:#9fb4f7;box-shadow:0 0 0 3px #eef2ff}
.tbtn{border:1px solid var(--line);background:#fff;color:#5b6470;padding:8px 10px;border-radius:9px;font:inherit;font-size:12.5px;cursor:pointer;white-space:nowrap}
.tbtn:hover{border-color:#b9c8f5;color:var(--acc)}
.tbtn.danger:hover{border-color:#e0b4b4;color:#a33}
.legend{display:flex;gap:14px;flex-wrap:wrap;align-items:center;font-size:11.5px;color:var(--mut);margin:0 2px 9px}
.lg{display:inline-flex;align-items:center;gap:5px}
.dot{width:8px;height:8px;border-radius:99px;background:#0f7b3f}
.dot.n{background:#a15c00}.dot.e{background:#7c3aed}
.legend .hint{margin-left:auto;color:#a0a8b4}
.graph{position:relative;overflow:auto;border:1px solid var(--line);border-radius:16px;background:#fbfcfe;min-height:540px;max-height:calc(100vh - 292px);cursor:grab;touch-action:none;overscroll-behavior:contain}
.graph.dragging{cursor:grabbing;user-select:none}
.canvas{position:relative;background-image:radial-gradient(#e7ebf3 1px,transparent 1px);background-size:18px 18px}
.canvas.zooming{will-change:transform}
.edges{position:absolute;inset:0;width:100%;height:100%;pointer-events:none}
.edge{fill:none;stroke-width:1.35;opacity:.2}
.edge.hot{opacity:.9;stroke-width:2.1}
.edge.fade{opacity:.05}
.edge.focus-edge{opacity:.95;stroke-width:2.2}
.edge.next-edge{opacity:.55;stroke-width:1.7;stroke-dasharray:5 4}
.edge.focus-dim{opacity:.035}
.colhead{position:absolute;top:18px;display:flex;align-items:center;gap:6px;font-size:12px;color:#5b6470;white-space:nowrap;transform:translateX(-1px);cursor:pointer;border:0;background:transparent;padding:2px 4px;border-radius:6px;z-index:3}
.colhead:hover{background:#eef2ff;color:var(--acc)}
.colhead:focus-visible{outline:2px solid #9fb4f7;outline-offset:2px}
.colhead.folded{width:56px;align-items:flex-start;flex-direction:column;gap:5px;background:#f3f6ff;border:1px solid #dce4ff;padding:6px 5px}
.colhead.folded .cname{writing-mode:vertical-rl;text-orientation:upright;letter-spacing:2px;line-height:1.2;white-space:nowrap;font-size:12px}
.colhead.folded .cprog{display:none}
.cfold{display:inline-grid;place-items:center;width:15px;height:15px;border-radius:4px;background:#eef2ff;color:#6d83d9;font:700 12px/1 ui-monospace,Consolas,monospace;flex:none}
.colhead.folded .cfold{background:#dfe7ff;color:#3859c9}
.cnum{font:10px/1.6 ui-monospace,Consolas,monospace;color:var(--acc);background:var(--soft);padding:1px 5px;border-radius:5px}
.cname{font-weight:600;font-size:12.5px}
.cprog{font-size:10.5px;color:var(--mut);font-variant-numeric:tabular-nums}
.node{position:absolute;width:188px;height:62px;text-align:left;padding:6px 8px 7px;border:1px solid #e0e4ec;border-left:3px solid var(--nc);border-radius:9px;background:#fff;cursor:pointer;font:inherit;overflow:hidden;z-index:2}
.node:hover{border-color:#b9c8f5;box-shadow:0 3px 10px rgba(28,45,80,.09)}
.node.active{box-shadow:0 0 0 3px #dfe7ff;border-color:#8aa6fc}
.node.focus{box-shadow:0 0 0 3px #dce7ff,0 7px 18px rgba(47,91,234,.16);border-color:#6f8df0;z-index:5}
.node.current{background:#122921;border-color:#122921;box-shadow:0 0 0 4px #bdecc9,0 10px 24px rgba(18,41,33,.24);z-index:6}
.node.current .nt{color:#f6fcf7}
.node.current .nk{color:#bdecc9}
.node.current .nm,.node.current .nm b{color:#b9cabe}
.node.current .nbar{background:#28453a}
.node.next{border-style:dashed;border-color:#9ab8a5;background:#f7fbf8;opacity:.82;z-index:4}
.node.next .nk{opacity:.75}
.node.focus-dim{opacity:.12}
.node.dim{opacity:.25}
.node.hit{box-shadow:0 0 0 2px #ffd58a}
.node.done{background:#fbfefc}
.nk{display:block;font-size:9px;line-height:1.4;color:#0f7b3f;letter-spacing:.2px}
.lv-national .nk{color:#a15c00}.lv-extra .nk{color:#7c3aed}
.nt{display:-webkit-box;-webkit-line-clamp:2;-webkit-box-orient:vertical;overflow:hidden;font-size:12.5px;font-weight:600;line-height:1.32;padding-right:30px;max-height:34px}
.nm{position:absolute;right:7px;bottom:6px;font-size:9.5px;color:var(--mut);white-space:nowrap}
.nm b{font-weight:500;color:#5b6470}
.nbar{position:absolute;left:0;right:0;bottom:0;height:3px;background:#f1f3f7}
.nbar i{display:block;height:100%;background:#c8d5fb;width:0}
.node.done .nbar i{background:#7bc096}
.focusbar{display:flex;align-items:center;justify-content:space-between;gap:12px;margin:0 0 10px;padding:8px 12px;border:1px solid #cfe0d4;border-radius:10px;background:#f1f8f2;color:#2f493b;font-size:12px;line-height:1.6}
.focusbar b{color:#1e5a42}
.focusbar button{border:1px solid #cfe0d4;background:#fff;color:#1e5a42;border-radius:7px;padding:4px 9px;font:inherit;font-size:11.5px;cursor:pointer;white-space:nowrap}
.focusbar button:hover{background:#e3f1e7}
.workbench{display:grid;grid-template-columns:minmax(0,1fr);gap:12px;align-items:start}
.workbench.has-panel{grid-template-columns:minmax(0,1fr) 390px}
.graph-wrap{position:relative;min-width:0}
.zoombox{display:inline-flex;align-items:center;gap:2px;padding:2px;border:1px solid #d8e1da;border-radius:9px;background:#fff}
.zoombox button{border:0;background:transparent;color:#355445;min-width:27px;height:27px;border-radius:6px;font:600 14px/1 -apple-system,"Segoe UI","Microsoft YaHei",sans-serif;cursor:pointer;padding:0}
.zoombox button:hover{background:#e8f1ea;color:#1e5a42}
.zoombox #zoomPct{min-width:46px;font-size:11.5px}
.zoombox #zoomFit{width:auto;padding:0 8px;font-size:11.5px}
.zoomstage{position:relative;transform-origin:0 0}
.panel{position:sticky;top:84px;width:auto;height:auto;max-height:calc(100vh - 100px);overflow:auto;background:#fff;border:1px solid var(--line);border-radius:16px;box-shadow:0 10px 30px rgba(18,41,33,.08);z-index:2;padding:0}
.panel[hidden]{display:none}
.panel-top{display:flex;align-items:flex-start;justify-content:space-between;gap:12px;position:sticky;top:0;z-index:3;padding:14px 16px 10px;border-bottom:1px solid var(--line);background:#fffdf8}
.pk{font-size:11px;color:var(--mut);margin:0 0 3px}
.close{border:0;background:#f2f4f8;color:#5b6470;width:30px;height:30px;border-radius:50%;font-size:20px;line-height:1;cursor:pointer;flex:none}
.close:hover{background:#e7ebf3;color:#111}
.panel h2{font-size:21px;line-height:1.35;margin:2px 0 8px}
.p-summary{font-size:13px;color:#5b6470;margin:0 0 11px;line-height:1.7}
.p-key{border:1px solid #f0dfb8;background:#fffaf0;border-radius:10px;padding:9px 11px;margin:0 0 12px;font-size:12.5px;line-height:1.7;color:#6f5316}
.p-key b{display:block;font-size:11px;color:#a15c00;margin-bottom:2px;letter-spacing:.3px}
.p-meta{display:grid;gap:6px;font-size:12.5px;color:#5b6470;margin-bottom:10px}
.p-meta .lbl{color:var(--mut);margin-right:6px}
.chip{display:inline-flex;border:0;background:var(--soft);color:var(--acc);padding:2px 7px;border-radius:6px;font:inherit;font-size:11.5px;cursor:pointer;margin:2px 4px 2px 0}
.chip:hover{background:#dfe8ff}
.p-meta a{color:var(--acc);text-decoration:none;border-bottom:1px dashed #b9c8f5}
.p-prog{font-size:12px;color:var(--mut);border-top:1px solid #edf0f5;border-bottom:1px solid #edf0f5;padding:7px 0;margin:0 0 4px;font-variant-numeric:tabular-nums}
.prob{display:grid;grid-template-columns:19px minmax(0,1fr);gap:8px;align-items:start;padding:8px 0;border-bottom:1px dashed #edf0f5}
.prob input{width:15px;height:15px;margin:3px 0 0;accent-color:var(--acc);cursor:pointer}
.pt{font-size:12.5px;line-height:1.55;overflow-wrap:anywhere}
.pt a{color:#2b3440;text-decoration:none}
.pt a:hover{color:var(--acc);text-decoration:underline}
.badge{display:inline-block;font-size:9.5px;line-height:1.6;padding:0 5px;border-radius:99px;white-space:nowrap;margin-right:3px;vertical-align:1px}
.b-luogu{background:#eaf7ef;color:#0f7b3f}.b-leetcode{background:#fff4e8;color:#a15c00}.b-lanqiao{background:var(--soft);color:var(--acc)}
.pn{font-size:10.5px;color:var(--mut);margin-top:1px}
.phint{font-size:11px;line-height:1.65;color:#47618f;background:#f4f7ff;border-radius:5px;padding:4px 6px;margin-top:4px}
.scrim{position:fixed;inset:0;background:rgba(18,30,52,.16);z-index:21}
footer{color:var(--mut);font-size:11.5px;line-height:1.8;margin-top:16px}
footer a{color:var(--acc);text-decoration:none}
@media(max-width:760px){
  .w{padding:16px 10px 30px}.hero{align-items:flex-start}.hero-stat{display:none}h1{font-size:25px}
  .toolbar{grid-template-columns:1fr}.progress{width:100%}.tools{width:100%;flex-wrap:wrap}
  #q{width:0;flex:1 1 150px;max-width:none}.graph{max-height:70vh;min-height:420px}
  .workbench.has-panel{grid-template-columns:1fr}
  .panel{position:fixed;left:8px;right:8px;bottom:8px;top:auto;max-height:58vh;z-index:30;border-radius:16px;box-shadow:0 -10px 38px rgba(18,41,33,.2)}
  .panel-top{padding:12px 14px 9px}.legend .hint{display:none}
  .focusbar{font-size:11.5px;padding:7px 10px}
}
</style><link rel="stylesheet" href="assets/skill-tree.css"><script src="site-home.js" defer></script></head><body><div class="w">
<div class="topnav" role="navigation" aria-label="站点导航"><a href="./" data-local-home="index.html">首页</a><a href="路线.html">学习路线</a><a class="cur" href="技能树.html" aria-current="page">技能树</a><a href="考试范围.html">考试范围</a><a href="题库.html">题库</a></div>
<header class="hero">
  <div><h1>蓝桥技能树</h1>
  <p class="sub">省赛（初赛）打底，国赛加练，合并成一张图：先点亮前置，再做章节题。范围按第十五届蓝桥 B 组知识点大纲 + 2020–2026 省赛 / 2022–2025 国赛 B 组真题归为四级：<b>省赛核心</b>（省一必须，含省赛压轴已考的 LCA/树上差分/组合计数/期望）、<b>国赛核心</b>（国赛高频进阶）、<b>国赛选学</b>（B 组大纲内低频/压轴）、<b>竞赛拔高</b>（A 组/研究生大纲或竞赛提高）。复试是另一条考试线，不并入竞赛拔高；首页“复试”筛选按 C9 复试真题范围单独标出可复用课程。官方大纲不按省赛/国赛硬拆范围，这里按真题频次与先修顺序归类。标“知识铺垫”的节点是课件没单独展开、先补模型；无课程节点可点“详细讲义”系统学。</p></div>
  <div class="hero-stat"><b id="heroPct">0%</b><span id="heroMeta">0 / 0 必做</span></div>
</header>
<div class="toolbar">
  <div class="progress"><div class="track"><div class="fill" id="barFill"></div></div><span class="ptext" id="barText">0 / 0 必做</span></div>
  <div class="tools"><input id="q" placeholder="搜节点、知识点或题目" autocomplete="off" aria-label="搜索技能树"><button class="tbtn" id="foldAll" type="button">折叠全部</button><button class="tbtn" id="locate" type="button">定位未完成</button><button class="tbtn danger" id="reset" type="button">重置</button><span class="zoombox" role="group" aria-label="缩放画布"><button id="zoomOut" type="button" title="缩小 (Ctrl + 滚轮)">−</button><button id="zoomPct" type="button" title="恢复 100%">100%</button><button id="zoomIn" type="button" title="放大 (Ctrl + 滚轮)">+</button><button id="zoomFit" type="button" title="整张技能树缩进窗口">适应</button></span></div>
</div>
<div class="domnav" id="domnav" role="navigation" aria-label="领域快速跳转"></div>
<div class="legend"><span class="lg"><i class="dot"></i>省赛核心</span><span class="lg"><i class="dot n"></i>国赛核心</span><span class="lg"><i class="dot c"></i>国赛选学</span><span class="lg"><i class="dot e"></i>竞赛拔高</span><span class="hint"><b>__PRIMER_COUNT__</b> 个知识铺垫 · 顶部领域条快速跳转 · 拖动任意空白/节点平移 · 滚轮/双指缩放 · 双击空白适应全图</span></div>
<div class="focusbar" id="focusBar" hidden><span id="focusText"></span><button id="clearFocus" type="button">清除点亮</button></div>
<div class="workbench" id="workbench">
<div class="graph-wrap">
<div class="graph" id="graph"><div class="zoomstage" id="zoomStage"><div class="canvas" style="width:__CANVAS_W__px;height:__CANVAS_H__px">
<svg class="edges" viewBox="0 0 __CANVAS_W__ __CANVAS_H__" preserveAspectRatio="none">__EDGES__</svg>
__COLS__
__NODES__
</div></div></div>
</div>
<aside class="panel" id="panel" hidden aria-label="节点详情"></aside>
</div>
<footer>数据来自左程云《算法通关之路》、蓝桥真题与洛谷题单；范围按第十五届 B 组大纲 + 历年省赛/国赛 B 组真题归类，不冒充官方对省赛/国赛的硬切分。竞赛拔高是 A 组/研究生大纲或竞赛提高，不等于复试；复试按目标院校真题单独准备。标“知识铺垫”的节点，是课件没有单独成节、或需要先补基础的内容，由本页按“解决什么—怎么做—易错”补讲；无课程节点可点“详细讲义”。进度只保存在本机浏览器。可回 <a href="路线.html">学习路线</a> 看课程与笔记。</footer>
</div>
<script id="tree-data" type="application/json">__DATA__</script>
<script>
(function(){
  "use strict";
  var DATA=JSON.parse(document.getElementById("tree-data").textContent);
  var NODES=DATA.nodes, BY={}, DOMAIN={};
  NODES.forEach(function(n){BY[n.id]=n;});
  DATA.domains.forEach(function(d){DOMAIN[d.id]=typeof d.name==="string"?d.name:(d.name.zh||d.name.en);});
  var STORE="lanqiao-skill-progress-merged-v1";
  var LEVEL={province:"省赛核心",national:"国赛核心",course:"国赛选学",extra:"竞赛拔高"};
  var done=new Set();
  try{var raw=JSON.parse(localStorage.getItem(STORE)||"[]");if(Array.isArray(raw))done=new Set(raw);}catch(e){}
  var graph=document.getElementById("graph"), panel=document.getElementById("panel");
  var workbench=document.getElementById("workbench"), focusBar=document.getElementById("focusBar"), focusText=document.getElementById("focusText");
  var zoomStage=document.getElementById("zoomStage"), zoomPct=document.getElementById("zoomPct");
  var ZOOM_STORE="lanqiao-skill-zoom-v1", ZMIN=.15, ZMAX=2, zoom=1, CW=0, CH=0;
  try{var zraw=Number(localStorage.getItem(ZOOM_STORE));if(zraw>=ZMIN&&zraw<=ZMAX)zoom=zraw;}catch(e){}
  var canvas=graph.querySelector(".canvas"), svg=graph.querySelector(".edges");
  var domnav=document.getElementById("domnav");
  var colX={}, domChips=[], activeDom=null;
  var q=document.getElementById("q"), panelNode=null, active=null;
  var lastDragEnd=0;
  var barFill=document.getElementById("barFill"), barText=document.getElementById("barText");
  var heroPct=document.getElementById("heroPct"), heroMeta=document.getElementById("heroMeta");
  var FOLD_STORE="lanqiao-skill-fold-v3";
  // 默认全部领域展开；只恢复用户后来手动收起/展开的状态
  var folded=new Set();
  try{var fraw=JSON.parse(localStorage.getItem(FOLD_STORE)||"null");if(Array.isArray(fraw))folded=new Set(fraw.filter(function(id){return !!DOMAIN[id];}));}catch(e){}
  var NW=188, NH=62, LX=44, LY=78, XGAP=252, YGAP=84, FOLDW=78;
  function groupOf(id){return NODES.filter(function(n){return n.domain===id;}).sort(function(a,b){return (a.order||0)-(b.order||0);});}
  function ancestorIds(id){
    var seen={},out=[];
    function dfs(u){
      if(!BY[u]||seen[u])return;
      seen[u]=1;
      (BY[u].prereqs||[]).forEach(dfs);
      out.push(u);
    }
    dfs(id);
    return out;
  }
  function chainOf(id){return new Set(ancestorIds(id));}
  function ensureCols(ids){
    var changed=false;
    ids.forEach(function(id){
      var n=BY[id];
      if(n&&folded.has(n.domain)){folded.delete(n.domain);changed=true;}
    });
    if(changed){saveFold();reflow();}
  }
  function childIds(id){
    return NODES.filter(function(n){return (n.prereqs||[]).indexOf(id)!==-1;}).map(function(n){return n.id;});
  }
  function branchCount(ids, target){
    // 当前节点的直接前置分支数：从各直接前置到当前节点的并行入口
    var p=(BY[target].prereqs||[]).filter(function(x){return ids.has(x);});
    return p.length;
  }
  function saveFold(){try{localStorage.setItem(FOLD_STORE,JSON.stringify(Array.from(folded)));}catch(e){}}
  function posOf(id){var el=elOf(id);if(!el||el.hidden)return null;return [parseFloat(el.style.left)||0,parseFloat(el.style.top)||0];}
  function edgePath(a,b){
    var x1=a[0],y1=a[1],x2=b[0],y2=b[1],sx,tx,c1,c2,sy=y2+NH/2,ty=y1+NH/2;
    if(x1>x2){sx=x2+NW;tx=x1;c1=sx+48;c2=tx-48;}
    else if(x1<x2){sx=x2;tx=x1+NW;c1=sx-48;c2=tx+48;}
    else {sx=x2+NW;tx=x1+NW;c1=sx+44;c2=tx+44;}
    return "M "+sx+" "+sy+" C "+c1+" "+sy+", "+c2+" "+ty+", "+tx+" "+ty;
  }
  function drawEdges(){
    graph.querySelectorAll(".edge").forEach(function(path){
      var a=posOf(path.dataset.from),b=posOf(path.dataset.to);
      if(!a||!b){path.style.display="none";return;}
      path.style.display="";path.setAttribute("d",edgePath(a,b));
    });
  }
  function reflow(){
    var x=LX,maxBottom=0;
    var ds=DATA.domains.slice().sort(function(a,b){return (a.order||0)-(b.order||0);});
    ds.forEach(function(d){
      var isFolded=folded.has(d.id),col=graph.querySelector('[data-col="'+d.id+'"]');
      colX[d.id]=x;
      if(col){col.style.left=x+"px";col.classList.toggle("folded",isFolded);var f=col.querySelector(".cfold");if(f)f.textContent=isFolded?"+":"−";}
      groupOf(d.id).forEach(function(n,i){
        var el=elOf(n.id);if(!el)return;
        if(isFolded){el.hidden=true;return;}
        el.hidden=false;el.style.left=x+"px";el.style.top=(LY+i*YGAP)+"px";
        maxBottom=Math.max(maxBottom,LY+i*YGAP+NH);
      });
      x+=isFolded?FOLDW:XGAP;
    });
    var cw=Math.max(x+24,700),ch=Math.max(maxBottom+46,560);
    CW=cw; CH=ch;
    canvas.style.width=cw+"px";canvas.style.height=ch+"px";
    svg.setAttribute("viewBox","0 0 "+cw+" "+ch);svg.setAttribute("width",cw);svg.setAttribute("height",ch);
    applyZoom();
    drawEdges();
    syncDomNav();
  }
  var zoomSaveTimer=0, zoomClassTimer=0;
  function applyZoom(){
    if(!CW||!CH)return;
    zoomStage.style.width=(CW*zoom)+"px";
    zoomStage.style.height=(CH*zoom)+"px";
    canvas.style.transform="scale("+zoom+")";
    zoomPct.textContent=Math.round(zoom*100)+"%";
    canvas.classList.add("zooming");
    if(zoomClassTimer)clearTimeout(zoomClassTimer);
    zoomClassTimer=setTimeout(function(){zoomClassTimer=0;canvas.classList.remove("zooming");},220);
    if(!zoomSaveTimer)zoomSaveTimer=setTimeout(function(){
      zoomSaveTimer=0;try{localStorage.setItem(ZOOM_STORE,String(zoom));}catch(e){}
    },180);
  }
  function setZoom(z,clientX,clientY){
    z=Math.max(ZMIN,Math.min(ZMAX,Math.round(z*1000)/1000));
    if(Math.abs(z-zoom)<.0005)return;
    var gr=graph.getBoundingClientRect();
    var ax=(clientX==null?gr.left+gr.width/2:clientX)-gr.left;
    var ay=(clientY==null?gr.top+gr.height/2:clientY)-gr.top;
    var wx=(graph.scrollLeft+ax)/zoom, wy=(graph.scrollTop+ay)/zoom;
    zoom=z;
    applyZoom();
    graph.scrollLeft=wx*zoom-ax;
    graph.scrollTop=wy*zoom-ay;
  }
  function fitView(){
    if(!CW||!CH)return;
    var z=Math.min((graph.clientWidth-10)/CW,(graph.clientHeight-10)/CH);
    z=Math.max(ZMIN,Math.min(1,z));
    zoom=Math.round(z*1000)/1000;
    applyZoom();
    graph.scrollLeft=0;graph.scrollTop=0;
  }
  function toggleFold(id){
    if(folded.has(id))folded.delete(id);else folded.add(id);
    saveFold();reflow();if(!panel.hidden)close();
  }
  function buildDomNav(){
    if(!domnav)return;
    DATA.domains.slice().sort(function(a,b){return (a.order||0)-(b.order||0);}).forEach(function(d,i){
      var b=document.createElement("button");b.type="button";b.className="domchip";b.dataset.dom=d.id;
      b.title="跳到「"+(DOMAIN[d.id]||d.id)+"」列";
      var num=document.createElement("b");num.textContent=String(i+1).padStart(2,"0");
      var nm=document.createElement("span");nm.textContent=DOMAIN[d.id]||d.id;
      var dp=document.createElement("span");dp.className="dp";dp.dataset.domprog=d.id;dp.textContent="0/0";
      b.appendChild(num);b.appendChild(nm);b.appendChild(dp);
      b.addEventListener("click",function(){jumpToDomain(d.id);});
      domnav.appendChild(b);
      domChips.push({el:b,id:d.id});
    });
  }
  function syncDomNav(){
    if(!domChips.length)return;
    var threshold=graph.scrollLeft/zoom+Math.min(graph.clientWidth/zoom*.35,220)+40;
    var best=null,bx=-1;
    for(var i=0;i<domChips.length;i++){
      var id=domChips[i].id,x=colX[id]||0;
      if(x<=threshold&&x>bx){bx=x;best=id;}
    }
    if(!best)best=domChips[0].id;
    if(best===activeDom)return;
    activeDom=best;
    for(var j=0;j<domChips.length;j++)domChips[j].el.classList.toggle("on",domChips[j].id===best);
  }
  function jumpToDomain(id){
    if(folded.has(id)){folded.delete(id);saveFold();reflow();}
    var x=colX[id]||0;
    graph.scrollLeft=Math.max(0,x*zoom-20);graph.scrollTop=0;
    if(activeDom!==id){
      activeDom=id;
      for(var i=0;i<domChips.length;i++)domChips[i].el.classList.toggle("on",domChips[i].id===id);
    }
  }

  function esc(s){return String(s==null?"":s).replace(/[&<>"']/g,function(c){return {"&":"&amp;","<":"&lt;",">":"&gt;","\"":"&quot;","'":"&#39;"}[c];});}
  function req(n){return n.problems.filter(function(p){return p.required;});}
  function stat(n){var r=req(n), d=r.filter(function(p){return done.has(p.url);}).length;return {total:r.length,done:d,ok:r.length>0&&d===r.length};}
  function save(){try{localStorage.setItem(STORE,JSON.stringify(Array.from(done)));}catch(e){}}
  function elOf(id){return graph.querySelector('.node[data-id="'+id+'"]');}
  function updateCard(n){
    var s=stat(n), el=elOf(n.id); if(!el) return;
    el.classList.toggle("done",s.ok);
    var p=el.querySelector(".nprog"); if(p) p.textContent=s.total?s.done+"/"+s.total:"—";
    var bar=el.querySelector(".nbar i"); if(bar) bar.style.width=s.total?(s.done*100/s.total)+"%":"0";
  }
  function updateAll(){
    var all=new Set(), ds=new Set();
    NODES.forEach(function(n){req(n).forEach(function(p){all.add(p.url);if(done.has(p.url))ds.add(p.url);}); updateCard(n);});
    var pct=all.size?Math.round(ds.size*100/all.size):0;
    barFill.style.width=pct+"%"; barText.textContent=ds.size+" / "+all.size+" 必做";
    heroPct.textContent=pct+"%"; heroMeta.textContent=ds.size+" / "+all.size+" 必做";
    DATA.domains.forEach(function(d){
      var ns=NODES.filter(function(n){return n.domain===d.id;}), a=new Set(), dd=new Set();
      ns.forEach(function(n){req(n).forEach(function(p){a.add(p.url);if(done.has(p.url))dd.add(p.url);});});
      var e=graph.querySelector('[data-colprog="'+d.id+'"]');
      if(e) e.textContent=dd.size+"/"+a.size;
      var dp=domnav.querySelector('[data-domprog="'+d.id+'"]');
      if(dp) dp.textContent=dd.size+"/"+a.size;
    });
  }
  function course(n){
    if(!n.episodes||!n.episodes.length) return '<span class="pn">左神课没有单独成章；先看下面的知识铺垫，再点“详细讲义”系统学（含直觉、手推、模板、题解与自测）。</span>';
    return n.episodes.map(function(e){var s=String(e);while(s.length<3)s="0"+s;return '<a href="路线.html#l'+s+'">第 '+e+' 集</a>';}).join('<span class="pn"> · </span>');
  }
  function courseHTML(n){
    var detail=n.detail?'<a class="p-detail" href="'+esc(n.detail)+'" target="_blank" rel="noopener">详细讲义 ↗</a>':"";
    var label=(n.episodes&&n.episodes.length)?'对应课程':'无对应课程';
    return '<div class="p-course"><span class="lbl">'+label+'</span>'+course(n)+detail+'</div>';
  }
  function primerHTML(n){
    var p=n.primer; if(!p) return "";
    var steps=(p.how||[]).map(function(x){return '<li>'+esc(x)+'</li>';}).join("");
    return '<div class="p-primer"><div class="p-primer-head">知识铺垫<span>先看懂，再做题</span></div>'+
      (p.why?'<p>'+esc(p.why)+'</p>':'')+
      (steps?'<ol>'+steps+'</ol>':'')+
      (p.pitfall?'<div class="p-pitfall"><b>易错</b>'+esc(p.pitfall)+'</div>':'')+
      '</div>';
  }
  function problemHTML(p){
    var badge=p.platform==="lanqiao"?'<span class="badge b-lanqiao">蓝桥</span>':(p.platform==="leetcode"?'<span class="badge b-leetcode">LeetCode</span>':'<span class="badge b-luogu">洛谷</span>');
    var checked=done.has(p.url)?" checked":"";
    return '<div class="prob"><input type="checkbox" data-url="'+esc(p.url)+'"'+checked+' aria-label="标记完成：'+esc(p.title)+'">'+
      '<div><div class="pt">'+badge+'<a href="'+esc(p.url)+'" target="_blank" rel="noopener">'+esc(p.title)+'</a></div>'+
      '<div class="pn">'+esc(p.note||"")+(p.required?"":" · 选做")+'</div>'+
      (p.hint?'<div class="phint">提示：'+esc(p.hint)+'</div>':'')+'</div></div>';
  }
  function renderPanel(n){
    var s=stat(n);
    var anc=chainOf(n.id), pre=anc.size-1, kids=childIds(n.id);
    var tags=n.tags.map(function(t){return '<span class="badge" style="background:#f4f6f9;color:#6b7480">'+esc(t)+'</span>';}).join("");
    panel.innerHTML='<div class="panel-top"><div><p class="pk">'+esc(DOMAIN[n.domain]||"")+' · '+LEVEL[n.level]+'</p><h2>'+esc(n.name)+'</h2></div><button class="close" id="closePanel" type="button" aria-label="关闭">×</button></div>'+
      '<div class="panel-body">'+
        '<div class="p-focusnote"><b>左侧原图已点亮</b><span>'+pre+' 个前置节点（'+branchCount(anc,n.id)+' 条并行入口）+ 当前节点；'+kids.length+' 个后继用虚线描边。并行的前置分支都留在原位置，其余节点已变暗。</span></div>'+
        (n.summary?'<p class="p-summary">'+esc(n.summary)+'</p>':"")+
        courseHTML(n)+
        (n.detail&&n.detail.indexOf("foundation-")!==-1?'<div class="p-gap">这页是完整自学讲义：从直觉、手推、模板到典型题、易错点与自测，覆盖该节点的基础与进阶缺口。</div>':"")+
        primerHTML(n)+
        '<div class="p-key"><b>题眼 / 易错点</b>'+esc(n.key||"")+'</div>'+
        '<div class="p-prog" id="panelProg">必做 '+s.total+' · 已完成 '+s.done+'</div>'+
        '<div class="p-list">'+n.problems.map(problemHTML).join("")+'</div>'+
        '<div class="p-meta"><div><span class="lbl">标签</span>'+tags+'</div></div>'+
      '</div>';
    var c=panel.querySelector("#closePanel"); if(c)c.addEventListener("click",close);
  }
  function clearFocusClasses(){
    document.querySelectorAll(".node").forEach(function(e){e.classList.remove("focus","current","next","focus-dim","active");});
    document.querySelectorAll(".edge").forEach(function(e){e.classList.remove("focus-edge","next-edge","focus-dim","hot","fade");});
  }
  function close(){
    panel.hidden=true; workbench.classList.remove("has-panel"); focusBar.hidden=true; active=null; panelNode=null;
    if(location.hash&&history.replaceState) history.replaceState(null,"",location.pathname+location.search);
    clearFocusClasses();
  }
  function openNode(id){
    var n=BY[id], el=elOf(id); if(!n||!el) return;
    var anc=chainOf(id);
    ensureCols(Array.from(anc).concat([id]));
    var kids=new Set(childIds(id)), pre=anc.size-1;
    active=id; panelNode=n;
    document.querySelectorAll(".node").forEach(function(e){
      var isCur=e.dataset.id===id, on=anc.has(e.dataset.id), isNext=!on&&kids.has(e.dataset.id);
      e.classList.toggle("current",isCur);
      e.classList.toggle("focus",on&&!isCur);
      e.classList.toggle("next",isNext);
      e.classList.toggle("focus-dim",!on&&!isNext);
      e.classList.remove("active");
    });
    document.querySelectorAll(".edge").forEach(function(e){
      var a=e.dataset.from,b=e.dataset.to;
      var path=anc.has(a)&&anc.has(b);
      var nxt=(a===id&&kids.has(b));
      e.classList.toggle("focus-edge",path);
      e.classList.toggle("next-edge",nxt);
      e.classList.toggle("focus-dim",!path&&!nxt);
    });
    renderPanel(n);
    panel.hidden=false; workbench.classList.add("has-panel");
    focusText.innerHTML='<b>'+esc(n.name)+'</b>：点亮 '+pre+' 个前置（'+branchCount(anc,id)+' 条直接前置入口，并行分支在原位）+ 虚线后继 '+kids.size+' 个，其余变暗。';
    focusBar.hidden=false;
    if(history.replaceState) history.replaceState(null,"","#"+id);
    requestAnimationFrame(function(){reveal(el);});
  }
  function reveal(el){
    if(!el)return; var gr=graph.getBoundingClientRect(), r=el.getBoundingClientRect();
    if(r.left<gr.left||r.right>gr.right) graph.scrollLeft+=r.left-gr.left-30;
    if(r.top<gr.top||r.bottom>gr.bottom) graph.scrollTop+=r.top-gr.top-30;
  }
  graph.addEventListener("click",function(e){
    if(Date.now()-lastDragEnd<300)return;
    var col=e.target.closest(".colhead");
    if(col){toggleFold(col.dataset.col);return;}
    var n=e.target.closest(".node");if(n){openNode(n.dataset.id);}
  });
  graph.addEventListener("keydown",function(e){
    var col=e.target.closest(".colhead");
    if(col&&(e.key==="Enter"||e.key===" ")){e.preventDefault();toggleFold(col.dataset.col);}
  });
  panel.addEventListener("click",function(e){
    var b=e.target.closest("[data-goto]"); if(!b)return;
    var id=b.dataset.goto, target=elOf(id); if(!target)return;
    close(); openNode(id);
  });
  panel.addEventListener("change",function(e){
    var cb=e.target.closest('input[type="checkbox"][data-url]'); if(!cb)return;
    if(cb.checked)done.add(cb.dataset.url);else done.delete(cb.dataset.url);
    save(); updateAll();
    if(panelNode){var s=stat(panelNode), p=document.getElementById("panelProg");if(p)p.textContent="必做 "+s.total+" · 已完成 "+s.done;}
  });
  document.getElementById("clearFocus").addEventListener("click",close);
  document.addEventListener("keydown",function(e){if(e.key==="Escape"&&!panel.hidden)close();});
  q.addEventListener("input",function(){
    var v=q.value.trim().toLowerCase(), first=null, count=0, need=new Set();
    document.querySelectorAll(".node").forEach(function(el){
      var hit=!v||el.dataset.search.indexOf(v)!==-1;
      el.classList.toggle("dim",!!v&&!hit); el.classList.toggle("hit",!!v&&hit);
      if(hit&&!first)first=el; if(!!v&&hit){count++;need.add(el.dataset.domain);}
    });
    q.dataset.count=v?String(count):"";
    if(v&&need.size){
      var changed=false;
      need.forEach(function(id){if(folded.has(id)){folded.delete(id);changed=true;}});
      if(changed){saveFold();reflow();}
    }
  });
  q.addEventListener("keydown",function(e){if(e.key==="Enter"){var el=graph.querySelector(".node.hit");if(el){openNode(el.dataset.id);}}});
  var foldAll=document.getElementById("foldAll");
  foldAll.addEventListener("click",function(){
    if(folded.size>=DATA.domains.length){
      folded.clear();foldAll.textContent="折叠全部";
    }else{
      DATA.domains.forEach(function(d){folded.add(d.id);});foldAll.textContent="展开全部";
    }
    saveFold();reflow();if(!panel.hidden)close();
  });
  if(folded.size>=DATA.domains.length)foldAll.textContent="展开全部";
  document.getElementById("locate").addEventListener("click",function(){
    var el=graph.querySelector(".node:not(.done)"); if(!el){alert("全部节点都已完成。");return;} openNode(el.dataset.id);
  });
  document.getElementById("reset").addEventListener("click",function(){
    if(!confirm("确定清空这张技能树的所有做题进度？"))return;
    done.clear(); save(); updateAll(); close();
  });
  // 任意位置按住拖动平移（节点/列标题上按住超过 6px 也算拖动，松手不误触点击）；双指捏合缩放
  // 指针事件按帧合并：高回报率鼠标(500/1000Hz)不会每来一个事件就写一次 scrollLeft
  var drag=null, pts=new Map(), pinch=null, moveRaf=0;
  function flushMove(){
    moveRaf=0;
    if(pinch&&pts.size>=2){
      var a=Array.from(pts.values());
      var d=Math.hypot(a[0].x-a[1].x,a[0].y-a[1].y);
      if(d<=1)return;
      var z=Math.max(ZMIN,Math.min(ZMAX,pinch.z0*d/pinch.d0));
      zoom=z;applyZoom();
      var midx=(a[0].x+a[1].x)/2,midy=(a[0].y+a[1].y)/2;
      var gr=graph.getBoundingClientRect();
      graph.scrollLeft=pinch.wx*zoom-(midx-gr.left);
      graph.scrollTop=pinch.wy*zoom-(midy-gr.top);
      return;
    }
    if(drag&&drag.moved){
      graph.scrollLeft=drag.sl-drag.dx;
      graph.scrollTop=drag.st-drag.dy;
    }
  }
  graph.addEventListener("pointerdown",function(e){
    if(e.pointerType==="mouse"&&e.button!==0)return;
    pts.set(e.pointerId,{x:e.clientX,y:e.clientY});
    if(pts.size===2){
      var a=Array.from(pts.values());
      var midx=(a[0].x+a[1].x)/2,midy=(a[0].y+a[1].y)/2;
      var gr=graph.getBoundingClientRect();
      var d0=Math.hypot(a[0].x-a[1].x,a[0].y-a[1].y);
      if(d0>1){
        pinch={d0:d0,z0:zoom,wx:(graph.scrollLeft+midx-gr.left)/zoom,wy:(graph.scrollTop+midy-gr.top)/zoom};
        drag=null;graph.classList.remove("dragging");
        try{graph.setPointerCapture(e.pointerId);}catch(err){}
      }
      e.preventDefault();
      return;
    }
    if(pinch)return;
    drag={id:e.pointerId,x:e.clientX,y:e.clientY,sl:graph.scrollLeft,st:graph.scrollTop,dx:0,dy:0,moved:false};
  },true);
  graph.addEventListener("pointermove",function(e){
    if(pts.has(e.pointerId))pts.set(e.pointerId,{x:e.clientX,y:e.clientY});
    if(pinch&&pts.size>=2){
      e.preventDefault();
      if(!moveRaf)moveRaf=requestAnimationFrame(flushMove);
      return;
    }
    if(!drag||e.pointerId!==drag.id)return;
    var dx=e.clientX-drag.x,dy=e.clientY-drag.y;
    if(!drag.moved&&Math.hypot(dx,dy)>6){
      drag.moved=true;graph.classList.add("dragging");
      try{graph.setPointerCapture(e.pointerId);}catch(err){}
    }
    if(drag.moved){
      drag.dx=dx;drag.dy=dy;e.preventDefault();
      if(!moveRaf)moveRaf=requestAnimationFrame(flushMove);
    }
  });
  function up(e){
    if(e&&e.pointerId!=null)pts.delete(e.pointerId);
    if(drag&&(!e||e.pointerId===drag.id)){
      if(drag.moved){
        if(moveRaf){cancelAnimationFrame(moveRaf);moveRaf=0;}
        graph.scrollLeft=drag.sl-drag.dx;graph.scrollTop=drag.st-drag.dy;
        lastDragEnd=Date.now();
      }
      drag=null;
    }
    if(pts.size<2){
      if(pinch){pinch=null;if(moveRaf){cancelAnimationFrame(moveRaf);moveRaf=0;}}
      if(!drag)graph.classList.remove("dragging");
    } else if(pinch)graph.classList.remove("dragging");
  }
  graph.addEventListener("pointerup",up);graph.addEventListener("pointercancel",up);
  graph.addEventListener("dblclick",function(e){
    if(e.target.closest(".node")||e.target.closest(".colhead")||e.target.closest("button"))return;
    fitView();
  });
  var syncRaf=0;
  graph.addEventListener("scroll",function(){
    if(syncRaf)return;
    syncRaf=requestAnimationFrame(function(){syncRaf=0;syncDomNav();});
  },{passive:true});
  document.getElementById("zoomOut").addEventListener("click",function(){setZoom(zoom-.1);});
  document.getElementById("zoomIn").addEventListener("click",function(){setZoom(zoom+.1);});
  document.getElementById("zoomPct").addEventListener("click",function(){setZoom(1);});
  document.getElementById("zoomFit").addEventListener("click",fitView);
  // 滚轮缩放也按帧合并：一轮滚轮/触控板手势最多一帧触发一次布局与重绘
  var wheelAcc=null, wheelRaf=0;
  function flushWheel(){
    wheelRaf=0;if(!wheelAcc)return;
    var p=wheelAcc;wheelAcc=null;
    var f=Math.max(.6,Math.min(1.6,p.factor));
    setZoom(zoom*f,p.x,p.y);
  }
  graph.addEventListener("wheel",function(e){
    var dy=e.deltaY;
    if(e.deltaMode===1)dy*=16;else if(e.deltaMode===2)dy*=100;
    if(dy===0)return;
    if(e.shiftKey&&!e.ctrlKey&&!e.metaKey){e.preventDefault();graph.scrollLeft+=dy;return;}
    e.preventDefault();
    var rate=e.ctrlKey||e.metaKey?0.006:0.0012;
    var factor=Math.max(1/1.35,Math.min(1.35,Math.exp(-dy*rate)));
    if(!wheelAcc)wheelAcc={factor:1,x:e.clientX,y:e.clientY};
    wheelAcc.factor*=factor;wheelAcc.x=e.clientX;wheelAcc.y=e.clientY;
    if(!wheelRaf)wheelRaf=requestAnimationFrame(flushWheel);
  },{passive:false});
  buildDomNav();
  reflow();
  updateAll();
  var deep=decodeURIComponent(location.hash.slice(1));
  if(deep&&BY[deep]){openNode(deep);reveal(elOf(deep));}
})();
</script>
</body></html>
'''

html = (HTML.replace("__CANVAS_W__", str(canvas_w))
        .replace("__CANVAS_H__", str(canvas_h))
        .replace("__PRIMER_COUNT__", str(primer_count))
        .replace("__EDGES__", edges_html)
        .replace("__COLS__", "".join(col_html))
        .replace("__NODES__", nodes_html)
        .replace("__DATA__", data_json))
OUT.write_text(html, encoding="utf-8")
print(f"wrote {OUT} ({OUT.stat().st_size} bytes), canvas {canvas_w}x{canvas_h}, nodes {len(nodes)}")