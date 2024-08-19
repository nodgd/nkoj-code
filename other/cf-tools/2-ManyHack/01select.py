import os, shutil, re, json, requests, time


if __name__ == '__main__':
    P = {}

    print('load problem_to_real')
    problem_to_real = json.load(open('problem_message.json', 'r', encoding='utf8'))['problem_to_real']
    for problem in problem_to_real.values():
        if type(problem) == str:
            P[problem] = {}

    print('load problem_message')
    problem_message = json.load(open('problem_message.json', 'r', encoding='utf8'))['problem_message']
    for pid in problem_message.keys():
        msg = problem_message[pid]
        if 'rating' not in msg or \
            'tags' not in msg or \
            'rejected' not in msg or \
            'hack_result' not in msg or \
            msg['rating'] < 2000 or msg['rating'] > 2200 :
            # msg['rating'] < 2500 or msg['rating'] > 2800 :
            P.pop(pid)
            continue
        P[pid]['pid'] = pid
        P[pid]['rating'] = msg['rating']
        P[pid]['rejected'] = msg['rejected']
        P[pid]['hack_result'] = msg['hack_result']
        P[pid]['tags'] = msg['tags']

    Plist = list(P.values())
    def sort_key(p):
        res = 0.0
        if 'rejected' not in p: return -1e6
        if 'tags' not in p: return -1e6
        res += (p['rejected']['sum'] + 1.0) / (p['rejected']['cnt'] + 1.0)
        res += (p['hack_result']['successful'] + p['hack_result']['unsuccessful'] + 1.0) / (p['hack_result']['successful'] + 1.0)
        res = min(res, 5.0)
        if "constructive algorithms" in p['tags']: res -= 100
        if 'dp' in p['tags']: res += 5
        if 'greedy' in p['tags']: res += 5
        if 'strings' in p['tags']: res -= 3
        if 'fft' in p['tags']: res -= 10
        if 'interactive' in p['tags']: res -= 10
        # print(p['pid'], res)
        return res
    Plist.sort(key=sort_key, reverse=True)
    
    json.dump(Plist[:50], open('01select.json', 'w', encoding='utf8'), indent='\t')
    


