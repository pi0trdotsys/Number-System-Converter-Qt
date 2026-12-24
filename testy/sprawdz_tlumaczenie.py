"""Sprawdza angielskie napisy po lupdate: komplet, te same parametry i nic poza tr()."""

import re
import sys
import xml.etree.ElementTree as ET
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
POLISH = "ąćęłńóśźżĄĆĘŁŃÓŚŹŻ"
errors = []

for message in ET.parse(ROOT / "tlumaczenia" / "konwerter_en.ts").iter("message"):
    source, translation = message.findtext("source"), message.find("translation")
    text = translation.text or ""
    if translation.get("type"):  # unfinished, vanished albo obsolete
        errors.append(f"{translation.get('type')}: {source}")
    elif not text.strip():
        errors.append(f"puste: {source}")
    elif sorted(re.findall(r"%\d", source)) != sorted(re.findall(r"%\d", text)):
        errors.append(f"inne parametry: {source}")
    elif re.search(f"[{POLISH}]", text):
        errors.append(f"polskie litery po angielsku: {text}")

for name in ("main.cpp", "konwerter.cpp", "studio.cpp"):
    code = re.sub(r"//.*", "", (ROOT / name).read_text(encoding="utf-8"))
    for literal in re.findall(r'(?<!tr\()"([^"\n]*)"', re.sub(r'tr\("[^"\n]*"\)', "", code)):
        if re.search(f"[{POLISH}]", literal):
            errors.append(f"napis poza tr() w {name}: {literal}")

print("\n".join(errors) or "OK")
sys.exit(bool(errors))
