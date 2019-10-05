import os, sys
import math
import numpy as np
from PIL import Image, ImageDraw, ImageFont, ImageColor
import cv2

N = None
A = None
a = []
with open(sys.argv[1], 'r') as f:
    na = f.readline().split(' ')
    N = int(na[0])
    A = int(na[1])
    for i in range(N):
        xy = f.readline().split(' ')
        a.append([int(x) for x in xy])
a = np.asarray(a, dtype='float64')
M = np.max(a) + 1
print('MX = ', M)
MM = 1000



PR = 3
AS = math.pi / 180 * 2
os.system('rm img/* -rf')

def show(im, fn):
    # im = im.transpose(Image.FLIP_TOP_BOTTOM)
    im.save(fn)

def draw_axis(dr):
    l = (MM * 0.1, MM * 0.1, MM * 0.1, MM * 1.1)
    dr.line(l, 'gray', width=2)
    l = (MM * 0.1, MM * 0.1, MM * 1.1, MM * 0.1)
    dr.line(l, 'gray', width=2)

def draw_point(dr, x, y):
    x, y = a[i, :] * (MM / M) + MM * 0.1
    box = (x - PR, y - PR, x + PR, y + PR)
    dr.ellipse(box, 'blue')

def draw_line(dr, x, y, alpha):
    dx, dy = math.cos(alpha), math.sin(alpha)
    len = min(MM * 1.2 / (abs(dx) + 1e-3), MM * 1.2 / (abs(dy) + 1e-3))
    dx *= len
    dy *= len
    x = MM * 0.1 + x * (MM / M)
    y = MM * 0.1 + y * (MM / M)
    l = (x - dx, y - dy, x + dx, y + dy)
    dr.line(l, 'pink')

im_base = Image.new('RGB', (int(MM * 1.2), int(MM * 1.2)), 'white');
dr = ImageDraw.Draw(im_base)
draw_axis(dr)
for i in range(N):
    draw_point(dr, a[i, 0], a[i][1])

def find_next_pd(po, pd):
    b = a - a[po]
    b = np.arctan2(b[:, 1], b[:, 0])
    b[b < 0] += np.pi
    b0 = math.atan2(a[pd, 1] - a[po, 1], a[pd, 0] - a[po, 0])
    if b0 < 0:
        b0 += math.pi
    b[b <= b0] += math.pi
    b[po] = 1e100
    i = np.argmin(b)
    return i, b0, float(b[i])

def run(po, pd, round):
    group_id = 0
    img_id = 0
    pset = {}
    pset[(po, pd)] = 1
    vis_cnt = [0] * N
    vis_cnt[po] = 1
    vis_cnt[pd] = 1
    vw = cv2.VideoWriter('output.avi', cv2.VideoWriter_fourcc('I','4','2','0'), 30, im_base.size)
    first_round = True
    while True:
        pd_next, rot_s, rot_e = find_next_pd(po, pd)
        if first_round:
            print('rot_s, rot_e = ', rot_s, rot_e)
            # rot_s = math.pi * 0.5
            first_round = False
        print(a[po], a[pd], a[pd_next], rot_s, rot_e)
        for alpha_i in range(int((rot_e - rot_s) / AS)):
            alpha = rot_s + AS * alpha_i
            im = im_base.copy()
            dr = ImageDraw.Draw(im)
            draw_line(dr, a[po, 0], a[po, 1], alpha)
            im = im.transpose(Image.FLIP_TOP_BOTTOM)
            dr = ImageDraw.Draw(im)
            f = ImageFont.truetype("C:\Windows\Fonts\simsunb.ttf", 30)
            dr.ink = 0x000000
            for i in range(N):
                pos = MM * 0.1 + a[i] * (MM / M)
                pos[1] = MM * 1.2 - pos[1]
                # dr.text(pos, '[' + str(i) + ']:' + str(vis_cnt[i]), font=f)
                dr.text(pos, '(' + str(int(a[i, 0])) + ',' + str(int(a[i, 1])) + ')', font=f)
            # show(im, 'img/img.%d.%d.png' % (img_id, group_id))
            im_np = np.array(im)
            vw.write(im_np)
            img_id += 1
        group_id += 1   
        pd = po
        po = pd_next
        vis_cnt[po] += 1
        if (po, pd) in pset:
            pset[(po, pd)] += 1
            if pset[(po, pd)] > round:
                break
        else:
            pset[(po, pd)] = 1

run(1, 0, 2)

