all:
	clang -std=c11 -Wall -pedantic -g *.c -o TerrainGen -fsanitize=undefined `pkg-config --libs --cflags sdl2`