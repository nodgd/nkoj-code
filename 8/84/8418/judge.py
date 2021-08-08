import os
for i in range(1, 21):
    os.system('my-1.exe < xpath%d.in > my-1.out' % (i, ))
    os.system('fc my-1.out xpath%d.ans' % (i, ))
