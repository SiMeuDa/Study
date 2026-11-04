#include "hash.h"
#include "HES.h"
#include <iostream>
#include <format>
#include <string>
#include <string_view>
#include <filesystem>
#include <stdexcept>

int main(void)
{
	std::string str;
	std::string_view file = "file";
	std::filesystem::path p;
	hash<HES> h;

	std::cout << "input: ";
	std::getline(std::cin, str);
	
	std::cout << "output: ";
	if(str == file){
		std::cout << "file path: ";
		std::getline(std::cin, str);
		p = str;
		if(std::filesystem::exists(p))
			std::cout << std::format("{:#X}\n", h.do_hash(p));
		else
			std::cerr << "[ERROR]: Invalid Path" << std::endl;
	}
	else
		std::cout << std::format("{:#X}\n", h.do_hash(str));

	return 0;
}
