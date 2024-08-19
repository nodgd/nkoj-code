import os, shutil, re, json, requests, time

# 关注的学生账号
user_name_list = [
    'Dog_King', 'hhhgjyismine', 'MapaKakka',
]

# 爬取所有比赛信息，保存到文件
def get_contest_list():
    print('GET contest_list', time.asctime(time.localtime()))
    contest_list = requests.get(url='https://codeforces.com/api/contest.list?gym=false').json()
    json.dump(contest_list, open('contest_list.json', 'w', encoding='utf8'))

# 爬取hack记录，保存到文件
def get_contest_hack():
    def file_name(contest_id):
        return 'contest_hack_%d.json' % (contest_id, )
    def get_one(contest_id):
        print('GET contest_hack: contest_id =', contest_id, time.asctime(time.localtime()))
        contest_hack = requests.get(url='https://codeforces.com/api/contest.hacks?contestId=%d' % (contest_id, )).json()
        json.dump(contest_hack, open(file_name(contest_id), 'w', encoding='utf8'))
    contest_list = json.load(open('contest_list.json', 'r', encoding='utf8'))['result']
    for contest in contest_list:
        contest_id = int(contest['id'])
        if contest['phase'] != 'FINISHED' or contest['type'] != 'CF':  # 仅已结束的CF赛制比赛
            continue
        if os.path.exists(file_name(contest_id)):   # 跳过已经爬取过的比赛场次
            # if json.load(open(file_name(contest_id), 'r', encoding='utf8'))['status'] == 'OK':
            continue
        get_one(contest_id)

# 爬取standing，保存到文件
def get_contest_standings():
    def file_name(contest_id):
        return 'contest_standings_%d.json' % (contest_id, )
    def get_one(contest_id):
        print('GET contest_standings: contest_id =', contest_id, time.asctime(time.localtime()))
        standings = requests.get(url='https://codeforces.com/api/contest.standings?contestId=%d' % (contest_id, )).json()
        json.dump(standings, open(file_name(contest_id), 'w', encoding='utf8'))
    contest_list = json.load(open('contest_list.json', 'r', encoding='utf8'))['result']
    for contest in contest_list:
        contest_id = int(contest['id'])
        if contest['phase'] != 'FINISHED' or contest['type'] != 'CF':   # 仅已结束的CF赛制比赛
            continue
        if os.path.exists(file_name(contest_id)):   # 跳过已经爬取过的比赛场次
            # if json.load(open(file_name(contest_id), 'r', encoding='utf8'))['status'] == 'OK':
            continue
        get_one(contest_id)

# 爬取所有题目，保存到文件
def get_problemset():
    print('GET problemset', time.asctime(time.localtime()))
    problemset = requests.get(url='https://codeforces.com/api/problemset.problems').json()
    json.dump(problemset, open('problemset.json', 'w', encoding='utf8'))

# 爬取所有用户的rating信息，保存到文件
def get_user_rated_list():
    print('GET user_rated_list', time.asctime(time.localtime()))
    user_rated_list = requests.get(url='https://codeforces.com/api/user.ratedList').json()
    json.dump(user_rated_list, open('user_rated_list.json', 'w', encoding='utf8'))

# 爬取关注的用户的做题记录，保存到文件
def get_user_status():
    def file_name(user_name):
        return "user_status_%s.json" % (user_name, )
    for user_name in user_name_list:
        print('GET user_status: user_name =', user_name, time.asctime(time.localtime()))
        user_status = requests.get(url='https://codeforces.com/api/user.status?handle=%s' % (user_name, )).json()
        json.dump(user_status, open(file_name(user_name), 'w', encoding='utf8'))

