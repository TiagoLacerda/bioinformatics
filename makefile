FLAGS := -Wall -O3 -Wno-unused-variable

INCLUDES := -Iinclude

build:
	-@if not exist bin mkdir bin
	g++ -g src/main.cpp -o bin/main.exe $(FLAGS) $(INCLUDES)

clean:
	-@if exist bin rmdir /s /q bin
