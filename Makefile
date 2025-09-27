CPPFILE = main.cpp
CPP_VERSION = -std=c++17
CXXFLAGS = -Wall -Wextra -fsanitize=address,leak,undefined -g $(CPP_VERSION)
SRC_DIR = src
DEBUG_DIR = build/debug
RELEASE_DIR = build/release

watermark: logo.txt
	@printf "\033[95;1;2m"
	@cat logo.txt
	@printf "\033[0m"

# NOTE: compiling part
compile: $(SRC_DIR)/$(CPPFILE)
	@echo -e "\033[93;1;4mCppTester COMPILING ( $(CXXFLAGS) )\033[0m";  
	@g++ $(SRC_DIR)/$(CPPFILE) $(CXXFLAGS) -std=c++17 -o $(DEBUG_DIR)/main

run: $(DEBUG_DIR)/main
	./$(DEBUG_DIR)/main

compile_and_run: compile run

# NOTE: testing part
test: watermark compile 
	@echo -e "\n\033[93;1;4mCppTester TESTING RESULTS:\033[0m\n";  
	@./$(DEBUG_DIR)/main

errors: watermark 
	@echo -e "\033[93;1;4mCppTester COMPILING ( $(CXXFLAGS) )\033[0m";  
	@g++ $(SRC_DIR)/$(CPPFILE) $(CXXFLAGS) -Derror_log -std=c++17 -o $(DEBUG_DIR)/main
	@echo -e "\n\033[93;1;4mCppTester TESTING RESULTS:\033[0m\n";  
	@./$(DEBUG_DIR)/main

print: watermark 
	@echo -e "\033[93;1;4mCppTester COMPILING ( $(CXXFLAGS) )\033[0m";  
	@g++ $(SRC_DIR)/$(CPPFILE) $(CXXFLAGS) -Duser_output -std=c++17 -o $(DEBUG_DIR)/main
	@echo -e "\n\033[93;1;4mCppTester TESTING RESULTS:\033[0m\n";  
	@./$(DEBUG_DIR)/main

printerrors: watermark 
	@echo -e "\033[93;1;4mCppTester COMPILING ( $(CXXFLAGS) )\033[0m";  
	@g++ $(SRC_DIR)/$(CPPFILE) $(CXXFLAGS) -Derror_log -Duser_output -std=c++17 -o $(DEBUG_DIR)/main
	@echo -e "\n\033[93;1;4mCppTester TESTING RESULTS:\033[0m\n";  
	@./$(DEBUG_DIR)/main

retest: build/debug/main
	@echo -e "\n\033[93;1;4mCppTester TESTING RESULTS:\033[0m";  
	./$(DEBUG_DIR)/main

# NOTE: other
performance: debug
	perf stat -d -e task-clock,instructions,cycles,cache-misses ./$(DEBUG_DIR)/main

valgrind: $(SRC_DIR)/$(CPPFILE)
	@rm -rf valgrind.log*
	@g++ src/main.cpp -g $(CPP_VERSION) -o build/debug/main_valgrind
	@valgrind --track-origins=yes --leak-check=full --show-leak-kinds=all --quiet --verbose --log-file=valgrind.log -s ./build/debug/main_valgrind > /dev/null 2>&1
	@echo -e "\nVALGRIND: updated \033[37;1;4mvalgrind.log\033[0m";  
