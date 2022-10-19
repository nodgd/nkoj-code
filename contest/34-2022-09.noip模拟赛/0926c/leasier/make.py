import random
from cyaron import IO

def make(pstart, pend, n, mink, maxk):
	for i in range(pstart, pend + 1):
		print("Subtask:", end = '')
		print(i)
		test_data = IO(file_prefix = "sub", data_id = i)
		test_data.input_writeln(n)
		for j in range(n):
			k = random.randint(mink, maxk)
			test_data.input_write(k)
		test_data.output_gen("ans.exe")

def make_equal(pstart, pend, n, mink, maxk):
	for i in range(pstart, pend + 1):
		print("Subtask:", end = '')
		print(i)
		test_data = IO(file_prefix = "sub", data_id = i)
		k = random.randint(mink, maxk)
		test_data.input_writeln(n)
		for j in range(n):
			test_data.input_write(k)
		test_data.output_gen("ans.exe")

make(1, 2, 4, 1, int(1e9))
make(3, 4, 8, 1, 8)
make(5, 6, 75, 1, int(1e9))
make(7, 7, 250, 1, int(1e9))
make_equal(8, 9, int(1e3), 90, 100)
make(10, 10, int(1e3), 1, int(1e9))
make(11, 13, int(1e4), 1, int(1e4))
make_equal(14, 16, int(1e4), int(9e5), int(1e6))
make_equal(17, 18, int(1e4), int(9e8), int(1e9))
make(19, 20, int(1e4), 1, int(1e9))