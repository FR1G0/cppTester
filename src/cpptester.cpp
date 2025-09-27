// WARN: THIS FILE SHOULDN'T BE TOUCHED

#include "tests.cpp"

#define TEST int_function_testing
unsigned int GLOBAL_COUNT{}, GLOBAL_PASSED{}; 

// OverWrites the test on test/test_name/input.txt
// WARN: previous tests will be lost
void write_test(std::string& test_name, std::ostringstream& outputCaptured) {
	std::ofstream file("test/"+test_name+"/output.txt", std::ios::app);
	if(file.is_open()) {
		file<<outputCaptured.str();
	}
	file.close();
}

//	WARN: what if output doesn't complete the entire test? (i.e. finishes half way and all the answers are correct)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
bool is_equal_streams(std::fstream& test_input_file, std::ostringstream& output,std::string& test_name, int test_case, unsigned int& linecount, std::ostringstream& error_output) {
	std::string inputLine, outputLine;
	std::stringstream outputReader(output.str());
	bool result = true;
	while(std::getline(outputReader,outputLine,'\n') && std::getline(test_input_file,inputLine,'\n')) {
		if(outputLine!=inputLine) {
			#ifdef error_log
				error_output
				<<"  \033[31;1m__________________________________________________________\n"
				<<u8"  !!! FAILED\033[0m\033[31;1m TEST CASE "<<test_case<<" ("<<test_name<<") on line "<<linecount<<'\n'
				<<"\033[0m\033[31;5m  output:  \t"<<outputLine<<" \\n\n"
				<<"  expected:\t"<<inputLine<<" \\n\n"
				<<"\033[0m";
			#endif
			result = false;
		} 
		linecount++;
	}
	return result;
}
#pragma GCC diagnostic pop

unsigned int int_function_testing(std::string test_name, void (*func)(std::istream&,std::ostream&), bool override_tests = false) {
	unsigned int test_count{};
	std::string path = "test/"+test_name;
	if(override_tests) {
		std::ofstream file(path+"/output.txt");
		if(file.is_open()) { file<<"";}
		file.close();
	}
	std::fstream file_input(path+"/input.txt");
	std::fstream file_output(path+"/output.txt");
	std::ostringstream outputCapture, error_output;

	file_input>>test_count;
	GLOBAL_COUNT += test_count;
	unsigned int tot_tests(test_count), passed=0;
	unsigned int linecount{};
	while(test_count--) {
		func(file_input,outputCapture);
		if(is_equal_streams(file_output, outputCapture, test_name, tot_tests-test_count,linecount,error_output)) 
			passed++;

		if(override_tests)
			write_test(test_name, outputCapture);

		// std::cout<<outputCapture.str(); 

		outputCapture.str("");
		outputCapture.clear();
	}
	GLOBAL_PASSED += passed;

	file_input.close();
	file_output.close();
	std::string left_behind{};
	std::cout<<"- "<<test_name<<' ';
	std::cout<<"[\033["<<(passed==tot_tests?"92":"31")<<";1m"<<passed<<"/"<<tot_tests<<" test cases\033[0m]";
	if(override_tests) {
		std::cout<<u8" \033[33;5m! OVERWRITTEN TESTS\033[0m\n";
		return tot_tests;
	}
	if(passed==tot_tests) {
		std::cout<<u8" \033[92;1m✓ PASSED\033[0m\n";
		return passed;
	} else {
		std::cout<<u8" \033[31;1m✗ FAILED\033[0m\n";
		#ifdef error_log
		std::cout<<error_output.str()<<'\n';
		#endif
		return 0;
	}
	return 0;
}
