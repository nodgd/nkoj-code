target=shopping
run: $(target).exe
	./$(target).exe < datax.in > $(target).out

$(target).exe: codes/$(name).cpp
	g++ codes/$(name).cpp -o $(target).exe -O2 -Wl,--stack=262144000


