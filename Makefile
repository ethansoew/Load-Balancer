CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11

TARGET = loadbalancer
OBJS = main.o RequestGenerator.o WebServer.o RequestQueue.o LoadBalancer.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp Request.h RequestGenerator.h LoadBalancer.h
	$(CXX) $(CXXFLAGS) -c main.cpp

RequestGenerator.o: RequestGenerator.cpp RequestGenerator.h Request.h
	$(CXX) $(CXXFLAGS) -c RequestGenerator.cpp

WebServer.o: WebServer.cpp WebServer.h Request.h
	$(CXX) $(CXXFLAGS) -c WebServer.cpp

RequestQueue.o: RequestQueue.cpp RequestQueue.h Request.h
	$(CXX) $(CXXFLAGS) -c RequestQueue.cpp

LoadBalancer.o: LoadBalancer.cpp LoadBalancer.h RequestQueue.h WebServer.h Request.h
	$(CXX) $(CXXFLAGS) -c LoadBalancer.cpp

clean:
	rm -f $(TARGET) $(OBJS)