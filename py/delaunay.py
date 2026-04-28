#!/usr/bin/env python3
import sys
import time
import numpy as np
import matplotlib.pyplot as plt
from matplotlib.patches import Circle
from scipy.spatial import Delaunay

# Suppress matplotlib's default key bindings that conflict with ours
plt.rcParams.update({
    'keymap.quit':      [],
    'keymap.save':      [],
    'keymap.fullscreen':[],
    'keymap.pan':       [],
    'keymap.zoom':      [],
    'keymap.back':      [],
    'keymap.forward':   [],
    'keymap.home':      [],
})


def read_and_normalize(filename):
    pts = []
    with open(filename) as f:
        f.readline()  # header
        for line in f:
            parts = line.split()
            if len(parts) >= 3:
                pts.append((float(parts[1]), float(parts[2])))
    pts = np.array(pts)
    xmin, ymin = pts.min(axis=0)
    xmax, ymax = pts.max(axis=0)
    zoom = max(xmax - xmin, ymax - ymin)
    center = np.array([(xmax + xmin) / 2, (ymax + ymin) / 2])
    return (pts - center) * 1.9 / zoom


def circumcircle(p1, p2, p3):
    ax, ay = p1;  bx, by = p2;  cx, cy = p3
    D = 2 * (ax*(by - cy) + bx*(cy - ay) + cx*(ay - by))
    if abs(D) < 1e-12:
        return None, None
    ux = ((ax**2+ay**2)*(by-cy) + (bx**2+by**2)*(cy-ay) + (cx**2+cy**2)*(ay-by)) / D
    uy = ((ax**2+ay**2)*(cx-bx) + (bx**2+by**2)*(ax-cx) + (cx**2+cy**2)*(bx-ax)) / D
    return (ux, uy), np.hypot(ax - ux, ay - uy)


class Viewer:
    ZOOM  = 1.2
    PAN   = 0.08

    def __init__(self, pts, tri):
        self.pts   = pts    # None in draw mode
        self.tri   = tri
        self.draw_pts = []  # accumulates clicks in draw mode

        self.show_numbers = False
        self.show_circles = False
        self.scale = 1.0
        self.cx = self.cy = 0.0

        self.fig, self.ax = plt.subplots(figsize=(10, 8))
        self.fig.patch.set_facecolor('#111')
        self.ax.set_facecolor('#111')
        self.ax.axis('off')
        self.fig.canvas.manager.set_window_title('Mesher')

        self.fig.canvas.mpl_connect('key_press_event',    self.on_key)
        self.fig.canvas.mpl_connect('button_press_event', self.on_click)

        self.redraw()

    # ------------------------------------------------------------------
    def on_key(self, event):
        k = event.key
        if   k == ' ':     plt.close('all'); sys.exit(0)
        elif k == 'n':     self.show_numbers = not self.show_numbers
        elif k == 'c':     self.show_circles = not self.show_circles
        elif k == 'q':     self.scale *= self.ZOOM
        elif k == 'a':     self.scale /= self.ZOOM
        elif k == 'up':    self.cy += self.PAN / self.scale
        elif k == 'down':  self.cy -= self.PAN / self.scale
        elif k == 'left':  self.cx -= self.PAN / self.scale
        elif k == 'right': self.cx += self.PAN / self.scale
        self.redraw()

    def on_click(self, event):
        if event.button != 1 or event.inaxes != self.ax:
            return
        if self.pts is not None:   # file mode — ignore clicks
            return
        self.draw_pts.append([event.xdata, event.ydata])
        p = np.array(self.draw_pts)
        self.tri = Delaunay(p) if len(p) >= 3 else None
        self.pts = p
        self.redraw()

    # ------------------------------------------------------------------
    def redraw(self):
        ax = self.ax
        ax.clear()
        ax.set_facecolor('#111')
        ax.axis('off')

        hw = 1.0 / self.scale
        ax.set_xlim(self.cx - hw, self.cx + hw)
        ax.set_ylim(self.cy - hw, self.cy + hw)
        ax.set_aspect('equal')

        pts = self.pts
        if pts is not None and len(pts):
            if self.tri is not None:
                for s in self.tri.simplices:
                    xs = pts[s[[0,1,2,0]], 0]
                    ys = pts[s[[0,1,2,0]], 1]
                    ax.plot(xs, ys, color='#aaa', lw=0.8, alpha=0.85)

                    if self.show_circles:
                        c, r = circumcircle(pts[s[0]], pts[s[1]], pts[s[2]])
                        if c:
                            ax.add_patch(Circle(c, r, fill=False,
                                                edgecolor='white', alpha=0.25, lw=0.4))

            ax.scatter(pts[:, 0], pts[:, 1], color='#ffdd00', s=10, zorder=5)

            if self.show_numbers:
                dy = 0.015 / self.scale
                for i, (x, y) in enumerate(pts):
                    ax.text(x, y + dy, str(i + 1),
                            color='#ffdd00', fontsize=6, ha='center', va='bottom')

        ax.text(0.5, 0.01,
                "n: numbers   c: circumcircles   q/a: zoom   arrows: pan   space: quit",
                transform=ax.transAxes, color='#666', fontsize=8,
                ha='center', va='bottom', fontfamily='monospace')

        self.fig.canvas.draw_idle()


def main():
    if len(sys.argv) < 2:
        print("No input file — draw mode. Click to add points.")
        Viewer(None, None)
    else:
        t0 = time.perf_counter()
        pts = read_and_normalize(sys.argv[1])
        t1 = time.perf_counter()
        tri = Delaunay(pts)
        t2 = time.perf_counter()

        print("/-------------------------------------/")
        print(f"- total {len(pts)} points are inserted")
        print(f"- file read    : {t1-t0:.5f} sec.")
        print(f"- triangulation: {t2-t1:.5f} sec.")
        print("/-------------------------------------/")

        Viewer(pts, tri)

    plt.show()


if __name__ == '__main__':
    main()
