#!/usr/bin/env python3
"""Convert two OBJ meshes to compact C triangle arrays for the N64 viewer."""
from __future__ import annotations
import math
import sys
from pathlib import Path

def load_obj(path: Path):
    positions=[]
    normals=[]
    triangles=[]
    for line_no, raw in enumerate(path.read_text(encoding="utf-8").splitlines(),1):
        s=raw.strip()
        if not s or s.startswith("#"):
            continue
        p=s.split()
        if p[0]=="v":
            positions.append(tuple(float(x) for x in p[1:4]))
        elif p[0]=="vn":
            normals.append(tuple(float(x) for x in p[1:4]))
        elif p[0]=="f":
            face=[]
            for token in p[1:]:
                bits=token.split("/")
                vi=int(bits[0]); vi=vi-1 if vi>0 else len(positions)+vi
                ni=None
                if len(bits)>2 and bits[2]:
                    ni=int(bits[2]); ni=ni-1 if ni>0 else len(normals)+ni
                if vi<0 or vi>=len(positions) or (ni is not None and (ni<0 or ni>=len(normals))):
                    raise ValueError(f"{path}:{line_no}: face index out of range")
                face.append((vi,ni))
            for i in range(1,len(face)-1):
                triangles.append((face[0],face[i],face[i+1]))
    if not positions or not triangles:
        raise ValueError(f"{path}: missing vertices or faces")
    mins=[min(v[k] for v in positions) for k in range(3)]
    maxs=[max(v[k] for v in positions) for k in range(3)]
    center=[(mins[k]+maxs[k])*0.5 for k in range(3)]
    extent=max(maxs[k]-mins[k] for k in range(3))
    if extent <= 1e-8:
        raise ValueError(f"{path}: degenerate bounds")
    scale=2.2/extent
    positions=[tuple((v[k]-center[k])*scale for k in range(3)) for v in positions]
    out=[]
    for tri in triangles:
        pts=[positions[v[0]] for v in tri]
        ax,ay,az=[pts[1][k]-pts[0][k] for k in range(3)]
        bx,by,bz=[pts[2][k]-pts[0][k] for k in range(3)]
        face_n=(ay*bz-az*by, az*bx-ax*bz, ax*by-ay*bx)
        length=math.sqrt(sum(x*x for x in face_n)) or 1.0
        face_n=tuple(x/length for x in face_n)
        for vi,ni in tri:
            n=normals[ni] if ni is not None and normals else face_n
            nl=math.sqrt(sum(x*x for x in n)) or 1.0
            n=tuple(x/nl for x in n)
            out.append((*positions[vi],*n))
    return out, len(positions), len(triangles)

def emit(name, vertices):
    def cfloat(x):
        value=f"{x:.7g}"
        if "." not in value and "e" not in value.lower():
            value += ".0"
        return value + "f"
    rows=",\n".join("    {"+", ".join(cfloat(x) for x in row)+"}" for row in vertices)
    return f"static const MeshVertex {name}[] = {{\n{rows}\n}};\nstatic const unsigned int {name}_count = sizeof({name}) / sizeof({name}[0]);\n"

def main():
    if len(sys.argv)!=4:
        raise SystemExit("usage: obj_to_header.py model1.obj model2.obj output.h")
    m1,v1,f1=load_obj(Path(sys.argv[1]))
    m2,v2,f2=load_obj(Path(sys.argv[2]))
    out='''/* Generated from the normalized OBJ assets. Do not edit by hand. */
typedef struct { float x,y,z,nx,ny,nz; } MeshVertex;
'''
    out+=emit("model1",m1)+"\n"+emit("model2",m2)
    Path(sys.argv[3]).parent.mkdir(parents=True,exist_ok=True)
    Path(sys.argv[3]).write_text(out,encoding="utf-8")
    print(f"model1: {v1} source vertices, {f1} triangles")
    print(f"model2: {v2} source vertices, {f2} triangles")
if __name__=="__main__":
    main()
