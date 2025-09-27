# CppTester - FR1G0
[![Status](https://img.shields.io/badge/linux-red.svg)](https://shields.io/)
[![Status](https://img.shields.io/badge/in_development-orange.svg)](https://shields.io/)
[![Cpp](https://img.shields.io/badge/g++-blue.svg)](https://shields.io/)
[![make](https://img.shields.io/badge/make-green.svg)](https://shields.io/)
<br>
CLI C++ Language Testing Framework which uses the input & output streams of the C++ language
![preview of output](assets/images/preview1.png "Console Output example")

## How does it work?
Given a test called **testname**, the testing framework works by reading input from a file `test/testname/input.txt` which funnels it to a function declared as `void testname(std::istream&, std::ostream&)` and compare the expected output from another file called `test/testname/output.txt`

## Requirements
- **g++** – GNU Compiler Collection (C++ compiler)
- **make** – Tool used for automating compilation
- **valgrind** – (optional) Tool for debugging memory management errors

## Getting Started
### Creating a new test
1) Create a directory inside `test/testname` where **testname** is any name (you choose it, but it must be consistent through the following steps)
2) Create 2 files called exactly **input.txt** and **output.txt** inside your newly created folder `test/testname`.
3) Inside `src/tests.cpp` declare your test in the following format
```cpp
void func_testname(std::istream& is,std::ostream& os) {
    // write the body of your test,
    // instead of cin>>     use is>>
    // instead of cout<<    use os<<
}
```
4) Declare & call your test inside `src/main.cpp`
```cpp
int main() {
	TEST("testname",func_testname); 
	
	return 0;
}
```
4) Fill the file input.txt with the keyboard input (ascii plaintext) you want to funnel through your function <br><span style="color:red">IMPORTANT:</span> the first line must contain a numer (e.g. 13) which is the number of test cases, then follows the plaintext input you want to funnel to the function
5) Fill the file output.txt with the output you expect your function to give
6) Done, you can run the test 

### Executing the test
Executing the tests requires the `make` command, here are a couple of make commands you can use:
* `make -B test` compiles and runs the tests
* `make -B retest` retests **without** compiling the code
* `make -B errors` compiles and runs the test + verbose errors 
* `make -B print` compiles and runs the test + shows your output on terminal only `print()`
* `make -B printerrors` compiles and runs the test + verbose errors + shows your output on terminal only `print()`
