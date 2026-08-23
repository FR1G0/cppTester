#include<fstream>
#include<vector>
#include<iomanip>
#include<sstream>
#include<iostream>

// NOTE: you can use print(); instead of cout<< to toggle terminal-printing (without compromising the tests use "make -B debug"
#ifndef user_output
	#define print(var) std::cout<<var
#elif
	#define print(var) 
#endif

//	example
void test_is_even(std::istream& is,std::ostream& os) {
	int val{};
	is>>val;
	if(val%2==0)
		os<<"EVEN";
	else
		os<<"NOT EVEN";
}

long long fib(int n) {
    if (n <= 1) return n;
    long long a = 0, b = 1;
    for (int i = 0; i < n; ++i) {
        long long temp = a;
        a = b;
        b = temp + b;
    }
    return a;
}

void test_fibonacci(std::istream& is, std::ostream& os) {
    int n;
    is >> n;
    os << fib(n);
}
