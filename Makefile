build:
	g++ -Wall -std=c++17 -I"./libs/" src/*.cpp -lSDL2 -o gameengine;

run:
	./gameengine;

clean:
	rm gameengine;