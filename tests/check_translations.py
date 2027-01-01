#!/usr/bin/env python3
import os
import re
import shutil
import subprocess
import sys
import tempfile
import xml.etree.ElementTree as ET
from pathlib import Path


def messages(root):
    result = {}
    for context in root.findall('context'):
        context_name = context.findtext('name') or ''
        for message in context.findall('message'):
            source = message.findtext('source') or ''
            translation = message.find('translation')
            finished = translation is not None and translation.get('type') != 'unfinished' and bool((translation.text or '').strip())
            result[(context_name, source)] = (finished, (translation.text or '') if translation is not None else '')
    return result


def main():
    repo = Path(__file__).resolve().parents[1]
    lupdate = os.environ.get('LUPDATE') or shutil.which('lupdate') or shutil.which('lupdate-qt6')
    if not lupdate and Path('/usr/lib/qt6/bin/lupdate').exists():
        lupdate = '/usr/lib/qt6/bin/lupdate'
    if not lupdate:
        print('lupdate not found; set LUPDATE to the Qt 6 lupdate executable.', file=sys.stderr)
        return 2
    sources = sorted(
        str(path.relative_to(repo))
        for directory in ('src/editor', 'src/engine')
        for path in (repo / directory).rglob('*')
        if path.suffix in {'.cpp', '.ui'}
    )
    with tempfile.TemporaryDirectory(prefix='openrpgmaker-i18n-') as temporary:
        generated_path = Path(temporary) / 'generated.ts'
        subprocess.run([lupdate, *sources, '-ts', str(generated_path)], cwd=repo, check=True)
        generated = messages(ET.parse(generated_path).getroot())
    catalog_root = ET.parse(repo / 'data/translations/openrpgmaker2k3_fr.ts').getroot()
    catalog = messages(catalog_root)
    missing = sorted(set(generated) - set(catalog))
    extra = sorted(set(catalog) - set(generated))
    unfinished = sorted(key for key, (finished, _) in catalog.items() if not finished)
    errors = []
    for context, source in missing:
        errors.append(f'missing: {context}: {source!r}')
    for context, source in extra:
        errors.append(f'obsolete: {context}: {source!r}')
    for context, source in unfinished:
        errors.append(f'unfinished: {context}: {source!r}')
    for (context, source), (_, translation) in catalog.items():
        for pattern in (r'%\d+', r'%%', r'\$\([A-Z_]+\)'):
            if sorted(re.findall(pattern, source)) != sorted(re.findall(pattern, translation)):
                errors.append(f'placeholder mismatch: {context}: {source!r}')
        if re.search(r'<[^>]+>', source):
            if re.findall(r'</?[^>]+>', source) != re.findall(r'</?[^>]+>', translation):
                errors.append(f'HTML mismatch: {context}: {source!r}')
    if errors:
        print('\n'.join(errors[:100]), file=sys.stderr)
        if len(errors) > 100:
            print(f'... and {len(errors) - 100} more errors', file=sys.stderr)
        return 1
    contexts = len(catalog_root.findall('context'))
    print(f'Translation catalog OK: {len(catalog)} messages in {contexts} contexts.')
    return 0


if __name__ == '__main__':
    sys.exit(main())
