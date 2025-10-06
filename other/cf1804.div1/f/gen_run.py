import os, time
from subprocess import call
from multiprocessing import Pool, Process, Lock



def call_run_one(input_file, output_file, qid, lock):
    cmd = 'gen_run_one.exe %s %s %d' % (input_file, output_file, qid)
    lock.acquire()
    print(cmd, time.asctime(time.localtime()))
    lock.release()
    os.system(cmd)

if __name__ == '__main__':
    for data_id in [5, ]:
        input_file = 'data/%d.in' % (data_id)
        output_file_list = ['data/%d-%d.out' % (data_id, i) for i in range(8)]
        N, M, Q = [int(t) for t in open(input_file, 'r').readline().strip().split(' ')]
        mp = {}

        proc = []
        lock = Lock()
        for qid in range(0, Q + 1):
            output_file = output_file_list[-1]
            output_file_list.pop()
            mp[qid] = output_file
            p = Process(
                target=call_run_one,
                args=(input_file, output_file, qid, lock),
            )
            p.start()
            proc.append((qid, p))

            while len(proc) >= 8:
                for i in range(len(proc)):
                    j, p_ = proc[i]
                    if not p_.is_alive():
                        p_.join()
                        output_file_list.append(mp[j])
                        mp.pop(j)
                        proc.remove(proc[i])
                        break
                time.sleep(0.2)
    
