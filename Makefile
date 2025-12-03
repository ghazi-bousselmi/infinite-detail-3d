GCC=gcc
GPP=g++
CML_PATH=.
IF=
#-Winline -finline-limit=10000 --param inline-unit-growth=10000 --param large-function-growth=10000
CFLAGS=-W -Wall -m64 -std=c++0x $(IF)
IFLAGS=-I$(CML_PATH)
LDFLAGS=-m64 -lpthread  $(IF)
EXEC=test.exe
SRC=$(wildcard *.cpp) $(wildcard */*.cpp) $(wildcard */*/*.cpp) $(wildcard *.c) $(wildcard */*.c) $(wildcard */*/*.c)
OBJ___=$(SRC:.cpp=.opp)
OBJ=$(OBJ___:.c=.o)
OBJ___g=$(SRC:.cpp=.oppg)
OBJg=$(OBJ___g:.c=.og)
OBJ___o3=$(SRC:.cpp=.oppo3)
OBJo3=$(OBJ___o3:.c=.oo3)


all: build

build: compile
	$(GPP) $(OBJ)   $(LDFLAGS) -o $(EXEC)

O3: compile_O3
	$(GPP) $(OBJo3) $(LDFLAGS) -o $(EXEC) -O3

debug: compile_debug
	$(GPP) $(OBJg)  $(LDFLAGS) -o $(EXEC) -g

compile: 	$(OBJ)
compile_O3: 	$(OBJo3)
compile_debug: 	$(OBJg)

%.opp: %.cpp %.h
	$(GPP) -o $@ -c $< $(CFLAGS) $(IFLAGS)
%.opp: %.cpp %.hpp
	$(GPP) -o $@ -c $< $(CFLAGS) $(IFLAGS)
%.opp: %.cpp
	$(GPP) -o $@ -c $< $(CFLAGS) $(IFLAGS)
%.o: %.c %.h
	$(GCC) -o $@ -c $< $(CFLAGS) $(IFLAGS)
%.o: %.c
	$(GCC) -o $@ -c $< $(CFLAGS) $(IFLAGS)

%.oppg: %.cpp %.h
	$(GPP) -o $@ -c $< $(CFLAGS) $(IFLAGS) -g
%.oppg: %.cpp %.hpp
	$(GPP) -o $@ -c $< $(CFLAGS) $(IFLAGS) -g
%.oppg: %.cpp
	$(GPP) -o $@ -c $< $(CFLAGS) $(IFLAGS) -g
%.og: %.c %.h
	$(GCC) -o $@ -c $< $(CFLAGS) $(IFLAGS) -g
%.og: %.c
	$(GCC) -o $@ -c $< $(CFLAGS) $(IFLAGS) -g

%.oppo3: %.cpp %.h
	$(GPP) -o $@ -c $< $(CFLAGS) $(IFLAGS) -O3
%.oppo3: %.cpp %.hpp
	$(GPP) -o $@ -c $< $(CFLAGS) $(IFLAGS) -O3
%.oppo3: %.cpp
	$(GPP) -o $@ -c $< $(CFLAGS) $(IFLAGS) -O3
%.oo3: %.c %.h
	$(GCC) -o $@ -c $< $(CFLAGS) $(IFLAGS) -O3
%.oo3: %.c
	$(GCC) -o $@ -c $< $(CFLAGS) $(IFLAGS) -O3

clean:
	@rm -f $(EXEC) $(OBJ) $(OBJg) $(OBJo3)
