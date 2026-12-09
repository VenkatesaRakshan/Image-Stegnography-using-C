OBJ := $(patsubst %.c, %.o , $(wildcard *.c))
stegno.exe : $(OBJ)
	gcc -o $@ $^
clean :
	rm *.exe *.o