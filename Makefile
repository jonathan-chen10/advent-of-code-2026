FLAGS = -Wall -Wextra -Wpedantic

all:
	gcc $(FLAGS) src/main.c -o main

clean:
	rm main
