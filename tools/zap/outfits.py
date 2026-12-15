"""Generate original 16x32 overworld frames in GBA 4bpp tile order."""
from pathlib import Path

def frame(girl, sport, index):
    run, i = divmod(index, 9)
    face = i if i < 3 else (i-3)//2
    step = 0 if i < 3 else (1 if i%2 else -1)
    side, back = face == 2, face == 1
    grid = [[0]*16 for _ in range(32)]
    def dot(x,y,c):
        if 0<=x<16 and 0<=y<32:
            grid[y][x]=c
    def box(x,y,w,h,c):
        for j in range(h):
            for k in range(w):
                dot(x+k,y+j,c)
    shift = -1 if side and run else 0
    y = 7 - bool(step)
    jacket = 10 if sport else (12 if girl else 7)
    trim = 11 if sport else (13 if girl else 8)
    for sign in (-1,1):
        x=6 if side else 6+sign*2
        dx=sign*step*(2+run) if side else 0
        foot=29-(sign*step>0)*(1+run)
        box(x,23,4,4,7)
        box(x+dx//2,25,4,foot-24,8)
        box(x+dx-side,foot,5,2,7)
        box(x+dx-side,foot,4,1,trim if sport else 9)
        box(x+dx-side,foot+1,4,1,6)
    x=shift+3
    box(x+1,y+11,8,7,jacket)
    box(x+1,y+16,8,2,8)
    if not back:
        box(x+3-side*2,y+11,4,5,6)
        box(x+3-side*2,y+11,1,5,trim)
        box(x+6-side*2,y+11,1,5,trim)
    box(x,y+11,10,1,trim)
    if back or side:
        bx=x+(6 if side else 2)
        box(bx,y+11,6,6,7)
        box(bx+1,y+12,4,4,8)
        box(bx+1,y+14,4,1,trim)
    if sport:
        for j in range(4):dot(x+5-j//2,y+12+j,11)
    for sign in ([1] if side else [-1,1]):
        ax=x+(4-step*2 if side else 4+sign*5)
        ay=y+12+(step*sign if not side else -run)
        box(ax,ay,3,4,jacket)
        box(ax,ay+3,3,1,trim)
        box(ax,ay+4,2,1,4)
    if girl:
        box(x+8,y,4,9,2)
        box(x+9,y+3,3,7,3)
        box(x+8,y+1,3,1,trim)
    box(x,y+2,10,9,2)
    box(x-1,y+3,12,5,2)
    box(x+1,y+1,9,3,3)
    box(x+3,y,4,1,3)
    if not girl:
        for k in [0,3,7,10]:
            box(x+k-1,y+1,2,3,2)
            dot(x+k-1,y,2)
    if not back:
        fx=x-side
        box(fx+1,y+5,8-side*2,5,4)
        box(fx+2,y+10,6-side*2,1,5)
        for k in ([2] if side else [2,6]):
            box(fx+k,y+6,2,3,1)
            dot(fx+k,y+6,6)
            dot(fx+k+1,y+8,14)
        box(fx+4-side*2,y+9,2,1,5)
        for k in range(1,9):
            box(fx+k,y+4,1,1+k%3,2)
    box(x+2,y+2,4,1,15)
    dot(x+7,y+3,15)
    for j,row in enumerate(grid):
        for k,v in enumerate(row):
            if v>1:
                for a,b in [(k-1,j),(k+1,j),(k,j+1),(k,j-1)]:
                    if 0<=a<16 and 0<=b<32 and not grid[b][a]:dot(a,b,1)
    return bytes(grid[y+j][x+k]+16*grid[y+j][x+k+1]
                 for y in range(0,32,8) for x in (0,8) for j in range(8) for k in range(0,8,2))

for g in range(2):
    for s in range(2):
        Path(f'graphics/zap/look{g}{s}.bin').write_bytes(b''.join(frame(g,s,i) for i in range(18)))
