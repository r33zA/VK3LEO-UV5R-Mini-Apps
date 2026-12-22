#!/usr/bin/env python3
"""Read-only numeric coverage check; not a service-role or data-rights audit."""
import argparse
import csv
import hashlib
import io
import re
from collections import defaultdict
from decimal import Decimal, InvalidOperation
from pathlib import Path
from urllib.request import urlopen

URL = "https://davidmegginson.github.io/ourairports-data/airport-frequencies.csv"
ROOT = Path(__file__).resolve().parents[1]


def mhz(value):
    try:
        frequency = Decimal(value.strip())
        if frequency.is_finite() and frequency > 0:
            return frequency
    except InvalidOperation:
        pass
    return None


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--csv", type=Path, help="Use an already downloaded OurAirports frequency CSV")
    args = parser.parse_args()
    source = (ROOT / "vk-ham-ref/vk-ham-ref.c").read_text(encoding="utf-8")
    profiles = {}
    for name, body in re.findall(
        r"static const char \*const (y[a-z]{3})\[\] = \{(.*?)\n\};",
        source, re.S,
    ):
        profiles[name.upper()] = [
            (Decimal(freq), label)
            for freq, label in re.findall(r'"(\d{3}\.\d{3}) ([^"]+)"', body)
        ]
    if len(profiles) != 60 or any(not rows for rows in profiles.values()):
        parser.error("Expected 60 nonempty airport profiles; review parser against current source.")
    if args.csv:
        raw = args.csv.read_bytes()
    else:
        with urlopen(URL, timeout=30) as response:
            raw = response.read()
    reader = csv.DictReader(io.StringIO(raw.decode("utf-8-sig")))
    required = {"airport_ident", "frequency_mhz", "type", "description"}
    if not required.issubset(reader.fieldnames or []):
        parser.error("CSV is missing expected OurAirports fields.")
    index = defaultdict(set)
    for row in reader:
        ident = row["airport_ident"].strip().upper()
        if ident not in profiles:
            continue
        value = mhz(row["frequency_mhz"])
        if value is not None:
            index[ident, value].add((row["type"], row["description"]))
    total = matches = full = 0
    print("Source:", args.csv or URL)
    print("CSV SHA256:", hashlib.sha256(raw).hexdigest())
    for ident, rows in sorted(profiles.items()):
        count = sum((ident, f) in index for f, _ in rows)
        total += len(rows)
        matches += count
        full += count == len(rows)
        print(f"{ident}: {count}/{len(rows)} numeric matches")
        for f, label in rows:
            records = index.get((ident, f))
            if not records:
                print(f"  MISSING {f:.3f} {label}")
            else:
                types = "; ".join(f"{t}: {d}" for t, d in sorted(records))
                print(f"  MATCH   {f:.3f} {label} -> {types}")
    print(f"TOTAL: {matches}/{total} rows; {full}/{len(profiles)} complete numeric profiles")
    print("Numeric matches only; validate service labels, dates and provenance separately.")


if __name__ == "__main__":
    main()
