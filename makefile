FLAGS := -Wall -O3 -Wno-unused-variable

INCLUDES := -Iinclude

build:
	-@if not exist bin mkdir bin
	g++ -g src/util/util.cpp src/cntp/cntp.cpp src/cn3/cn3.cpp src/cnt/cnt.cpp src/benchmarks.cpp -o bin/benchmarks.exe $(FLAGS) $(INCLUDES)

tests:
	-@if not exist bin mkdir bin
	g++ -g src/util/util.cpp src/cntp/cntp.cpp src/cn3/cn3.cpp src/cnt/cnt.cpp src/cntp/cntp.test.cpp -o bin/tests.exe $(FLAGS) $(INCLUDES)
	bin\tests.exe

clean:
	-@if exist bin rmdir /s /q bin
