"""Attach route links to explicit note headings after rendering Markdown."""

from collections import defaultdict
from html import unescape
import re

HEADING = re.compile(r'<h([2-6])\b([^>]*)>(.*?)</h\1>', re.DOTALL)
PROBLEM_ID = re.compile(r'\s+id="(problem-[a-z0-9_]+)"')
PROBLEM_ALIAS = re.compile(
    r'(?P<paragraph><p>)?<span id="(?P<id>problem-[a-z0-9_]+)"'
    r'(?: aria-hidden="true")?></span>(?(paragraph)</p>)'
)
DIFFERENCES_ID = 'java-与-c-的差异'


def add_guide_anchors(text, sections, page):
    aliases = defaultdict(dict)
    for code, (anchor, title) in sections.items():
        if not re.fullmatch(r'problem-[a-z0-9_]+', anchor):
            raise ValueError(f'{page}: invalid anchor for {code}: {anchor}')
        aliases[title][anchor] = None

    title_for_anchor = {}
    for title, anchors in aliases.items():
        for anchor in anchors:
            if anchor in title_for_anchor:
                raise ValueError(f'{page}: {anchor} is assigned to two headings')
            title_for_anchor[anchor] = title

    attached = set()
    text = PROBLEM_ALIAS.sub(lambda match: '' if match['id'] in title_for_anchor else match[0], text)

    def annotate(match):
        level, attributes, body = match.groups()
        title = unescape(re.sub(r'<[^>]*>', '', body)).strip()
        attributes = PROBLEM_ID.sub(lambda id_match: '' if id_match[1] in title_for_anchor else id_match[0], attributes)
        if title == 'Java 与 C++ 的差异' and f'href="#{DIFFERENCES_ID}"' in text:
            if not re.search(r'\bid=', attributes):
                attributes += f' id="{DIFFERENCES_ID}"'
        anchors = aliases.get(title, {})
        if attached.intersection(anchors):
            raise ValueError(f'{page}: ambiguous heading: {title}')
        attached.update(anchors)
        prefix = ''.join(f'<span id="{anchor}" aria-hidden="true"></span>' for anchor in anchors)
        return f'{prefix}<h{level}{attributes}>{body}</h{level}>'

    result = HEADING.sub(annotate, text)
    missing = set(title_for_anchor) - attached
    if missing:
        details = ', '.join(f'{a} ({title_for_anchor[a]})' for a in sorted(missing))
        raise ValueError(f'{page}: update the heading map in jishi/route-guides.json: {details}')
    ids = re.findall(r'<[a-zA-Z][^<>]*?\s+id="([^"]+)"', result)
    if any(ids.count(anchor) != 1 for anchor in attached):
        raise ValueError(f'{page}: duplicate problem anchor')
    return result


def check_route(text, sections):
    exercises = re.compile(r'<li id="exercise-(\d{3})-([^"<>]+)">(.*?)</li>', re.DOTALL)
    guide = re.compile(r'<a class="pl guide" href="([^"]+)">')
    expected = {(f'{int(lesson):03}', code): f'notes/class{int(lesson):03}.html#{anchor}'
                for lesson, files in sections.items() for code, (anchor, _) in files.items()}
    original_count = len(expected)
    for lesson, code, contents in exercises.findall(text):
        href = expected.pop((lesson, code), None)
        links = guide.findall(contents)
        if href is None or links != [href]:
            raise ValueError(f'index.html: exercise-{lesson}-{code}: expected {href}, found {links}')
    if expected:
        raise ValueError(f'index.html: missing exercises: {list(expected)[:10]}')
    return original_count
