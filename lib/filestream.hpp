/**
 *	Library written by FR1G0, used to ease developing
 */
#pragma once
#include<iostream>
#include<fstream>
#include<dirent.h>
#include<string.h>

class File {
private:
		const char* filepath;
public:
	File(const char* path) : 
		filepath(path)
	{}

	void read();
	void writeAppend(std::string content);

	std::string getStr();
	~File();
};

class Dir {
private:
	const char* dirpath;
public:
	Dir(const char* dir) : dirpath(dir) {}

	void ls();
	~Dir() {}
};

// PERF: not optimized (makes an uncessary copy)
std::string File::getStr() {
	std::string contents;
	std::ifstream ifile(this->filepath);
	if(ifile.is_open()){
		std::string line;
		while(std::getline(ifile,line)) 
			contents += line;
		ifile.close();
	}
	return contents;
}

void File::read() {
	std::ifstream ifile(this->filepath);
	if(ifile.is_open()) {
		std::string line;
		while(std::getline(ifile,line))
			std::cout<<line;
		ifile.close();
	}
	std::cout<<std::endl;
}

void File::writeAppend(std::string content) {
	std::ofstream ofile(this->filepath,std::ios::app);
	if(ofile.is_open()) {
		ofile << content;
		ofile.close();
	}
}

File::~File() { }

void Dir::ls() { }
