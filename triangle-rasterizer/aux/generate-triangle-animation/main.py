# pip install imageio pillow numpy
import numpy as np
from PIL import Image
import imageio.v2 as iio

WIDTH, HEIGHT = 1920, 1080
BG_COLOR  = (0, 0, 0)
TRI_COLOR = (255, 80, 180)
MARGIN_RATIO = 0.20
PIXELS_PER_FRAME = 2000          # sube/baja para más/menos frames
FRAME_MS = 10
OUT_FILE = "triangle_progress.gif"

def edge(ax, ay, bx, by, px, py):
    return (bx - ax) * (py - ay) - (by - ay) * (px - ax)

def triangle_vertices(w, h, margin_ratio=0.2):
    mx = int(round(w * margin_ratio))
    my = int(round(h * margin_ratio))
    A = (w // 2, my)
    B = (mx, h - my - 1)
    C = (w - mx - 1, h - my - 1)
    return A, B, C

def triangle_mask(w, h, A, B, C):
    yy, xx = np.mgrid[0:h, 0:w]
    ax, ay = A; bx, by = B; cx, cy = C
    area = edge(ax, ay, bx, by, cx, cy)
    s = 1 if area >= 0 else -1
    w0 = s * ((bx - ax) * (yy - ay) - (by - ay) * (xx - ax))
    w1 = s * ((cx - bx) * (yy - by) - (cy - by) * (xx - bx))
    w2 = s * ((ax - cx) * (yy - cy) - (ay - cy) * (xx - cx))
    return (w0 >= 0) & (w1 >= 0) & (w2 >= 0)

def main():
    canvas = np.zeros((HEIGHT, WIDTH, 3), dtype=np.uint8)
    canvas[:] = BG_COLOR

    A, B, C = triangle_vertices(WIDTH, HEIGHT, MARGIN_RATIO)
    mask = triangle_mask(WIDTH, HEIGHT, A, B, C)
    ys, xs = np.nonzero(mask)                # raster order

    with iio.get_writer(OUT_FILE, mode='I', duration=FRAME_MS/1000.0) as writer:
        writer.append_data(canvas)           # frame inicial: fondo negro

        color = np.array(TRI_COLOR, dtype=np.uint8)
        total = len(xs)
        for i in range(0, total, PIXELS_PER_FRAME):
            j = min(i + PIXELS_PER_FRAME, total)
            canvas[ys[i:j], xs[i:j]] = color
            writer.append_data(canvas)

    print(f"OK → {OUT_FILE}")

if __name__ == "__main__":
    main()
