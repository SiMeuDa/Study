#include "HES.h"
#include "DES.h"
#include <cstdint>
#include <cstring>

HES::HES():des_ptr(nullptr) {	des_ptr = new DES(IV);  }

HES::~HES()
{
	if(des_ptr != nullptr)
	{
		delete des_ptr;
		des_ptr = nullptr;
	}
}

uint64_t HES::encrypt(uint64_t input, size_t bit_len, bool isLast)
{
	uint8_t result[8] = {};
	uint8_t cipher_result[8] = {};

	if(isLast)
		input |= 1ULL << (64 - (bit_len % 64));
	
	des_ptr->store64(input, result);

	des_ptr->chg_key(result);

	des_ptr->cipher(IV, IV);
	
	for(int i = 0; i < 8; i++)
		IV[i] ^= result[i];

	return des_ptr->load64(IV);

}
