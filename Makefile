CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude

scheduler: src/main.cpp src/scheduler.cpp include/scheduler.h
	$(CXX) $(CXXFLAGS) src/main.cpp src/scheduler.cpp -o $@

clean:
	rm -f scheduler

test: scheduler
	bash tests/run_tests.sh
