#!/usr/bin/env node
/**
 * 原题链接交叉校验：路线.html 每题挂的「原题」，与 md 文件表 / 该题小节里写的链接是否指同一道题。
 *
 * 背景：路线页和 md 是两份人工维护的文稿，同一个题可以挂不同平台的入口
 * （洛谷 P2704 和牛客上同一题、POJ 3417 和 vjudge 的 POJ-3417）。
 * 所以先把链接归一成「平台 + 题目号」，能认出来的等价写法直接算一致。
 *
 * 判定：
 *   一致          归一后相同
 *   不同平台      两边都是评测站，但平台或题号不同 —— 需要人判断，只提示不报错
 *   资料页对题目  一边是评测站、另一边是文档站 —— 这是错挂，报错
 *   未覆盖        md 里那道题附近没有链接（多为早期课程），只统计
 *
 * 用法：node tools/check-problem-links.js
 */

const fs = require('fs');
const path = require('path');

const ROOT = path.resolve(__dirname, '..');
const read = p => fs.readFileSync(p, 'utf8').replace(/^\uFEFF/, '');
const pad = n => String(n).padStart(3, '0');

// ---------- 链接归一 ----------
function problemKey(url) {
  if (!url) return null;
  const u = url.trim().replace(/[.,，。]$/, '');
  let m;

  // 牛客：acm/problem、practice、exam/test?pid= 三种写法共用同一个 id
  if ((m = u.match(/nowcoder\.com\/(?:acm\/problem|practice)\/([0-9a-f]{8,})/i))) return 'nowcoder:' + m[1];
  if ((m = u.match(/nowcoder\.com\/[^?\s]*\?[^#\s]*pid=(\d+)/i))) return 'nowcoder:' + m[1];
  if ((m = u.match(/nowcoder\.com\/acm\/contest\/(\d+)/i))) return 'nowcoder-contest:' + m[1];

  if ((m = u.match(/leetcode\.(?:cn|com)\/problems\/([a-z0-9-]+)/i))) return 'leetcode:' + m[1].toLowerCase();

  // 洛谷：CF438D 就是 Codeforces 438D，AT_abc318_g 就是 AtCoder abc318_g
  if ((m = u.match(/luogu\.com\.cn\/problem\/([A-Za-z0-9_]+)/i))) {
    const code = m[1].toUpperCase();
    const cf = code.match(/^CF(\d+)([A-Z]\d?)$/);
    if (cf) return 'cf:' + cf[1] + cf[2];
    const at = code.match(/^AT_([A-Za-z0-9]+)_([A-Za-z0-9]+)$/);
    if (at) return 'atcoder:' + at[1].toLowerCase() + '_' + at[2].toLowerCase();
    return 'luogu:' + code;
  }

  if ((m = u.match(/codeforces\.com\/(?:problemset\/problem|contest)\/(\d+)\/(?:problem\/)?([A-Z]\d?)/i))) return 'cf:' + m[1] + m[2].toUpperCase();
  if ((m = u.match(/atcoder\.jp\/contests\/([a-z0-9]+)\/tasks\/([a-z0-9_]+)/i))) {
    // task id 自带比赛前缀（abc318_g），不能重复拼
    const contest = m[1].toLowerCase();
    const task = m[2].toLowerCase().replace(new RegExp('^' + contest + '_'), '');
    return 'atcoder:' + contest + '_' + task;
  }
  if ((m = u.match(/vjudge\.net\/problem\/POJ-(\d+)/i))) return 'poj:' + m[1];
  if ((m = u.match(/vjudge\.net\/problem\/([A-Za-z0-9_-]+)/i))) return 'vjudge:' + m[1].toLowerCase();
  if ((m = u.match(/poj\.org\/problem\?id=(\d+)/i))) return 'poj:' + m[1];
  if ((m = u.match(/hdu\.edu\.cn\/showproblem\.php\?pid=(\d+)/i))) return 'hdu:' + m[1];
  if ((m = u.match(/loj\.ac\/p\/(\d+)/i))) return 'loj:' + m[1];

  return 'url:' + u.toLowerCase().replace(/^http:/, 'https:').replace(/^https:\/\/www\./, 'https://').replace(/\/+$/, '');
}

const JUDGE = /^(nowcoder|nowcoder-contest|leetcode|luogu|cf|atcoder|poj|hdu|loj|vjudge):/;
const isJudge = key => !!key && JUDGE.test(key);

// ---------- 路线页 ----------
const route = read(path.join(ROOT, '路线.html'));
const LI = /<li id="exercise-(\d{3})-([^"]+)">([\s\S]*?)<\/li>/g;
const items = [];
let m;
while ((m = LI.exec(route))) {
  const body = m[3];
  items.push({
    lesson: +m[1],
    code: m[2],
    title: (body.match(/<span class="pn2">([\s\S]*?)<\/span>/) || [])[1] || '',
    plat: (body.match(/<span class="pm">([\s\S]*?)<\/span>/) || [])[1] || '',
    href: (body.match(/<a class="pl" href="([^"]+)"/) || [])[1] || '',
  });
}

// ---------- md：文件表 + 按 CodeNN 收链接 ----------
const md = new Map();
for (const f of fs.readdirSync(path.join(ROOT, 'md')).sort()) {
  if (!/^class\d{3}\.md$/.test(f)) continue;
  const no = parseInt(f.slice(5, 8), 10);
  const text = read(path.join(ROOT, 'md', f));
  const table = new Map();
  const byCode = new Map();
  const urlRe = /\((https?:\/\/[^)\s]+)\)/g;

  let lastUrl = '';
  for (const line of text.split('\n')) {
    if (!/^\s*\|/.test(line)) continue;
    const fileM = line.match(/\[([^\]]+\.cpp)\]\(([^)]+)\)/);
    if (!fileM) continue;
    const code = path.basename(fileM[1], '.cpp');
    const cells = line.trim().replace(/^\||\|$/g, '').split('|');
    const linkM = (cells[1] || '').match(/\((https?:\/\/[^)\s]+)\)/);
    if (linkM) lastUrl = linkM[1];
    const url = linkM ? linkM[1] : (/同上/.test(cells[1] || '') ? lastUrl : '');
    if (url) table.set(code, url);
  }

  let cur = null;
  for (const line of text.split('\n')) {
    const h = line.match(/^#{2,4}\s+(.*)$/);
    if (h) {
      const c = h[1].match(/Code\s*(\d+)/i);
      cur = c ? 'Code' + c[1] : null;
    }
    if (!cur) continue;
    urlRe.lastIndex = 0;
    let mm;
    while ((mm = urlRe.exec(line))) {
      if (!byCode.has(cur)) byCode.set(cur, new Set());
      byCode.get(cur).add(mm[1]);
    }
  }

  // 早期课程的 md 常常通篇只挂一个评测链接，这时候用它兜底是安全的；
  // 挂多个就说明是不同题的入口，不做猜测。
  const judgeKeys = new Set();
  let um;
  const anyUrl = /\((https?:\/\/[^)\s]+)\)/g;
  while ((um = anyUrl.exec(text))) {
    const k = problemKey(um[1]);
    if (isJudge(k)) judgeKeys.add(k);
  }
  const sole = judgeKeys.size === 1 ? [...judgeKeys][0] : null;

  md.set(no, { table, byCode, sole, allKeys: judgeKeys });
}

