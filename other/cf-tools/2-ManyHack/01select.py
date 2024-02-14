import os, shutil, re, json, requests, time


if __name__ == '__main__':
    P = {}

    problem_to_real = json.load(open('problem_message.json', 'r', encoding='utf8'))['problem_to_real']
    for problem in problem_to_real.values():
        P[problem] = {}

    problem_message = json.load(open('problem_message.json', 'r', encoding='utf8'))['problem_message']
    for pid in problem_message.keys():
        msg = problem_message[pid]
        if 'rating' not in msg or \
            msg['rating'] < 2400 or \
            msg['rating'] > 3000 or \
            'rejected' not in msg or \
            'hack_result' not in msg:
            P.pop(pid)
            continue
        P[pid]['pid'] = pid
        P[pid]['rating'] = msg['rating']
        P[pid]['rejected'] = msg['rejected']
        P[pid]['hack_result'] = msg['hack_result']

    Plist = list(P.values())
    def sort_key(p):
        res = 0.0
        res += 1.0 - (p['rejected']['cnt'] + 1.0) / (p['rejected']['sum'] + 1.0)
        res += (p['hack_result']['successful'] + 1.0) / (p['hack_result']['successful'] + p['hack_result']['unsuccessful'] + 1.0)
        return res
    Plist.sort(key=sort_key, reverse=True)
    
    json.dump(Plist[:20], open('01select.json', 'w', encoding='utf8'), indent='\t')
    


