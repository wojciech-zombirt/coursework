import pygame, sys, math

# -----------------------------
# CONFIG
# -----------------------------
W, H = 600, 600
FPS = 60

black = (0, 0, 0)
white = (255, 255, 255)

# cabinet projection params (from your slide idea)
k = 0.5
phi = math.radians(63.4)   # try 45 too
sinphi = math.sin(phi)
cosphi = math.cos(phi)

angle = math.radians(5)    # rotation step per key press


# -----------------------------
# 3D -> 2D PROJECTION (cabinet)
# -----------------------------
def project_point(p):
    x, y, z = p
    x2 = x - z * sinphi * k
    y2 = y - z * cosphi * k
    return x2, y2


def drawline3d(scr, winrect, a, b, w=2):
    ax, ay = project_point(a)
    bx, by = project_point(b)

    # convert to screen coords (centered)
    s1 = (winrect.centerx + ax, winrect.centery - ay)
    s2 = (winrect.centerx + bx, winrect.centery - by)

    pygame.draw.line(scr, black, s1, s2, w)


def drawfigure3d(scr, winrect, figure):
    even = figure[0::2]
    odd  = figure[1::2]
    for a, b in zip(even, odd):
        drawline3d(scr, winrect, a, b)


# -----------------------------
# ROTATIONS (around origin)
# -----------------------------
def rotx(fig, a):
    sa, ca = math.sin(a), math.cos(a)
    out = []
    for x, y, z in fig:
        out.append((x, y * ca - z * sa, y * sa + z * ca))
    return out


def roty(fig, a):
    sa, ca = math.sin(a), math.cos(a)
    out = []
    for x, y, z in fig:
        out.append((x * ca + z * sa, y, -x * sa + z * ca))
    return out


def rotz(fig, a):
    sa, ca = math.sin(a), math.cos(a)
    out = []
    for x, y, z in fig:
        out.append((x * ca - y * sa, x * sa + y * ca, z))
    return out


# -----------------------------
# SHAPES (as edges = point pairs)
# -----------------------------
def make_cube(s=120):
    P0 = (-s, -s, -s)
    P1 = (-s,  s, -s)
    P2 = ( s,  s, -s)
    P3 = ( s, -s, -s)
