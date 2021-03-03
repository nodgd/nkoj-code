from datetime import datetime, timedelta
from multiprocessing import Process

during = 4 * 60 * 60
end_time = datetime.now() + timedelta(seconds=during)

def run_one():
    while True:
        t = datetime.now()
        if t >= end_time:
            break

if __name__ == '__main__':
    proc = []
    for i in range(7):
        p = Process(target=run_one)
        p.start()
        proc.append(p)
    for p in proc:
        p.join()