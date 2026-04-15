CXX       := g++
CXXFLAGS  := -std=c++17 -Wall -Wextra -Wpedantic -Werror -O2
LDFLAGS   :=

SRC_LIB   := Formatting.cpp LogProcessing.cpp
HDRS      := Formatting.h LogProcessing.h

APP       := log_analyzer
TESTS     := log_analyzer_tests

.PHONY: all clean run test grade extra

all: $(APP) $(TESTS)

$(APP): main.o $(SRC_LIB:.cpp=.o)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

$(TESTS): main_tests.o $(SRC_LIB:.cpp=.o)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

%.o: %.cpp $(HDRS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(APP)
	./$(APP)

test: $(TESTS)
	./$(TESTS)

grade: $(TESTS)
	./$(TESTS) -grade

# Extra credit build (prints "Most frequent route" in the summary)
extra: CXXFLAGS += -DENABLE_EXTRA_CREDIT
extra: clean all

clean:
	rm -f *.o $(APP) $(TESTS)
