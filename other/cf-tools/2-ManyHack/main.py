import os, json, requests
from urllib import request

def refresh_contest_list():
    contest_list = requests.get(url='https://codeforces.com/api/contest.list?gym=false').json()
    json.dump(contest_list, open('contest_list.json', 'w', encoding='utf8'))

def refresh_contest_hack():
    contest_list = json.load(open('contest_list.json', 'r', encoding='utf8'))['result']
    for contest in contest_list:
        if contest['phase'] == 'FINISHED' and contest['type'] == 'CF':
            contest_id = int(contest['id'])
            print('GET contest_hack: contest_id =', contest_id)
            contest_hack = requests.get(url='https://codeforces.com/api/contest.hacks?contestId=%d' % (contest_id, )).json()
            json.dump(contest_hack, open('contest_hack_%d.json' % (contest_id, ), 'w', encoding='utf8'))

if __name__ == '__main__':
    # refresh_contest_list()
    refresh_contest_hack()

