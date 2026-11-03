#ifndef HASH_H
#define HASH_H
#include "HES.h"
#include <filesystem>
#include <fstream>
#include <string>

template <typename hs>
class hash{
private:
	hs hash_cons;
	std::ifstream fin;

public:
	hash() = default;
	explicit hash(const hs& h) : hash_cons(h){}
	~hash() {}
	uint64_t do_hash(std::filesystem::path p)
	{
		bool eof = false;
		uint64_t data = 0, result;
		if(std::filesystem::exists(p) & std::filesystem::is_regular_file(p) != true)
			return 0;
		
		fin.open(p, std::ios::binary);
		if(fin.is_open() != true)
			return 0;

		while(!eof)
		{
			fin.read(reinterpret_cast<char*>(&data), sizeof(data));
			eof = fin.eof();

			result = hash_cons.encrypt(data, static_cast<size_t>(fin.gcount()), eof);
		}
		
		return result;
	}

	uint64_t do_hash(std::string str)
	{
		uint64_t data = 0, result;

		size_t len = str.length();
		size_t bit_len = 0;
		bool isLast = false;

		for(size_t i = 0; i < len; i+= 8)
		{
			data = 0;
			bit_len = 0;
			for(size_t j = 0; j < 8; j++)
			{
				if(i + j >= len){
					isLast = true;
					break;
				}
				data |= static_cast<uint64_t>(str[i + j]) << 8 * (7 - j);
				bit_len += 8;
			}

			result = hash_cons.encrypt(data, bit_len, isLast);
				
		}

		return result;
	}
};

#endif
