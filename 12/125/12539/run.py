import os
import subprocess
from multiprocessing import Pool

def run_my_exe(i):
    """启动一个my.exe实例，在新的CMD窗口中运行"""
    # 构造输入输出文件路径
    in_file = f"data/{i}.in"
    out_file = f"data/{i}.out"
    
    # 检查data目录是否存在，不存在则创建
    if not os.path.exists("data"):
        os.makedirs("data")
    
    # 构造命令，使用start命令打开新的CMD窗口
    # cmd /c 表示执行命令后关闭窗口，cmd /k 表示执行后保持窗口打开
    cmd = f'start cmd /c "my-x.exe {in_file} {out_file}"'
    
    # 执行命令
    subprocess.run(cmd, shell=True)
    print(f"已启动进程 {i}，输入: {in_file}, 输出: {out_file}")

if __name__ == "__main__":
    # 创建进程池，同时启动11个进程
    with Pool(processes=11) as pool:
        # 启动i=1到11的进程
        pool.map(run_my_exe, range(1, 12))
    
    print("所有进程已启动完毕")
    