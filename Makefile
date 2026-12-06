FLAGS = -Wall -Wextra -Wpedantic -O3
DEBUG_FLAGS = -Wall -Wextra -Wpedantic -g

all:
	gcc -Isrc $(FLAGS) src/*.c src/**/*.c -o main

debug:
	gcc -Isrc $(DEBUG_FLAGS) src/*.c src/**/*.c -o main

clean:
	rm main
