# coding=utf-8
# pymssql下载：http://www.lfd.uci.edu/~gohlke/pythonlibs/#pymssql
 
import pymssql
class MSSQL:
    def __init__(self,host,user,pwd,db):
        self.host = host
        self.user = user
        self.pwd = pwd
        self.db = db
 
    def GetConnect(self):
        if not self.db:
            raise(NameError,'没有设置数据库信息')
        self.conn = pymssql.connect(host=self.host,user=self.user,password=self.pwd,database=self.db,charset='utf8')
        cur = self.conn.cursor()
        if not cur:
            raise(NameError,'连接数据库失败')
        else:
            return cur
 
    def ExecQuery(self,sql):
        cur = self.GetConnect()
        cur.execute(sql)
        resList = cur.fetchall()
 
        self.conn.close()
        return resList
 
    def ExecNonQuery(self,sql):
        cur = self.GetConnect()
        cur.execute(sql)
        self.conn.commit()
        self.conn.close()
 
    def GetData(self,sql):
        count = 0
        for i in range(len(sql)):
            for j in range(len(sql[i])):
                count += 1
                if type(sql[i][j]) is str:
                    print(sql[i][j],end=',')
                else:
                    print(sql[i][j],end=',')
                if count % len(sql[i]) == 0:
                    print('\n')
 
 
def main():
    # ms = MSSQL(host='localhost', user='', pwd='', db="TouchStoneDB")
    ms = MSSQL(host='42.247.7.121', user='nodgd-remote', pwd='1997onDSAdgd', db="TouchStoneDB")

    sql_cmd = 'UPDATE [ProblemDataSet] SET [Score] = null WHERE [Id] = %d'
    i = 222981
    while i <= 223219:
        print(i)
        ms.ExecNonQuery(sql_cmd % (i, ))
        i += 2
 
if __name__ == '__main__':
    main()
