#!/usr/bin/env node
/**
 * 生成题库首页（题库.html）里三个卡片的题数与描述。
 *
 * 数字全部从真实数据算出来，不再手写：
 *   蓝桥  —— jishi/蓝桥题单.html 里的题目行与分组
 *   C9    —— jishi/c9-data.json
 *   左神  —— jishi/zuo-data2.json
 *
 * 用法：node tools/build-bank-index.js [--check]
 *   --check 只比对不写文件，数字不一致时以非零退出码结束
 */

const fs = require('fs');
const path = require('path');

const ROOT = path.resolve(__dirname, '..');
const PAGE = path.join(ROOT, '题库.html');
const CHECK = process.argv.includes('--check');

const read = p => fs.readFileSync(p, 'utf8').replace(/^\uFEFF/, '');

function lanqiaoStats() {
  const h = read(path.join(ROOT, 'jishi/蓝桥题单.html'));
  return {
    count: (h.match(/<li id="p\d+"/g) || []).length,
    groups: (h.match(/<details class="grp"/g) || []).length
  };
}

function c9Stats() {
  const d = JSON.parse(read(path.join(ROOT, 'jishi/c9-data.json')));
  const schools = (d.schools || []).filter(s => s.grp !== 'other');
  const other = (d.schools || []).find(s => s.grp === 'other');
  return {
    count: d.probs.length,
    schools: schools.map(s => s.name),
    main: schools.reduce((a, s) => a + (s.count || 0), 0),
    extra: other ? other.count || 0 : 0
  };
}

function zuoStats() {
  const d = JSON.parse(read(path.join(ROOT, 'jishi/zuo-data2.json')));
  return {
    count: d.probs.length,
    topics: new Set(d.probs.map(p => p.cat)).size,
    stages: new Set(d.probs.map(p => p.stage)).size,
    lessons: d.totalLessons || 212
  };
}

function cards() {
  const lq = lanqiaoStats();
  const c9 = c9Stats();
  const zuo = zuoStats();

  return `<!-- banks:start 由 tools/build-bank-index.js 生成，勿手改 -->
<a class="card" href="jishi/蓝桥题单.html"><span class="t">蓝桥杯真题<span class="n">${lq.count} 题</span></span>
<div class="d">近五年 C++ <b>A/B 组</b>，按 <b>${lq.groups} 个课程分类</b>挂好，左侧可跳分类，带难度和年份。</div></a>

<a class="card" href="jishi/C9题单.html"><span class="t">复试上机 · 九校机试<span class="n">${c9.count} 题</span></span>
<div class="d">${c9.schools.join(' / ')} ${c9.schools.length} 校共 <b>${c9.main} 题</b>，另有 <b>${c9.extra} 题</b>高难题补充；可按 <b>学校、专题、难度</b> 筛，专题视图挂课程。</div></a>

<a class="card" href="jishi/左神题单.html"><span class="t">左神题单<span class="n">${zuo.count} 题</span></span>
<div class="d">按 <b>${zuo.stages} 个阶段 · ${zuo.topics} 个专题</b> 分组，覆盖 <b>${zuo.lessons} 集</b>课程；左侧目录按阶段展开，题上有 <b>原题 / 讲解</b> 两个入口。</div></a>
<!-- banks:end -->`;
}

function main() {
  const html = read(PAGE);
  const re = /<!-- banks:start[\s\S]*?<!-- banks:end -->/;
  if (!re.test(html)) {
    console.error('题库.html 里找不到 <!-- banks:start --> 标记');
    process.exit(1);
  }
  const next = html.replace(re, cards());
  const changed = next !== html;

  if (CHECK) {
    console.log(changed ? '题库页数字与数据不一致' : '题库页数字与数据一致');
    process.exit(changed ? 1 : 0);
  }
  if (changed) fs.writeFileSync(PAGE, next, 'utf8');
  const lq = lanqiaoStats(), c9 = c9Stats(), zuo = zuoStats();
  console.log(`题库页已更新：蓝桥 ${lq.count} 题 / C9 ${c9.count} 题 / 左神 ${zuo.count} 题 · ${zuo.stages} 阶段 ${zuo.topics} 专题`);
}

main();