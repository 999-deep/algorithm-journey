const fs = require('fs');
const OUT = 'C:/Users/16581/Desktop/算法通关之路/jishi/';
const DATA = JSON.parse(fs.readFileSync(OUT + 'zuo-data2.json', 'utf8'));
const LESSON = {}, CHAP = {}, STAGE = {}, TSTAGE = {};
DATA.probs.forEach(p => {
  if (p.lessonName && !LESSON[p.lesson]) LESSON[p.lesson] = p.lessonName;
  if (p.cat && !CHAP[p.lesson]) CHAP[p.lesson] = p.cat;
  if (p.stage && !STAGE[p.lesson]) STAGE[p.lesson] = p.stage;
  if (p.cat && p.stage && !TSTAGE[p.cat]) TSTAGE[p.cat] = p.stage;
});

const html = `<!DOCTYPE html>
<html lang="zh-CN"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>左神算法通关 · 题单</title>
<style>
:root{--bg:#f5f5f7;--card:#fff;--tx:#1d1d1f;--sub:#6e6e73;--line:#e5e5ea;--ac:#0071e3;--ac2:#eef4ff}
*{box-sizing:border-box}
body{margin:0;padding:26px 20px 70px;background:var(--bg);color:var(--tx);
  font:15px/1.75 -apple-system,BlinkMacSystemFont,"Segoe UI","PingFang SC","Microsoft YaHei",sans-serif}
.layout{display:flex;gap:22px;max-width:1320px;margin:0 auto;align-items:flex-start}
.side{flex:0 0 258px;position:sticky;top:16px;max-height:calc(100vh - 32px);overflow:auto;
  background:var(--card);border:1px solid var(--line);border-radius:14px;padding:12px 10px;
  font-size:13px;line-height:1.6;margin-top:54px}
.side .sd{color:var(--sub);font-size:11.5px;padding:2px 8px 6px;letter-spacing:.4px}
.side details{margin:2px 0}
.side summary{cursor:pointer;list-style:none;padding:5px 8px;border-radius:7px;display:flex;align-items:center;gap:6px;font-weight:600;color:#1d1d1f}
.side summary::-webkit-details-marker{display:none}
.side summary:hover{background:#f4f5f7}
.side summary .n{margin-left:auto;color:var(--sub);font-weight:500;font-size:11px}
.side a{display:block;padding:3px 8px 3px 20px;border-radius:6px;color:#3a3a3c;text-decoration:none;font-size:12.5px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.side a:hover{background:#eef4ff;color:var(--ac)}
.side a.l{color:var(--sub)}
.side a.l:hover{color:var(--ac)}
.side details.st>summary{padding-left:24px;font-size:12px;color:#6e6e73}
.side details.st a.l{padding-left:38px;font-size:12px}
.side details.sg>summary{font-weight:700;color:#1d1d1f}
.side details.sg{margin:6px 0}
.side details.sg .n{font-weight:500}
.w{flex:1;min-width:0;max-width:980px}
h1{font-size:26px;letter-spacing:-.4px;margin:0 0 4px;font-weight:600}
.sub{color:var(--sub);font-size:13.5px;margin-bottom:14px}
.sub b{color:var(--tx);font-weight:600}
.sum{display:flex;gap:10px;flex-wrap:wrap;margin-bottom:14px;font-size:13px}
.sum span{background:var(--card);border:1px solid var(--line);border-radius:9px;padding:5px 12px;color:var(--sub)}
.sum b{color:var(--tx)}
.bar{display:flex;gap:10px;flex-wrap:wrap;align-items:center;margin-bottom:10px}
.mode{display:flex;border:1px solid var(--line);border-radius:10px;overflow:hidden;background:var(--card)}
.mode button{border:0;background:transparent;padding:7px 15px;font-size:13.5px;color:var(--sub);cursor:pointer}
.mode button.on{background:var(--ac);color:#fff}
#q{flex:1;min-width:180px;padding:8px 13px;border:1px solid var(--line);border-radius:10px;
  font-size:14px;background:var(--card);outline:none}
#q:focus{border-color:var(--ac)}
.chips{display:flex;gap:7px;flex-wrap:wrap;margin-bottom:14px}
.chip{border:1px solid var(--line);background:var(--card);border-radius:20px;padding:4px 12px;
  font-size:12.5px;color:var(--sub);cursor:pointer}
.chip:hover{border-color:#c7c7cc;color:var(--tx)}
.chip.on{background:var(--ac);border-color:var(--ac);color:#fff}
.chip small{opacity:.62;margin-left:4px;font-size:11px}

/* 章节卡（按集数） */
.chap{background:var(--card);border:1px solid var(--line);border-radius:14px;margin-bottom:12px;overflow:hidden}
.ct{display:flex;align-items:center;gap:10px;padding:13px 18px;cursor:pointer;user-select:none;font-size:15.5px;font-weight:600}
.ct:hover{background:#fafafa}
.ct .ar{width:8px;height:8px;border-right:2px solid #b0b0b6;border-bottom:2px solid #b0b0b6;transform:rotate(-45deg);transition:.18s}
.chap.open .ct .ar{transform:rotate(45deg)}
.ct .n{margin-left:auto;font-size:12.5px;color:var(--sub);font-weight:500;display:flex;gap:8px;align-items:center}
.cb{display:none;border-top:1px solid var(--line)}
.chap.open .cb{display:block}
.lh{display:flex;align-items:center;gap:8px;padding:8px 18px 4px;background:#fafafb;
  border-top:1px solid #f2f2f5;font-size:12.5px;color:var(--sub)}
.lh:first-child{border-top:0}
.lh a{color:var(--ac);text-decoration:none}
.lh a:hover{text-decoration:underline}
.lh .lno{font-family:ui-monospace,Consolas,monospace;font-weight:600;color:#3a3a3c}
.lh b{color:#3a3a3c;font-weight:500}

/* 专题卡 */
.sec{background:var(--card);border:1px solid var(--line);border-radius:14px;margin-bottom:12px;overflow:hidden}
.sh{display:flex;align-items:center;gap:10px;padding:13px 18px;cursor:pointer;user-select:none;font-size:15.5px;font-weight:600}
.sh:hover{background:#fafafa}
.sh .stg{font-size:11.5px;color:#6e6e73;background:#f2f2f7;border-radius:6px;padding:2px 8px;font-weight:500;white-space:nowrap}
.sh .ar{width:8px;height:8px;border-right:2px solid #b0b0b6;border-bottom:2px solid #b0b0b6;transform:rotate(-45deg);transition:.18s}
.sec.open .sh .ar{transform:rotate(45deg)}
.sh .n{margin-left:auto;font-size:12.5px;color:var(--sub);font-weight:500}
.rows{display:none;border-top:1px solid var(--line)}
.sec.open .rows{display:block}

/* 题目行 */
.tg-h{font-size:12px;font-weight:600;color:#6e6e73;background:#fafafb;padding:6px 18px;border-top:1px solid #f2f2f5;letter-spacing:.3px}
.tg-h i{font-style:normal;color:#aeaeb2;font-weight:500;margin-left:4px}
.ls{border-top:1px solid #f2f2f5}
.ls summary{padding:8px 18px;cursor:pointer;font-size:13px;color:#3a3a3c;display:flex;align-items:center;gap:8px;background:#fafafb}
.ls summary::-webkit-details-marker{display:none}
.ls summary .n{margin-left:auto;color:#aeaeb2;font-size:11.5px}
.pr{border-top:1px solid #f2f2f5}
.pr:first-child{border-top:0}
.ln{display:flex;align-items:center;gap:8px;padding:9px 18px;flex-wrap:wrap}
.ln:hover{background:#fbfbfc}
.pt{font-size:14.5px;color:var(--tx);text-decoration:none;flex:1 1 260px;min-width:0;
  overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
a.pt{color:var(--ac)}
a.pt:hover{text-decoration:underline}
.dv{font-size:11.5px;padding:1px 7px;border-radius:6px;white-space:nowrap;font-weight:600;flex:0 0 auto}
.dv.简单{background:#e3f6e9;color:#1a7f47}
.dv.中等{background:#fdf0dc;color:#9a6200}
.dv.困难{background:#fde8e8;color:#b3261e}
.ct2{font-size:11.5px;color:#6e6e73;background:#f4f5f7;border-radius:6px;padding:1px 7px;white-space:nowrap;flex:0 0 auto}
.pf{font-size:11.5px;color:#aeaeb2;flex:0 0 auto}
.bn{font-size:12px;color:var(--sub);text-decoration:none;border:1px solid var(--line);border-radius:6px;
  padding:1px 8px;white-space:nowrap;flex:0 0 auto}
.bn:hover{border-color:var(--ac);color:var(--ac);background:var(--ac2)}
.tg{font-size:11.5px;color:var(--sub);background:none;border:1px dashed var(--line);border-radius:6px;
  padding:1px 8px;cursor:pointer;flex:0 0 auto}
.tg:hover{border-color:var(--ac);color:var(--ac)}
.ds{display:none;padding:0 18px 12px;font-size:13.5px;color:#48484a;line-height:1.85;white-space:pre-wrap}
.ds.on{display:block}
.ds.gray{color:#8e8e93;font-style:italic}
.none{padding:30px;text-align:center;color:var(--sub);font-size:13.5px;display:none}
@media(max-width:640px){.pf,.ct2{display:none}.pt{flex:1 1 100%}}
.topnav{display:flex;gap:8px;align-items:center;flex-wrap:wrap;margin:0 0 16px;font-size:13px}
.topnav a{text-decoration:none;color:#374151;background:#fff;border:1px solid #e5e7eb;border-radius:8px;padding:5px 12px;line-height:1.4}
.topnav a:hover{border-color:#93c5fd;color:#1d4ed8}
.topnav a.back{color:#1d4ed8;border-color:#bfdbfe;background:#eff6ff;font-weight:500}
.topnav a.cur{background:#1d4ed8;border-color:#1d4ed8;color:#fff}
</style></head><body>
<div class="layout">
<aside class="side" id="side"></aside>
<div class="w">
<div class="topnav"><a class="back" href="../index.html" onclick="if(history.length>1){history.back();return false}">← 返回</a><a href="../路线.html">学习路线</a><a href="蓝桥题单.html">蓝桥杯真题</a><a href="C9题单.html">复试上机</a><a href="左神题单.html" class="cur">左神题单</a></div>
<h1>左神算法通关 · 题单</h1>
<div class="sub">每个模型配它的原题，<b>点「笔记」看每集的讲解</b>；左侧目录可点击跳转</div>
<div class="sum" id="sum"></div>
<div class="bar">
  <div class="mode"><button id="mCat" class="on">按专题</button><button id="mLesson">按章节 / 集数</button></div>
  <input id="q" placeholder="搜题目 / 集号 / 章节">
</div>
<div class="chips" id="chips"></div>
<div id="list"></div>
<div class="none" id="none">没有匹配的题目</div>
</div>
</div>
<script>
var DATA = __DATA__;
var LESSON = __LESSON__;
var CHAP = __CHAP__;
var STAGE = __STAGE__;
var TSTAGE = __TSTAGE__;
var TOTAL = DATA.totalLessons || 212;
var state = { mode: 'cat', level: '', q: '' };
var DIFFS = ['简单','中等','困难'];
function esc(s){ return String(s).replace(/&/g,'&amp;').replace(/</g,'&lt;').replace(/>/g,'&gt;').replace(/"/g,'&quot;'); }
function mdLink(p){ return '../notes/class' + String(p.lesson).padStart(3,'0') + '.html'; }
function pass(p){
  if (state.level && p.level !== state.level) return false;
  if (state.q) {
    var q = state.q.toLowerCase();
    var hay = (p.title + ' ' + p.code + ' ' + p.lesson + ' ' + (p.cat||'') + ' '
      + (p.stage||'') + ' ' + (p.lessonName||'') + ' ' + (CHAP[p.lesson]||'') + ' ' + (p.plat||'')).toLowerCase();
    if (hay.indexOf(q) < 0) return false;
  }
  return true;
}
function rowHTML(p){
  var h = '<div class="pr"><div class="ln">'
    + (p.link ? '<a class="pt" href="' + esc(p.link) + '" target="_blank" title="' + esc(p.title) + '">' + esc(p.title) + '</a>'
              : '<span class="pt" title="' + esc(p.title) + '">' + esc(p.title) + '</span>')
    + '<span class="dv ' + p.level + '">' + p.level + '</span>'
    + (p.cat ? '<span class="ct2">' + esc(p.cat) + '</span>' : '')
    + '<span class="pf">' + esc(p.plat || '') + '</span>'
    + '<a class="bn" href="' + mdLink(p) + '" target="_blank">笔记</a>'
    + (p.desc ? '<button class="tg" onclick="tg(this)">题面</button>' : '')
    + '</div>';
  if (p.desc) h += '<div class="ds">' + esc(p.desc) + '</div>';
  return h + '</div>';
}
function render(){
  var arr = DATA.probs.filter(pass);
  var h = '';
  if (state.mode === 'cat') {
    var g = {}, order = [];
    arr.forEach(function(p){ var k = p.cat || '其他'; if (!g[k]) { g[k] = []; order.push(k); } g[k].push(p); });
    order.sort(function(a,b){ return Math.min.apply(null, g[a].map(function(p){ return p.lesson; })) - Math.min.apply(null, g[b].map(function(p){ return p.lesson; })); });
    order.forEach(function(k, idx){
      var list = g[k];
      var c = {}; list.forEach(function(p){ c[p.level] = (c[p.level]||0)+1; });
      var parts = DIFFS.filter(function(d){ return c[d]; }).map(function(d){ return d + ' ' + c[d]; }).join(' · ');
      h += '<div class="sec" id="sec' + idx + '"><div class="sh" onclick="this.parentNode.classList.toggle(\\'open\\')">'
         + '<span class="ar"></span>'
         + (TSTAGE[k] ? '<span class="stg">' + esc(TSTAGE[k]) + '</span>' : '')
         + '<span>' + esc(k) + '</span><span class="n">' + list.length + ' 题 · ' + parts + '</span></div>'
         + '<div class="rows">' + (function(){ var byL = {}, ln = []; list.forEach(function(p){ if (!byL[p.lesson]) { byL[p.lesson] = []; ln.push(p.lesson); } byL[p.lesson].push(p); }); ln.sort(function(a,b){ return a - b; }); var b2 = ''; ln.forEach(function(no){ var ls = byL[no]; b2 += '<details class="ls"><summary><span class="lno">第 ' + no + ' 集</span> ' + esc(LESSON[no] || '') + '<span class="n">' + ls.length + ' 题</span></summary>' + ls.map(rowHTML).join('') + '</details>'; }); return b2; })() + '</div></div>';
    });
  } else {
    // 章节 -> 集 -> 题
    var byLesson = {}, lessons = [];
    arr.forEach(function(p){ if (!byLesson[p.lesson]) { byLesson[p.lesson] = []; lessons.push(p.lesson); } byLesson[p.lesson].push(p); });
    lessons.sort(function(a,b){ return a - b; });
    var byChap = {}, chapOrder = [];
    lessons.forEach(function(no){
      var cn = CHAP[no] || '未归类';
      if (!byChap[cn]) { byChap[cn] = []; chapOrder.push(cn); }
      byChap[cn].push(no);
    });
    chapOrder.sort(function(a,b){ return Math.min.apply(null, byChap[a]) - Math.min.apply(null, byChap[b]); });
    chapOrder.forEach(function(cn, idx){
      var ls = byChap[cn];
      var total = 0; ls.forEach(function(no){ total += byLesson[no].length; });
      var first = ls[0], last = ls[ls.length - 1];
      var range = first === last ? '第 ' + first + ' 集' : '第 ' + first + '–' + last + ' 集';
      h += '<div class="chap' + (state.q ? ' open' : '') + '" id="chap' + idx + '">'
         + '<div class="ct" onclick="this.parentNode.classList.toggle(\\'open\\')"><span class="ar"></span>'
         + '<span>' + esc(cn) + '</span>'
         + '<span class="n"><span>' + range + '</span><span>' + ls.length + ' 集 · ' + total + ' 题</span></span></div><div class="cb">';
      ls.forEach(function(no){
        var list = byLesson[no];
        h += '<details class="ls"><summary class="lh" id="l-' + no + '"><span class="lno">第 ' + no + ' 集</span>'
           + '<b><a href="../notes/class' + String(no).padStart(3,'0') + '.html" target="_blank">' + esc(LESSON[no] || '') + '</a></b>'
           + '<span class="n">' + list.length + ' 题</span></summary>'
           + list.map(rowHTML).join('') + '</details>';
      });
      h += '</div></div>';
    });
  }
  document.getElementById('list').innerHTML = h;
  document.getElementById('none').style.display = arr.length ? 'none' : 'block';
  var c = {}; arr.forEach(function(p){ c[p.level] = (c[p.level]||0)+1; });
  document.getElementById('sum').innerHTML = '<span><b>' + arr.length + '</b> 题</span>'
    + DIFFS.filter(function(d){ return c[d]; }).map(function(d){ return '<span>' + d + ' <b>' + c[d] + '</b></span>'; }).join('')
    + '<span>课程 <b>' + TOTAL + '</b> 集 · 有题 <b>' + Object.keys(byLessonCount(arr)).length + '</b> 集</span>'
    + '<span><b>' + new Set(arr.map(function(p){ return p.cat; })).size + '</b> 个专题</span>';
}
function byLessonCount(arr){ var m = {}; arr.forEach(function(p){ m[p.lesson] = 1; }); return m; }
function tg(btn){
  var ds = btn.closest('.ln').nextElementSibling;
  if (!ds) return;
  ds.classList.toggle('on');
  btn.textContent = ds.classList.contains('on') ? '收起' : '题面';
}
function chips(){
  var h = '<button class="chip' + (state.level ? '' : ' on') + '" onclick="setLv(\\'\\')">全部<small>' + DATA.probs.length + '</small></button>';
  DIFFS.forEach(function(d){
    var n = DATA.probs.filter(function(p){ return p.level === d; }).length;
    h += '<button class="chip' + (state.level === d ? ' on' : '') + '" onclick="setLv(\\'' + d + '\\')">' + d + '<small>' + n + '</small></button>';
  });
  document.getElementById('chips').innerHTML = h;
}
function setLv(v){ state.level = (state.level === v ? '' : v); chips(); render(); }
function setMode(m){
  state.mode = m;
  document.getElementById('mCat').className = m === 'cat' ? 'on' : '';
  document.getElementById('mLesson').className = m === 'lesson' ? 'on' : '';
  render();
}
document.getElementById('mCat').onclick = function(){ setMode('cat'); };
document.getElementById('mLesson').onclick = function(){ setMode('lesson'); };
document.getElementById('q').oninput = function(){ state.q = this.value.trim(); render(); };
function goCat(idx){
  state.q = ''; state.level = '';
  var q = document.getElementById('q'); if (q) q.value = '';
  chips(); setMode('cat');
  setTimeout(function(){
    document.querySelectorAll('.chap').forEach(function(c){ c.classList.remove('open'); });
    var el = document.getElementById('sec' + idx);
    if (el) { el.classList.add('open'); el.scrollIntoView({ behavior: 'smooth', block: 'start' }); }
  }, 60);
}
function goLesson(no){
  state.q = ''; state.level = '';
  var q = document.getElementById('q'); if (q) q.value = '';
  chips(); setMode('lesson');
  setTimeout(function(){
    var el = document.getElementById('l-' + no);
    if (!el) return;
    var c = el.closest('.chap'); if (c) c.classList.add('open');
    var d = el.closest('details.ls'); if (d) d.open = true;
    el.scrollIntoView({ behavior: 'smooth', block: 'start' });
  }, 60);
}
function renderSide(){
  var byTopic = {}, topicOrder = [];
  DATA.probs.forEach(function(p){ var k = p.cat || '其他'; if (!byTopic[k]) { byTopic[k] = []; topicOrder.push(k); } byTopic[k].push(p); });
  topicOrder.sort(function(a,b){ return Math.min.apply(null, byTopic[a].map(function(p){ return p.lesson; })) - Math.min.apply(null, byTopic[b].map(function(p){ return p.lesson; })); });
  var stageOrder = [], byStage = {};
  topicOrder.forEach(function(k){
    var s = TSTAGE[k] || '其他';
    if (!byStage[s]) { byStage[s] = []; stageOrder.push(s); }
    byStage[s].push(k);
  });
  var h = '<div class="sd">阶段 / 专题 · 点专题跳到该章</div>';
  stageOrder.forEach(function(s){
    var tps = byStage[s], cnt = 0;
    tps.forEach(function(k){ cnt += byTopic[k].length; });
    h += '<details class="sg" open><summary>' + esc(s) + '<span class="n">' + tps.length + ' 专题 · ' + cnt + ' 题</span></summary>';
    tps.forEach(function(k){
      var idx = topicOrder.indexOf(k);
      var list = byTopic[k];
      var seen = {}, nos = [];
      list.forEach(function(p){ if (!seen[p.lesson]) { seen[p.lesson] = 1; nos.push(p.lesson); } });
      nos.sort(function(a,b){ return a - b; });
      h += '<details class="st"><summary onclick="goCat(' + idx + ')">' + esc(k) + '<span class="n">' + list.length + ' 题</span></summary>';
      nos.forEach(function(no){
        h += '<a class="l" href="#l-' + no + '" onclick="goLesson(' + no + ');return false;">第 ' + no + ' 集 · ' + esc(LESSON[no] || '') + '</a>';
      });
      h += '</details>';
    });
    h += '</details>';
  });
  var side = document.getElementById('side'); if (side) side.innerHTML = h;
}
chips(); renderSide(); render();
</script>
</body></html>`;

const json = JSON.stringify(DATA);
const lj = JSON.stringify(LESSON);
const cj = JSON.stringify(CHAP);
const sg = JSON.stringify(STAGE);
const ts = JSON.stringify(TSTAGE);
const out = html.replace('__DATA__', () => json).replace('__LESSON__', () => lj)
  .replace('__CHAP__', () => cj).replace('__STAGE__', () => sg).replace('__TSTAGE__', () => ts);
fs.writeFileSync(OUT + '左神题单.html', out, 'utf8');
console.log('wrote 左神题单.html', (fs.statSync(OUT + '左神题单.html').size / 1024).toFixed(0), 'KB');
console.log('chapters', Object.keys(CHAP).length, 'lessons mapped', Object.keys(LESSON).length);
