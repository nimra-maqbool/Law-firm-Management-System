all: ./a.out

compRun:
	g++ -std=c++11 -pedantic *.cpp -o r.out

compTest:
	g++ -std=c++11 -pedantic *.cpp -o t.out

debug:
#	objects := $(wildcard *.o)
	g++ -g -O0 -Wall -Wextra -std=c++11 -pedantic  -o d.out -lmariadbcpp -lmariadbclient -L/usr/include/mariadb *.cpp;
	#./d.out
connect:
	g++ -o s.out main.cpp database/*.h database/*.cpp  -std=c++11 -L/usr/include/mariadb -lmariadbcpp -lmariadbclient
test: clean compTest; ./t.out

run: clean compRun; ./r.out

con: clean connect; ./s.out
clean:
	rm -f *.out
