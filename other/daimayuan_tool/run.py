# chromedriver 下载地址
# https://googlechromelabs.github.io/chrome-for-testing/

import os, time, re, sys
from selenium import webdriver
from selenium.webdriver.common.by import By
from selenium.webdriver.chrome.service import Service
from bs4 import BeautifulSoup

DMY = 'http://oj.daimayuan.top/'
UOJ = 'https://uoj.ac/'
QOJ = 'https://qoj.ac/'
ZHR = 'http://www.zhengruioi.com/'
NOI = 'https://noi.ac/'
ACCOUNT = {
    # DMY: ['nodgd', 'nk998244353'],
    DMY: ['free4all', '998244353'],
    UOJ: ['nodgd', '199707181105'],
    QOJ: ['nodgd', '1997)&!*zz/b'],
    ZHR: ['nodgd', '1997)&!*zz/b'],
    NOI: ['nodgd', '199707181105'],
}
DRIVER_PATH = ['driver_chrome.exe', 'driver_firefox.exe']
driver = None
soup = None

# 获取网站主页url
def get_url_main(url: str):
    return  re.compile('http[s]?://[a-zA-Z0-9.:]+/').match(url).group()

# 根据url获取一个已解析的html树
def get_soup(url):
    url_main = get_url_main(url)
    if url_main == 'http://noi.ac/':
        url = 'https' + url[4:]
        url_main = get_url_main(url)
    fn = url_main.split('/')[2] + '-' + url.split('/')[-1] + '.html'
    if os.path.exists(fn):
        soup = BeautifulSoup(open(fn, encoding='utf8').read(), 'html.parser')
    else:
        global driver
        if driver is None: 
            if url_main == NOI:
                if os.path.exists(DRIVER_PATH[1]):
                    driver = webdriver.Firefox(service=Service(DRIVER_PATH[1]))
                else:
                    driver = webdriver.Firefox()
            else:
                if os.path.exists(DRIVER_PATH[0]):
                    driver = webdriver.Chrome(service=Service(DRIVER_PATH[0]))
                else:
                    driver = webdriver.Chrome()
        driver.get(url)
        soup = BeautifulSoup(driver.page_source, 'html.parser')
        obj = soup.find('div', class_='uoj-content')
        if obj is None or \
            str(obj.text).strip()[:3] in ['403', '404'] or \
            str(obj.text).strip() == '该比赛不对外开放':
            print('无法打开题面，正在尝试登录账号')
            driver.get(url_main + 'login')
            time.sleep(0.1)
            if url_main in ACCOUNT.keys():
                acc = ACCOUNT[url_main]
                driver.find_element(By.ID, 'input-username').send_keys(acc[0])
                driver.find_element(By.ID, 'input-password').send_keys(acc[1])
                driver.find_element(By.ID, 'button-submit').click()
                time.sleep(1)
            else:
                while driver.get_cookie('uoj_username') is None:
                    if driver.current_url != url_main + 'login':
                        driver.get(url_main + 'login')
                    time.sleep(0.05)
            driver.get(url)
            print('已登录')
            soup = BeautifulSoup(driver.page_source, 'html.parser')
        open(fn, 'w', encoding='utf8').write(driver.page_source)
    return soup

def replace_reg(s: str, pat: str, tar: str):
    reg = re.compile(pat)
    while True:
        m = reg.search(s)
        if m is None: break
        s = s[:m.span()[0]] + tar + s[m.span()[1]:]
    return s

def replace_space(s: str):
    s = s.replace('\n', ' ')
    s = s.replace('\t', ' ')
    while s.find('  ') != -1:
        s = s.replace('  ', ' ')
    s.replace('&nbsp;', ' ')
    return s

