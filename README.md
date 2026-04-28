# Delaunay Triangulation

Course project from **CS 294-74: Mesh Generation and Geometry Processing** (UC Berkeley, Spring 2012).
Revived in 2025 for portfolio hygiene — the original code still runs, just needed build fixes for modern macOS.

## What it does

Builds a 2D Delaunay triangulation incrementally from a set of input points and renders it interactively with OpenGL (C++) or matplotlib (Python).

## Implementation (C++)

### Data structure — BBCK star graph

The triangulation is stored as an array of vertices, where each vertex holds a **circular ring** of its neighbors in counter-clockwise order. A triangle is identified by any three mutually adjacent vertices, not by a pointer or index. A **ghost vertex** (vertex 0) is placed at infinity so that convex hull edges are treated as ordinary interior edges — the same adjacency queries and predicates work everywhere without special-casing the boundary.

### Incremental insertion

Vertices are inserted one by one. For each new vertex `u`:

1. **Point location** (`CompareIt`) — picks a random edge `vw` from the existing triangulation and walks toward the enclosing triangle using the `Orient2D` (CCW) predicate, following the neighbor returned by `Adjacent(v, w)` at each step.

2. **Cavity excavation** (`DigCavity`) — recursively finds all triangles whose circumcircles contain `u` using the `InCircle` predicate, and collects the boundary vertices of the resulting cavity. Rather than explicitly calling `DeleteTriangle` and `AddTriangle`, the recursion simply accumulates the link vertices of `u` on a stack. The stack itself becomes the new ring for `u` in the BBCK structure.

3. **Ring update** — each vertex in `u`'s new link updates its own ring by replacing the arc between its two neighbors in that link with `u`. This is a localized splice into the circular list.

Supports **random insertion order** (`-random`) which shuffles the input before insertion — faster in practice for adversarial point distributions.

### Geometric predicates

`Orient2D` returns the signed area of a triangle (positive = CCW). `InCircle` evaluates a 4×4 determinant. Both use an epsilon threshold (`5e-16`) to snap near-zero results to zero, which handles most floating-point instability for inputs up to ~100k points. Degenerate cases (collinear points, duplicate vertices) are detected and skipped.

### Timing (original 2012 hardware — MacBook Air, Core i5)

| Input | Vertices | In-order | Random |
|-------|----------|----------|--------|
| dots.node | 100 | 0.0006 s | 0.00067 s |
| 633.node | 633 | 0.006 s | 0.005 s |
| ttimeu10000.node | 10,000 | 0.18 s | 0.009 s |
| ttimeg1000000.node | 1,000,000 | 763 s | 368 s |

The algorithm is roughly O(n) to O(n log n) in practice for uniform distributions. Performance degrades on clustered inputs with in-order insertion; random insertion mitigates this significantly.

## Structure

```
cpp/        C++ implementation (BBCK + incremental insertion)
py/         Python port (scipy.spatial.Delaunay + matplotlib)
inputs/     Sample point sets (.node format)
docs/       Original assignment and report
```

## Running

### Python

Requires [uv](https://docs.astral.sh/uv/).

```bash
cd py
uv run delaunay.py ../inputs/dots.node.txt
```

Draw mode — click to add points:

```bash
uv run delaunay.py
```

### C++ (tested on macOS)

```bash
cd cpp
make -f makefile.osx
./delaunay ../inputs/dots.node.txt [-random] [-step]
```

`-random` shuffles insertion order. `-step` inserts one vertex at a time; press `i` to advance.

## Controls

| Key | Action |
|-----|--------|
| `n` | Toggle vertex numbering |
| `c` | Toggle circumcircles |
| `q` / `a` | Zoom in / out |
| Arrow keys | Pan |
| `i` | Insert next vertex (step mode only) |
| Space | Quit |
