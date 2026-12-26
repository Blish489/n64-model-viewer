#!/usr/bin/env python3
"""Normalize Prisma3D OBJ exports for the N64 model viewer.

Usage:
  python3 tools/prepare_obj.py input.obj models/model1.obj
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

DECIMAL_COMMA = re.compile(r"(?<=\d),(?=\d)")

def prepare(source: Path, destination: Path) -> tuple[int, int]:
    vertices = 0
    faces = 0
    output: list[str] = []

    for line_number, raw in enumerate(source.read_text(encoding="utf-8-sig").splitlines(), 1):
        stripped = raw.strip()
        if not stripped or stripped.startswith("#"):
            if stripped.startswith("#"):
                output.append(raw)
            continue

        fields = stripped.split()
        kind = fields[0]

        # Materials are intentionally omitted: the viewer applies one flat gray material.
        if kind in {"mtllib", "usemtl", "s"}:
            continue

        if kind in {"v", "vn", "vt"}:
            fields = [kind] + [DECIMAL_COMMA.sub(".", value) for value in fields[1:]]
            if kind == "v":
                if len(fields) < 4:
                    raise ValueError(f"{source}:{line_number}: malformed vertex")
                vertices += 1
        elif kind == "f":
            if len(fields) < 4:
                raise ValueError(f"{source}:{line_number}: face has fewer than 3 vertices")
            faces += 1

        output.append(" ".join(fields))

    if not vertices or not faces:
        raise ValueError(f"{source}: no usable geometry (vertices={vertices}, faces={faces})")

    destination.parent.mkdir(parents=True, exist_ok=True)
    destination.write_text("\n".join(output) + "\n", encoding="utf-8")
    return vertices, faces

def main() -> int:
    if len(sys.argv) != 3:
        print("Usage: prepare_obj.py INPUT.obj OUTPUT.obj", file=sys.stderr)
        return 2
    source, destination = map(Path, sys.argv[1:])
    try:
        vertices, faces = prepare(source, destination)
    except (OSError, ValueError) as error:
        print(f"ERROR: {error}", file=sys.stderr)
        return 1
    print(f"Prepared {destination}: {vertices} vertices, {faces} faces")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
