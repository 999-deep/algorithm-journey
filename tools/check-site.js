#!/usr/bin/env node
/**
 * 全站一致性检查。改完东西跑一次，能过再提交。
 *
 * 检查项：
 *   1. 路线页计数自洽（每集/专题/阶段的题数文案与真实行数一致，C++ 链接文件存在）
 *   2. 题库页三个卡片的数字与真实数据一致
 *   3. 左神题单数据条数与路线页例题条数一致
 *   4. 每条题目指向的 md 笔记都存在
 *   5. 站内 1154 条外链 + 220 个页面的链接检查（tools/update-source-links.py --check）
 *
 * 用法：node tools/check-site.js
 */

const fs = require('fs');
const path = require('path');
const { spawnSync } = require('child_process');

const ROOT = path.resolve(__dirname, '..');
const read = p => fs.readFileSync(p, 'utf8').replace(/^\uFEFF/, '');
const pad = n => String(n).padStart(3, '0');

let failed = 0;
function ok(msg) { console.log('  ✓ ' + msg); }
function bad(msg) { failed++; console.log('  ✗ ' + msg); }

function run(label, cmd, args) {
  const r = spawnSync(cmd, args, { cwd: ROOT, encoding: 'utf8' });
  const out = (r.stdout || '') + (r.stderr || '');
  if (r.status === 0) ok(label);
  else { failed++; console.log('  ✗ ' + label); if (out.trim()) console.log(out.trim().split('\n').slice(0, 12).map(l => '      ' + l).join('\n')); }
  return r.status === 0;
}

// Windows 上叫 python，Linux/CI 上可能只有 python3
function pythonCmd() {
  for (const c of ['python', 'python3']) {
    if (spawnSync(c, ['--version'], { encoding: 'utf8' }).status === 0) return c;
  }
  return 'python';
}
const PY = pythonCmd();

console.log('全站一致性检查\n');

console.log('[1] 路线页');
run('计数与链接自洽', process.execPath, ['tools/sync-route.js']);

console.log('[2] 题库页');
run('三个题单的题数与数据一致', process.execPath, ['tools/build-bank-index.js', '--check']);

console.log('[3] 左神题单');
const routeHtml = read(path.join(ROOT, 'index.html'));
const routeRows = (routeHtml.match(/<li id="exercise-\d+-[^"]+">/g) || []).length;
const zuo = JSON.parse(read(path.join(ROOT, 'jishi/zuo-data2.json')));
if (zuo.probs.length === routeRows) ok(`题单 ${zuo.probs.length} 条 = 路线页 ${routeRows} 条`);
else bad(`题单 ${zuo.probs.length} 条 ≠ 路线页 ${routeRows} 条，先跑 npm run build:zuo:html`);

const missMd = zuo.probs.filter(p => !fs.existsSync(path.join(ROOT, 'md', 'class' + pad(p.lesson) + '.md')));
if (!missMd.length) ok('每条题目都能找到对应 md 笔记');
else bad(`${missMd.length} 条题目的 md 笔记不存在，例如第 ${missMd[0].lesson} 集`);

const noTopic = zuo.probs.filter(p => !p.topic || !p.stage);
if (!noTopic.length) ok('每个题目都归属到阶段与专题');
else bad(`${noTopic.length} 条题目缺少阶段/专题归属`);

console.log('[4] 站内链接');
run('外链与页面引用检查', PY, ['tools/update-source-links.py', '--check']);

console.log('[5] 笔记');
run('212 篇笔记与 md 渲染结果一致', process.execPath, ['tools/build-notes.js', '--check']);

console.log('[6] 原题链接');
run('路线页与 md 挂的是同一道题', process.execPath, ['tools/check-problem-links.js']);

console.log('');
if (failed) {
  console.log(`检查未通过：${failed} 项`);
  process.exit(1);
}
console.log('全部通过');