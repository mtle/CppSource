# Makefile
CXX = g++
#CXXFLAGS = -std=c++2a -O2 -Wall -Wextra
# Debug -g
CXXFLAGS = -std=c++2a -Wall -Wextra -g2 -DDEBUG

LXXFLAGS = -static-libstdc++
#LXXFLAGS = -static-libstdc++ -lssl -lcrypto

TARGET = runMe

.PHONY: clean $(TARGET)

all: clean $(TARGET)
objs = main.o
#objs = openssl_client.o main.o

$(TARGET): $(objs)
	$(CXX) $^ -o $(TARGET) $(LXXFLAGS)

$(objs): %.o: %.cpp
	$(CXX) -c $^ $(CXXFLAGS) -o $@


clean:
	rm -f *.o $(TARGET)
