#!/usr/bin/python3
#

import matplotlib.pyplot as plt
import numpy as np


y = []
x = []
with open('times.dat', 'r') as f:

    lines = f.readlines()
    
    for line in lines:
        parts = line.split(":")
        level = int(parts[1].split()[0])
        time  = int(parts[2].split()[0])
        x.append(level)
        y.append(time)

plt.bar(x, y, width=0.8, align='center')
plt.ylabel('Time in (ms)')
plt.title("Maximum level")
plt.savefig("plot.png")
print("Saving plot in plot.png")
