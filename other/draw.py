import os, sys
import numpy as np
import matplotlib.pyplot as plt

N = None
ax = []
ay = []
with open(sys.argv[1], 'r') as f:
    N = int(f.readline())
    for i in range(N):
        xy = f.readline().split(' ')
        ax.append(int(xy[0]))
        ay.append(int(xy[1]))
plt.scatter(ax, ay, marker='o', s=1)
plt.show()
