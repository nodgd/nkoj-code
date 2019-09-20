import os
import re

for line in open('a.in', 'r'):
    line.replace(r'</?div[^>]*>', 'hahah')
    print(line)

