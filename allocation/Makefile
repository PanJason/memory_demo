CXX := g++
CXXFLAGS := -Wall -Wextra -O2 -std=c++17
LDFLAGS :=
TARGETS := allocation_anon allocation_mixed
OBJS := $(TARGETS:%=%.o)

.PHONY: all clean

all: $(TARGETS)

allocation_anon: allocation_anon.o
	$(CXX) $(LDFLAGS) -o $@ $^

allocation_mixed: allocation_mixed.o
	$(CXX) $(LDFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGETS)
