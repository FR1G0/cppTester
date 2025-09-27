/**
 *	Library written by FR1G0, used to ease developing
 */
#pragma once
#include<iostream>
#include<string.h>
#include<math.h>

#define debug(var) std::cout<<"debug: "<<var<<std::endl;
#define print(content) std::cout<<content<<std::endl;


namespace strUtils {
	size_t find(const std::string& str,const char c, size_t from = 0) {
		size_t size = str.size();
		for(size_t pos=from; pos<size; pos++)
			if(str[pos]==c)
				return pos;
		return -1;
	}

	size_t findrev(const std::string& str, const char c,int from) {
		for(size_t i=from; i>=0; i--) {
			if(str[i]==c)
				return i;
		}
		return -1;
	}

	void printIndex(std::string str) {
	  	size_t size = str.size();
		for(size_t i=0; i<size; i++)
			std::cout<<" "<<i;
		std::cout<<"\n";
		for(size_t i=0; i<size; i++) {
			std::cout<<" "<<str[i];
			for(int j=0; j<floor(i/10); j++)
				std::cout<<" ";
		}
		std::cout<<std::endl;
	}

	void cleanString(std::string& str) {
		size_t spaceCount = 0, size = str.size();
		for(size_t i=0; i<size; i++) {
			if(str[i]<33&&str[i]!='\0') { // triggered found space
				size_t pos = i+1; // 2 + 1 = 3
				while(str[pos]<33&&str[pos]!='\0'&&pos<size) { // search for first char
					++pos;
				}
				str[i] = str[pos];
				str[pos] = ' ';
			}
		}
		// FIX: resize not working f
		str.resize(size-spaceCount);
	}
}