# 爬取完了之后综合统计，保存到文件
def init_problem_message():
    tag_to_problems = {}
    problem_message = {}
    contest_name_to_id = {}
    problem_to_real = {}
    
    def update_one_problem(problem, contest_start_time):
        problem_id = str(problem['contestId']) + problem['index']
        if problem['name'] not in problem_to_real:
            problem_to_real[problem['name']] = {contest_start_time: problem_id, }
        elif contest_start_time not in problem_to_real[problem['name']]:
            problem_to_real[problem['name']][contest_start_time] = problem_id
        else:
            problem_id = problem_to_real[problem['name']][contest_start_time]
        pos = re.match('\d+', problem_id).span()[1]
        problem['contestId'] = int(problem_id[:pos])
        problem['index'] = problem_id[pos:]
        if problem_id not in problem_message:
            problem_message[problem_id] = problem
        else:
            problem_message[problem_id].update(problem)
        if 'tags' in problem:
            for tag in problem['tags']:
                if tag not in tag_to_problems:
                    tag_to_problems[tag] = []
                tag_to_problems[tag].append(problem_id)
    
    def update_one_contest(contest_id):
        try:
            standings_file_name = 'contest_standings_%d.json' % (contest_id, )
            standings = json.load(open(standings_file_name, 'r', encoding='utf8'))['result']
        except:
            return
        contest_start_time = standings['contest']['startTimeSeconds']
        for problem in standings['problems']:
            p_id = str(problem['contestId']) + problem['index']
            if p_id not in problem_to_real:
                problem_to_real[p_id] = p_id
                update_one_problem(problem, contest_start_time)
        
    # 先加载所有比赛的信息，建立比赛名称和编号的映射
    print('INIT problem_message: load contests')
    contest_list = json.load(open('contest_list.json', 'r', encoding='utf8'))['result']
    for contest in contest_list:
        contest_name_to_id[contest['name']] = contest['id']

    # 从standings里面读取题目信息
    print('INIT problem_message: load problems from standings')
    for contest in contest_list:
        if re.search('(Div. 2)', contest['name']) is not None:
            div1_name = contest['name'].replace('(Div. 2)', '(Div. 1)')
            div1_id = contest_name_to_id
            if div1_id is not None:
                update_one_contest(div1_id)
        update_one_contest(contest['id'])

    # 再从problemset里面加载所有题目，其中会漏掉一些standings里面才有的题目，坑的一匹
    print('INIT problem_message: load problems from problemset')
    # problem_statistics = json.load(open('problemset.json', 'r', encoding='utf8'))['result']['problemStatistics']
    # for problem in problem_statistics:
    #     print(problem)
    #     contest_id = problem['contestId']
    #     contest_start_time = None
    #     for contest in contest_list:
    #         if contest['id'] == contest_id:
    #             contest_start_time = contest['startTimeSeconds']
    #             update_one_problem(problem, contest_start_time)
    #             break
    # problem_list = json.load(open('problemset.json', 'r', encoding='utf8'))['result']['problems']
    # for problem in problem_list:
    #     contest_id = problem['contestId']
    #     contest_start_time = None
    #     for contest in contest_list:
    #         if contest['id'] == contest_id:
    #             contest_start_time = contest['startTimeSeconds']
    #             update_one_problem(problem, contest_start_time)
    #             break
        
    
    for contest in contest_list[::-1]:
        if re.search('(Div. 1)', contest['name']) is not None:
            continue
        contest_id = contest['id']
        if contest['startTimeSeconds'] >= time.time():
            continue
        try:
            standings_file_name = 'contest_standings_%d.json' % (contest_id, )
            contest_problem = json.load(open(standings_file_name, 'r', encoding='utf8'))['result']['problems']
        except:
            continue
        for problem in contest_problem:
            p_id = str(problem['contestId']) + problem['index']
            if p_id not in problem_to_real:
                print('    add', p_id)
                problem_to_real[p_id] = p_id
                update_one(problem)

    
    # 找出同名的div1和div2，建立重复题目的题号映射
    print('INIT problem_message: create a map of same problem pairs, from div2 to div1')
    for problem in problem_message:
        if type(problem) == dict:
            problem = str(problem['contestId']) + problem['index']
        problem_to_real[problem] = problem
    for contest in contest_list:
        if re.search('(Div. 2)', contest['name']) is None:
            continue
        div2_id = contest['id']
        if not os.path.exists('contest_standings_%d.json' % (div2_id)):
            continue
        div1_name = contest['name'].replace('(Div. 2)', '(Div. 1)')
        if div1_name not in contest_name_to_id:
            continue
        div1_id = contest_name_to_id[div1_name]
        if not os.path.exists('contest_standings_%d.json' % (div1_id)):
            continue
        div1_problems = json.load(open('contest_standings_%d.json' % (div1_id, ), 'r', encoding='utf8'))['result']['problems']
        div2_problems = json.load(open('contest_standings_%d.json' % (div2_id, ), 'r', encoding='utf8'))['result']['problems']
        for p in div2_problems:
            p_id = str(p['contestId']) + p['index']
            if p_id not in problem_to_real:
                for q in div1_problems:
                    q_id = str(q['contestId']) + q['index']
                    if p['name'] == q['name']:
                        problem_to_real[p_id] = q_id
                if p_id not in problem_to_real:
                    print('ERROR unexpected div2 problem:', p, time.asctime(time.localtime()))
                    problem_to_real[p_id] = None
    
    # 从hack记录和standings记录加载信息
    print('INIT problem_message: calculating hack and standings')
    for contest in contest_list:
        contest_id = contest['id']
        if contest['startTimeSeconds'] >= time.time():
            continue
        try:
            standings_file_name = 'contest_standings_%d.json' % (contest_id, )
            standings = json.load(open(standings_file_name, 'r', encoding='utf8'))['result']
            hack_file_name = 'contest_hack_%d.json' % (contest_id, )
            hack_list = json.load(open(hack_file_name, 'r', encoding='utf8'))['result']
        except:
            continue
        contest_problem = standings['problems']
        for i in range(len(contest_problem)):
            problem = standings['problems'][i]
            p_id = str(problem['contestId']) + problem['index']
            p_id = problem_to_real[p_id]
            rejected = {'cnt': 0, 'sum': 0}
            hack_result = {'successful': 0, 'unsuccessful': 0}
            if p_id not in problem_message:
                continue
            if 'rejected' in problem_message[p_id]:
                rejected = problem_message[p_id]['rejected']
            if 'hack_result' in problem_message[p_id]:
                hack_result = problem_message[p_id]['hack_result']
            for row in standings['rows']:
                p_res = row['problemResults'][i]
                if 'bestSubmissionTimeSeconds' in p_res:
                    rejected['cnt'] += 1
                    rejected['sum'] += p_res['rejectedAttemptCount']
            for hack in hack_list:
                if hack['problem']['index'] == problem['index']:
                    tmp = hack['verdict'].split('_')[-1].lower()
                    if tmp in hack_result:
                        hack_result[tmp] += 1
            problem_message[p_id]['rejected'] = rejected
            problem_message[p_id]['hack_result'] = hack_result
    
    # 将这些信息保存到文件
    problem_message = {
        'tag_to_problems': tag_to_problems,
        'problem_to_real': problem_to_real,
        'problem_message': problem_message,
    }
    json.dump(problem_message, open('problem_message.json', 'w', encoding='utf8'))

# 加载文件，统计每道题的通过数、hack数量等信息，保存到文件
def recount_problem_statistics(): 
    contest_list = json.load(open('contest_list.json', 'r', encoding='utf8'))['result']
    problemset = json.load(open('problemset.json', 'r', encoding='utf8'))['result']
    problem_statistics = problemset['problemStatistics']
    problem_list = problemset['problems']
    for problem in problem_list:
        contest_id = problem['ContestId']
    pass

def select_rule(problem, contest_hack):
    pass

def select_problem():
    problemset = json.load(open('problemset.json', 'r', encoding='utf8'))['result']
    pass


if __name__ == '__main__':
    # get_contest_list()
    # get_contest_hack()
    # get_contest_standings()
    # get_problemset()
    # get_user_rated_list()
    # get_user_status()
    init_problem_message()


    # select_problem()

