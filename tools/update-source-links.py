"""Restore problem anchors and point C++ links at the UTF-8 preview."""

from pathlib import Path
import sys
import json
import posixpath
import re
from urllib.parse import quote

sys.dont_write_bytecode = True
from route_note_guides import add_guide_anchors, check_route

ROOT = Path(__file__).resolve().parents[1]
SOURCE_LINK = re.compile(
    r'''(?P<opening><a\b[^<>]*?\bhref\s*=\s*)(?P<quote>["'])'''
    r'''(?P<path>(?:\./|\.\./)?cpp/class[0-9]{3}/[A-Za-z0-9_.-]+\.cpp)(?P=quote)''',
    re.IGNORECASE,
)


def rewrite(text, base, exists):
    viewer = posixpath.relpath('source.html', base)

    def preview(match):
        target = posixpath.normpath(posixpath.join(base, match['path']))
        if not target.startswith('cpp/') or not exists(target):
            return match[0]
        url = f"{viewer}?file={quote(target, safe='/')}"
        return f"{match['opening']}{match['quote']}{url}{match['quote']}"

    result = SOURCE_LINK.sub(preview, text)
    count = result.count(f'{viewer}?file=cpp/') - text.count(f'{viewer}?file=cpp/')
    return result, count


def update(page, sections, check):
    text = page.read_bytes().decode('utf-8')
    base = page.parent.relative_to(ROOT).as_posix()
    result, count = rewrite(text, base, lambda target: (ROOT / target).is_file())
    if check:
        for link in re.finditer(r'[?]file=(cpp/class[0-9]{3}/[A-Za-z0-9_.-]+\.cpp)', result):
            if not (ROOT / link[1]).is_file():
                raise ValueError(f'{page}: missing C++ file {link[1]}')
        for link in SOURCE_LINK.finditer(result):
            raise ValueError(f'{page}: C++ path has no preview: {link["path"]}')
    lesson = re.fullmatch(r'class(\d{3})\.html', page.name)
    if base == 'notes' and lesson:
        result = add_guide_anchors(result, sections.get(str(int(lesson[1])), {}), page.name)
    changed = result != text
    if changed:
        if check:
            raise ValueError(f'{page}: generated links are out of date')
        page.write_bytes(result.encode('utf-8'))
    return changed, count


def main() -> None:
    args = sys.argv[1:]
    sections = json.loads((ROOT / 'jishi/route-guides.json').read_text(encoding='utf-8'))['sections']
    if len(args) == 2 and args[0] == '--render-note' and re.fullmatch(r'\d{3}', args[1]):
        lesson = args[1]
        rendered = sys.stdin.buffer.read().decode('utf-8')
        page = f'class{lesson}.html'
        rendered, _ = rewrite(rendered, 'notes', lambda target: (ROOT / target).is_file())
        rendered = add_guide_anchors(rendered, sections.get(str(int(lesson)), {}), page)
        sys.stdout.buffer.write(rendered.encode('utf-8'))
        return
    check = '--check' in args
    names = [name for name in args if name != '--check']
    if names:
        pages = [Path(name).resolve(strict=True) for name in names]
        for page in pages:
            if not page.is_relative_to(ROOT) or page.suffix.lower() != '.html':
                raise ValueError(f'Expected an HTML file inside {ROOT}: {page}')
    else:
        pages = list(ROOT.glob('*.html'))
        for directory in ('notes', 'jishi'):
            pages.extend((ROOT / directory).glob('*.html'))
    changes = [update(page, sections, check) for page in pages]
    if check and not names:
        count = check_route((ROOT / 'index.html').read_text(encoding='utf-8'), sections)
        print(f'Checked {count} exercise links and {len(pages)} HTML pages.')
    else:
        print(f'Updated {sum(changed for changed, _ in changes)} pages and {sum(count for _, count in changes)} source links.')


if __name__ == '__main__':
    main()
