#include "hash.h"
#include "HES.h"
#include <iostream>
#include <format>
#include <string>

int main(void)
{
	std::string str;
	hash<HES> h;

	std::cout << "input: ";
	std::getline(std::cin, str);

	std::cout << std::format("{:x}\n", h.do_hash(str));

	return 0;
}
