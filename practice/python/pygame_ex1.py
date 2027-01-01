import pygame, sys, math

pygame.init()
scr = pygame.display.set_mode((900, 600))
white = (255,255,255)
black = (0,0,0)
scr.fill(white)
win = scr.get_rect()

def drawline(xa,ya,xb,yb):
    s1 = (win.centerx+xa, win.height-ya)
    s2 = (win.centerx+xb, win.height-yb)
    pygame.draw.aaline(scr, black, s1, s2)

def fern(x,y,angle,length,depth):
    if depth == 0 or length < 2:
        return
    x2 = x + length * math.cos(angle)
    y2 = y + length * math.sin(angle)
    drawline(x,y,x2,y2)

    fern(x2,y2,angle+0.04,length*0.99,depth-1)

    for a in (0.9,-0.9):
        fern(x2,y2,angle+a,length*0.25,depth-3)

fern(0,0,math.pi/2,160,120)
pygame.display.flip()

while True:
    for e in pygame.event.get():
        if e.type == pygame.QUIT:
            sys.exit()
