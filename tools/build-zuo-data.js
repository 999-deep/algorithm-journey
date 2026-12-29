#!/usr/bin/env node
/**
 * 用「index.html」作为课程与例题的唯一数据源，重建左神题单。
 *
 * 为什么以路线页为准：
 *   路线页是站内已发布的口径——集号、题名、平台题号、专题归属都在里面，
 *   而且同一道题的多个 C++ 版本合并在同一行（159 集是 7 道例题，不是 14 行）。
 *
 * 人工整理过的元数据（难度来源、题面 desc）从 jishi/zuo-probs-curated.json 里按
 * 「集号 + 题目代号」回填，不会因为重建而丢失。
 *
 * 用法：
 *   node tools/build-zuo-data.js --dry
 *   node tools/build-zuo-data.js
 */

const fs = require('fs');
const path = require('path');

const ROOT = path.resolve(__dirname, '..');
const ROUTE = path.join(ROOT, 'index.html');
const JISHI = path.join(ROOT, 'jishi');
const CURATED = path.join(JISHI, 'zuo-probs-curated.json');
const DRY = process.argv.includes('--dry');

const TOTAL_LESSONS = 212;
const TAGS = ['入门', '必备', '挺难'];
const readUtf8 = p => fs.readFileSync(p, 'utf8').replace(/^\uFEFF/, '');
const pad = n => String(n).padStart(3, '0');
const groupKey = code => code.replace(/(_?)(\d+)$/, '') || code;

function parseRoute(html) {
  const lessons = [];   // { no, tag, name, stage, topic }
  const problems = [];  // { lesson, code, title, plat, link }

  const stagePos = [...html.matchAll(/<details class="st" id="s(\d+)">/g)].map(m => m.index);
  for (let i = 0; i < stagePos.length; i++) {
    const seg = html.slice(stagePos[i], i + 1 < stagePos.length ? stagePos[i + 1] : html.length);
    const stage = (seg.match(/<span class="stt">([^<]*)<\/span>/) || [])[1] || '未分阶段';

    const topicPos = [...seg.matchAll(/<details class="tp" id="[^"]+">/g)].map(m => m.index);
    for (let j = 0; j < topicPos.length; j++) {
      const tseg = seg.slice(topicPos[j], j + 1 < topicPos.length ? topicPos[j + 1] : seg.length);
      const topic = (tseg.match(/<span class="tn">([^<]*)<\/span>/) || [])[1] || '未分专题';

      const lesRe = /<details class="les" id="l(\d{3})"[^>]*>([\s\S]*?)<\/details>/g;
      let lm;
      while ((lm = lesRe.exec(tseg))) {
        const no = parseInt(lm[1], 10);
        const body = lm[2];
        const lt = (body.match(/<span class="lt">([^<]*)<\/span>/) || [])[1] || '';
        const tag = (lt.match(/^【(.+?)】/) || [])[1] || '必备';
        const name = lt.replace(/^【.+?】/, '').trim();
        lessons.push({ no, tag, name, stage, topic });

        for (const r of body.matchAll(/<li id="exercise-\d+-([^"]+)">([\s\S]*?)<\/li>/g)) {
          problems.push({
            lesson: no,
            code: r[1],
            title: (r[2].match(/<span class="pn2">([^<]*)<\/span>/) || [])[1] || r[1],
            plat: (r[2].match(/<span class="pm">([^<]*)<\/span>/) || [])[1] || '',
            link: (r[2].match(/<a class="pl" href="([^"]+)"/) || [])[1] || ''
          });
        }
      }
    }
  }
  return { lessons, problems };
}

const levelOf = tag => (tag === '挺难' ? '困难' : tag === '入门' ? '简单' : '中等');

function main() {
  const html = readUtf8(ROUTE);
  const { lessons, problems } = parseRoute(html);
  const byNo = new Map(lessons.map(l => [l.no, l]));

  const curated = JSON.parse(readUtf8(CURATED)).probs;
  // 集号+题目代号 -> 人工元数据（desc / 真实难度）
  const meta = new Map();
  for (const c of curated) {
    const k = c.lesson + '|' + groupKey(c.code);
    const prev = meta.get(k);
    if (!prev) { meta.set(k, c); continue; }
    // 同组里优先保留带题面描述的那条
    if (!prev.desc && c.desc) meta.set(k, c);
  }

  const out = problems.map(p => {
    const les = byNo.get(p.lesson);
    const m = meta.get(p.lesson + '|' + groupKey(p.code));
    const tag = les ? les.tag : '必备';
    return {
      lesson: p.lesson,
      stage: les ? les.stage : '',
      topic: les ? les.topic : '',
      tag,
      cat: les ? les.topic : '',
      code: p.code,
      title: p.title,
      plat: p.plat,
      link: p.link,
      search: m ? m.search || '' : '',
      md: '../md/class' + pad(p.lesson) + '.md',
      lessonName: les ? les.name : '',
      level: m ? m.level : levelOf(tag),
      levelSrc: m ? m.levelSrc : '估',
      desc: m ? m.desc || '' : ''
    };
  });

  const lessonSet = new Set(out.map(p => p.lesson));
  const empty = [];
  for (let i = 1; i <= TOTAL_LESSONS; i++) if (!lessonSet.has(i)) empty.push(i);
  const topics = [...new Set(out.map(p => p.topic))];

  console.log('课程:', lessons.length, '| 专题:', topics.length,
    '| 阶段:', new Set(lessons.map(l => l.stage)).size);
  console.log('题目:', out.length, '| 有题集:', lessonSet.size, '/', TOTAL_LESSONS);
  if (empty.length) console.log('无例题的集:', empty.join(','));

  if (DRY) {
    const lv = {};
    out.forEach(p => { lv[p.level] = (lv[p.level] || 0) + 1; });
    console.log('难度分布:', JSON.stringify(lv));
    console.log('样例:', JSON.stringify(out[0]));
    return;
  }

  const data = {
    probs: out,
    topics: topics,
    tags: TAGS,
    totalLessons: TOTAL_LESSONS
  };
  fs.writeFileSync(path.join(JISHI, 'zuo-data.json'), JSON.stringify(data), 'utf8');
  fs.writeFileSync(path.join(JISHI, 'zuo-data2.json'), JSON.stringify(data, null, 1), 'utf8');
  console.log('已写入 jishi/zuo-data.json 与 jishi/zuo-data2.json');
}

main();