# 把html的有效题面部分转换为markdown
def html_to_md(page: str):
    page = replace_reg(page, '</?article[^>]*>', '\n')
    page = replace_reg(page, '</?script[^>]*>', ' $ ')
    page = page.replace('<p>', '')
    page = page.replace('</p>', '\n')
    page = page.replace('<h2>', '## ')
    page = page.replace('<h3>', '### ')
    page = page.replace('<h4>', '#### ')
    page = page.replace('</h2>', '\n')
    page = page.replace('</h3>', '\n')
    page = page.replace('</h4>', '\n')
    page = replace_reg(page, '<pre><code[^>]*>', '\n\n```\n')
    # page = page.replace('<pre><code>', '\n\n```\n')
    page = page.replace('</code></pre>', '\n```\n\n')
    page = page.replace('<code>', '`')
    page = page.replace('</code>', '`')
    page = page.replace('<pre>', '\n\n```\n')
    page = page.replace('</pre>', '\n```\n\n')
    page = page.replace('<del>', '~~')
    page = page.replace('</del>', '~~')
    page = page.replace('<strong>', '**')
    page = page.replace('</strong>', '**')
    page = page.replace('<li>', '- ')
    page = page.replace('</li>', '')
    page = page.replace('<ul>', '')
    page = page.replace('</ul>', '\n')
    page = page.replace('<ol>', '')
    page = page.replace('</ol>', '\n')
    page = page.replace('&lt;', '<')
    page = page.replace('&gt;', '>')
    page = page.replace('&amp;', '&')
    while page.find('\n\n\n') != -1:
        page = page.replace('\n\n\n', '\n\n')
    # page = replace_reg(page, '<span class="MathJax[^>]*>[ ]*</span>', ' ')
    # page = replace_reg(page, '<div class="MathJax[^>]*>[ ]*</div>', ' ')
    page = page.replace('$', ' $ ')
    while page.find('  $') != -1:
        page = page.replace('  $', ' $')
    while page.find('$  ') != -1:
        page = page.replace('$  ', '$ ')
    while page.find('  ') != -1:
        page = page.replace('  ', ' ')
    page = page.replace('\n $ $ \n', '\n$$\n')
    page = page.replace('\n $ \n', '\n$$\n')
    return page

# 根据题目url得到markdown
def export_url_to_md(url):
    page =  ''
    soup = get_soup(url)
    url_main = get_url_main(url)

    # 题目名称+比赛名称
    obj = soup.find(class_='page-header')
    if obj.name == 'div':
        o = obj.find(class_='text-center')
        page += '# ' + replace_space(o.text) + '\n\n'
        o = obj.find('h1', class_='text-left')
        page += replace_space(o.text) + '\n'
    else:
        page += '# ' + replace_space(obj.text) + '\n\n'
    print('正在导出题目markdown:', page.split('\n')[0][2:])
    
    # 时间限制+空间限制
    if url_main == DMY or url_main == QOJ:
        obj = soup.find('div', class_='row d-flex justify-content-center')
        for o in obj.find_all('span'):
            page += replace_space(o.text) + '\n'
        page += '\n'
    elif url_main == UOJ:
        pass
    elif url_main == ZHR:
        obj = soup.find(class_='uoj-content').find_all(class_='text-center')[1]
        for btn in obj.find_all('button'):
            page += replace_space(btn.text) + '\n'
        page += '\n'

    obj = soup.find('article')
    for t in obj.findAll('span', class_='MathJax_Preview'):
        t.extract()
    for t in obj.findAll('span', class_='MathJax'):
        t.extract()
    for t in obj.findAll('div', class_='MathJax_Display'):
        t.extract()
    page_desc = str(obj)
    if url.find('uoj.ac') != -1:
        print(url, 'uoj_flag')
        reg1 = re.compile('<mjx-container[^>]*>')
        reg2 = re.compile('</mjx-container>')
        for t in obj.find_all('mjx-copytext'):
            m1 = reg1.search(page_desc)
            m2 = reg2.search(page_desc)
            if m1 is None: break
            assert(m2 is not None)
            assert(m1.span()[1] < m2.span()[0])
            page_desc = page_desc[:m1.span()[0]] + ' ' + t.text + ' ' + page_desc[m2.span()[1]:]
    page_desc = '#### 题目描述\n\n' + page_desc
    page_desc = html_to_md(page_desc)

    page += page_desc
    fn = url_main.split('/')[2] + '-' + url.split('/')[-1] + '.md'
    open(fn, 'w', encoding='utf8').write(page)
    print('导出完成:', fn)

def main():
    while True:
        print('输入题目页面URL')
        url = input()
        if url == 'exit' or url == 'quit':
            global driver
            if driver is not None:
                driver.quit()
            return
        if url[:4] != 'http': 
            print('重新输入题目页面URL')
            continue
        export_url_to_md(url)

main()