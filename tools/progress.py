#!/usr/bin/env python3
"""Compare every object with the original programs, and print how much matches by source folder.

  tools/progress.py                      all programs (`ninja progress` builds first)
  tools/progress.py -v beta              one
  tools/progress.py --readme README.md   also write the table there (`ninja readme`)
  tools/progress.py --check              fail if a function that matched in config/<version>/matched.txt does not any more
  tools/progress.py --update             write those lists

The comparison is that of tools/match.py. The results are in build/<version>/report.json."""
import argparse
import collections
import json
import multiprocessing
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT), str(ROOT / "tools")]

import bootstrap  # noqa: E402
from match import Original  # noqa: E402

START, END = "<!-- progress: written by `ninja readme`, do not edit -->", "<!-- /progress -->"
BAR = 20
# As wide as the longest program, so that a narrow page does not break a line between an icon and its name
PROGRAM = "Program" + 6 * "&nbsp;"
ICONS = {"pc": "windows"}
PROFILES = {"final": "2471a3", "beta": "c0392b"}


def start(version):
    global original
    original = Original(version)


def compare(job):
    version, source, target = job
    results, wanted = original.compare(ROOT / bootstrap.object_path(version, source), target)
    return source, [(a, size, why) for _, a, size, why in results], wanted


def measure(version, jobs):
    """{source file: {address: (size, why not, or None; "missing" without source)}}. A function that several objects have counts once."""
    work = [(version, source, target) for source, target in bootstrap.sources(version).items()]
    found, done = {}, {}
    context = multiprocessing.get_context("spawn" if os.name == "nt" else "fork")
    start(version)  # once, before the processes divide
    with context.Pool(jobs) as pool:
        for source, results, wanted in pool.imap_unordered(compare, work, chunksize=8):
            answer = {a: (size, "missing") for a, size in wanted.items()}
            for address, size, why in results:
                if answer[address][1] == "missing" or why is None:
                    answer[address] = size, why
            found[source] = answer
    for source in sorted(found):  # two objects with one name: both are asked for the functions of either
        own = {}
        for address, (size, why) in found[source].items():
            before = done.get(address)
            if before is None or (found[before][address][1] is not None and why is None):
                if before is not None:
                    del found[before][address]
                done[address], own[address] = source, (size, why)
        found[source] = own
    return found


def percent(good, total):
    """Rounded down, so that 100% means all of it."""
    return f"{1000 * good // total / 10 if total else 0:.1f}%"


def totals(entries):
    entries = list(entries)
    good = [size for size, why in entries if why is None]
    return len(good), len(entries), sum(good), sum(size for size, _ in entries)


def icon(platform):
    return f'<img src="docs/icons/{ICONS[platform]}.svg" width="14" height="14" alt="Windows">'


def table(reports):
    """A line for each program in progress, and below it one for each program of which everything matches."""
    open_, complete = [], []
    for version, report in reports.items():
        build, program = version.split("/")
        name, platform, profile = program.split("_")
        config = bootstrap.load_config(version)
        good, count, code, size = totals(e for f in report.values() for e in f.values())
        row = [f"[`{build}`](versions/{build}/source)", config["date"].replace(" ", "&nbsp;", 2).replace(" ", "<br>"), config["description"],
               f"{icon(platform)}&nbsp;{name}",
               f'<img src="https://img.shields.io/badge/{profile}-{PROFILES[profile]}" height="16" alt="{profile}">']
        if good == count:
            complete.append(" | ".join(["", *row, f"{count:,}", ""]).strip())
        else:
            filled = BAR * code // size if size else 0
            open_.append(" | ".join(["", *row, f"`{'█' * filled}{'░' * (BAR - filled)}` **{percent(code, size)}**", f"{good:,} / {count:,}", ""]).strip())
    lines = []
    if open_:
        lines += ["### In progress", "", f"| Build | Date | Description | {PROGRAM} | Profile | Code matched | Functions |", "|---|---|---|---|---|---|--:|", *open_, ""]
    if complete:
        lines += ["### Builds", "", f"| Build | Date | Description | {PROGRAM} | Profile | Functions |", "|---|---|---|---|---|--:|", *complete]
    return "\n".join(lines).rstrip(), len(complete)


def update_readme(path, reports):
    text, complete = table(reports)
    readme = path.read_text(encoding="utf-8")
    before, rest = readme.split(START)
    before = re.sub(r"(badge/Programs_complete-)[^-]*-", rf"\g<1>{complete}%20of%20{len(reports)}-", before)
    path.write_text(before + START + "\n" + text + "\n" + END + rest.split(END, 1)[1], encoding="utf-8", newline="\n")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("-v", "--version")
    parser.add_argument("-j", "--jobs", type=int, default=max(1, (os.cpu_count() or 2) // 2))
    parser.add_argument("--readme", type=Path)
    parser.add_argument("--check", action="store_true")
    parser.add_argument("--update", action="store_true")
    args = parser.parse_args()
    chosen = [bootstrap.find(args.version)] if args.version else [
        v for v in bootstrap.versions() if all(p.exists() for p in bootstrap.originals(v, bootstrap.load_config(v)))]
    reports, lost = {}, 0
    for version in chosen:
        report = reports[version] = measure(version, args.jobs)
        folders, reasons = collections.defaultdict(list), collections.Counter()
        for source, functions in report.items():
            folders[source.split("/source/", 1)[1].split("/")[0]] += functions.values()
            reasons.update(re.sub(r" .*", "", why) for _, why in functions.values() if why)
        print(f"\n{version}")
        for folder, entries in sorted(folders.items(), key=lambda x: -len(x[1])):
            good, count, code, size = totals(entries)
            print(f"  {folder:<22} {good:>7,} / {count:>7,} functions  {percent(code, size):>6} of the code")
        good, count, code, size = totals(e for f in report.values() for e in f.values())
        print(f"  {'all':<22} {good:>7,} / {count:>7,} functions  {percent(code, size):>6} of the code")
        print("  not matching: " + ", ".join(f"{n:,} {why}" for why, n in reasons.most_common()))
        out = bootstrap.build_dir(version) / "report.json"
        out.write_text(json.dumps({s: {f"{a:#x}": [size, why] for a, (size, why) in sorted(f.items())} for s, f in sorted(report.items())}))
        matched = {f"{a:x}" for f in report.values() for a, (_, why) in f.items() if why is None}
        path = bootstrap.config_dir(version) / "matched.txt"
        if args.check and path.exists():
            worse = sorted(set(path.read_text().split()) - matched)
            lost += len(worse)
            print(f"  {len(worse)} functions matched before and do not now" + "".join(f"\n    0x{a}" for a in worse[:50]))
        if args.update:
            path.write_text("\n".join(sorted(matched)) + "\n")
    if args.readme:
        update_readme(args.readme, reports)
    return 1 if lost else 0


if __name__ == "__main__":
    sys.exit(main())
