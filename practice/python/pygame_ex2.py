import pygame
import sys
import math

pygame.init()
W, H = 1000, 1000
scr = pygame.display.set_mode((W, H))
clock = pygame.time.Clock()
win = scr.get_rect()

BLACK, WHITE = (0,0,0), (255,255,255)

# ---------- PROJECTION ----------
def project(x, y, z):
    k = 0.7
    phi = math.radians(60)
    xp = x - z * math.sin(phi) * k
    yp = y - z * math.cos(phi) * k
    return (win.centerx + xp, win.centery - yp, z)

# ---------- SPACE WARP ----------
def warp(p, t):
    x, y, z = p

    # hidden 4th dimension (w)
    w = math.sin(t + x*0.01) + math.cos(t*0.7 + y*0.01)

    # impossible rotations
    x2 = x * math.cos(w*0.5) - z * math.sin(w*0.5)
    z2 = x * math.sin(w*0.5) + z * math.cos(w*0.5)

    y2 = y + math.sin(w + z*0.02) * 20

    return (x2, y2, z2)

# ---------- BUILD DENSE FIELD ----------
points = []
step = 35
size = 250

for x in range(-size, size, step):
    for y in range(-size, size, step):
        for z in range(-size, size, step):
            points.append((x, y, z))

# ---------- MAIN LOOP ----------
t = 0

while True:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            pygame.quit()
            sys.exit()

    scr.fill(WHITE)
    t += 0.02

    warped = [warp(p, t) for p in points]

    # draw nearest connections only (keeps it organic)
    for p in warped:
        x1, y1, z1 = project(*p)
        for q in warped:
            dx = p[0] - q[0]
            dy = p[1] - q[1]
            dz = p[2] - q[2]
            d = math.sqrt(dx*dx + dy*dy + dz*dz)

            if 25 < d < 45:
                x2, y2, z2 = project(*q)
                w = max(1, int(3 - (z1 + z2) / 300))
                pygame.draw.line(scr, BLACK, (x1,y1), (x2,y2), w)

    pygame.display.flip()
    clock.tick(60)
