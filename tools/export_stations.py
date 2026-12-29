#!/usr/bin/env python3
"""Write stations/stations.csv from the station lists in NOVAATS/Presets.cpp.

Receivers download that file with Settings -> Stations -> Update lists, so run
this script and commit the result whenever Presets.cpp changes.
"""
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
HEADER = "# NOVAATS station lists 1"


def main():
    source = (ROOT / "NOVAATS" / "Presets.cpp").read_text()
    regions = re.findall(r'\{ "([^"]+)",\s+"[A-Z]+",', (ROOT / "NOVAATS" / "Region.cpp").read_text())
    region_ids = {name: int(value) for name, value in re.findall(r"#define (RG_\w+) (\d+)", source)}

    lists = {}
    for name, body in re.findall(r"static const PresetStation (\w+)\[\] =\s*\{(.*?)\n\};", source, re.S):
        stations = []
        for unit, value, mode, label in re.findall(r'\{\s*(FMHZ|AMHZ)\(([\d.]+)\),\s*(\w+),\s*"([^"]*)"\s*\}', body):
            hertz = round(float(value) * 1_000_000) if unit == "FMHZ" else int(float(value) * 1000)
            if "," in label or len(label) > 9:
                sys.exit(f"Station name not usable: {label!r}")
            stations.append((hertz, mode, label))
        if len(stations) != body.count("{"):
            sys.exit(f"Could not read every station of {name}")
        lists[name] = stations

    table = re.search(r"const PresetCity presetCities\[\] =\s*\{(.*?)\n\};", source, re.S).group(1)
    lines = [HEADER, "# C,<city>,<region>  then  S,<Hz>,<FM|AM|LSB|USB>,<name>"]
    cities = 0
    for city, region, array in re.findall(r'\{ "([^"]+)",\s*(RG_\w+),\s*(\w+),', table):
        lines.append(f"C,{city},{regions[region_ids[region]]}")
        lines += [f"S,{hertz},{mode},{label}" for hertz, mode, label in lists[array]]
        cities += 1
    if cities != table.count("{"):
        sys.exit("Could not read every city")

    out = ROOT / "stations" / "stations.csv"
    out.write_text("\n".join(lines) + "\n")
    print(f"{out.relative_to(ROOT)}: {cities} cities, {sum(len(v) for v in lists.values())} stations")


if __name__ == "__main__":
    main()