// ---------- 比对 ----------
const ok = [];
const otherPlatform = [];
const docVsJudge = [];
const uncovered = [];
const noRouteLink = [];

for (const it of items) {
  if (!it.href) { noRouteLink.push(it); continue; }
  const info = md.get(it.lesson);
  if (!info) { uncovered.push({ ...it, why: '整集 md 未解析' }); continue; }

  const exact = info.table.get(it.code);
  let mdUrl = exact || '';
  let source = '文件表';
  if (!mdUrl) {
    const prefix = (it.code.match(/^Code\d+/i) || [''])[0];
    const set = prefix ? info.byCode.get(prefix) : null;
    if (set && set.size) { mdUrl = [...set].join(' | '); source = '小节'; }
  }
  if (!mdUrl && info.sole) { mdUrl = info.sole; source = '整篇唯一链接'; }
  if (!mdUrl) { uncovered.push({ ...it, why: 'md 无链接' }); continue; }

  const a = problemKey(it.href);
  const candidates = source === '整篇唯一链接' ? [mdUrl] : mdUrl.split(' | ').map(problemKey).filter(Boolean);
  if (candidates.includes(a)) { ok.push(it); continue; }

  const b = candidates[0];
  if (isJudge(a) !== isJudge(b)) docVsJudge.push({ ...it, mdUrl, source, a, b });
  else otherPlatform.push({ ...it, mdUrl, source, a, b });
}

// 早期课程没有文件表，逐题挂不上，就按「整集包含」核对：
// 路线页这一集挂出去的链接，md 整篇里应当出现过（允许换平台入口，但至少要有同一道题）。
const lessonMiss = new Map();
const stillUncovered = [];
for (const u of uncovered) {
  const keys = md.get(u.lesson) && md.get(u.lesson).allKeys;
  if (!keys || !keys.size) { stillUncovered.push(u); continue; }   // md 本来就没有链接，没法核
  if (keys.has(problemKey(u.href))) { ok.push(u); continue; }        // 整集里出现过，算一致
  if (!lessonMiss.has(u.lesson)) lessonMiss.set(u.lesson, []);
  lessonMiss.get(u.lesson).push(u);
}

// ---------- 输出 ----------
console.log('原题链接比对');
console.log(`  一致 ${ok.length} 题`);
if (otherPlatform.length) {
  console.log(`\n  两边都是评测站但平台/题号不同 ${otherPlatform.length} 处（人工判断，哪个入口更合适）：`);
  for (const d of otherPlatform) {
    console.log(`    ${pad(d.lesson)} ${d.code}  「${d.title}」`);
    console.log(`        路线 ${d.a}  ← ${d.href}`);
    console.log(`        md   ${d.b}  ← ${d.mdUrl.slice(0, 100)}`);
  }
}
if (docVsJudge.length) {
  console.log(`\n  资料页与评测站混挂 ${docVsJudge.length} 处（这是错挂）：`);
  for (const d of docVsJudge) {
    console.log(`    ${pad(d.lesson)} ${d.code}  「${d.title}」`);
    console.log(`        路线 ${d.href}`);
    console.log(`        md   ${d.mdUrl.slice(0, 100)}`);
  }
}
if (noRouteLink.length) console.log(`\n  路线页没有「原题」入口 ${noRouteLink.length} 题`);
if (lessonMiss.size) {
  let count = 0;
  for (const arr of lessonMiss.values()) count += arr.length;
  console.log(`\n  整集核对里对不上 ${count} 题（路线挂了，md 整篇没出现同一道题）：`);
  for (const [no, arr] of [...lessonMiss].sort((a, b) => a[0] - b[0])) {
    for (const d of arr) console.log(`    ${pad(no)} ${d.code}  「${d.title}」  ${d.href}`);
  }
}
if (stillUncovered.length) console.log(`  md 里没有可比的链接，跳过 ${stillUncovered.length} 题`);

if (docVsJudge.length) {
  console.log('\n结论：有资料页/评测站混挂，请先修。');
  process.exitCode = 1;
} else {
  console.log('\n结论：没有错挂。');
}