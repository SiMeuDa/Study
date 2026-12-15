#include <array>
#include <iostream>
#include <cstdint>

uint16_t multiply(uint16_t A, uint16_t B)
{
	constexpr uint32_t C = 0x0000011B;
	uint32_t AB = 0, a = static_cast<uint32_t>(A), b = static_cast<uint32_t>(B);

	for(std::size_t i = 0; i < 16; i++)
	{
		if(b & 0x01u)
			AB ^= a;
		a <<= 1;
		b >>= 1;
	}

	for(std::size_t i = 0; i < 24; i++)
		if(AB & (0x00000100u << (23 - i)))
			AB ^= static_cast<uint32_t>(C << (23 - i));

	return static_cast<uint16_t>(AB);
}

uint8_t inverse(uint8_t A)
{
	if(A == 0)
		return 0;
    	
	constexpr uint16_t C = 0x011B;
	// r[0] = m(x), r[1] = a(x)
	// t[0] = 0, t[1] = 1
	uint16_t r[3] = {C, static_cast<uint16_t>(A), 0};
       	uint16_t t[3] = {0, 1, 0};
	uint16_t p = 0;

	uint8_t shift[3] = {0, 0, 0};

    
	// Extended Euclidean Algorithm
	while(r[1] != 0)
    	{
	    	// r[2] = r[0] mod r[1]
		r[2] = r[0];
		p = 0;

		// Polynomial division
		while(r[2] != 0)
	       	{
			int degree[2] = {-1, -1};

		       	// Calculate degree of r[2]
	    		for(int i = 15; i >= 0; i--)
			   	if(r[2] & (1u << i)){
					degree[0] = i;
		     			break;
			       	}

	    		// Calculate degree of r[1]
	    		for(int i = 15; i >= 0; i--)
				if(r[1] & (1u << i)){
		    			degree[1] = i;
		    			break;
				}
        
		    	// Stop if degree(r[2]) < degree(r[1])
	    		if(degree[0] < degree[1])
				break;

	    		shift[2] = degree[0] - degree[1];


	    		// Update remainder and quotient
	    		r[2] ^= (r[1] << shift[2]);
	    		p ^= (1u << shift[2]);
		}


		// t[2] = t[0] + p(x) * t[1]
		t[2] = t[0] ^ multiply(p, t[1]);

        
		// Update values
		t[0] = t[1];
		t[1] = t[2];
	
		r[0] = r[1];
		r[1] = r[2];
	}


    
	// Check GCD
	if(r[0] != 0x01)
    	    return 0;

	return static_cast<uint8_t>(t[0]);
}


void set_table(std::array<uint8_t, 256>& S_table)
{

	auto rotl = [](uint8_t val, int n) -> uint8_t{ 
		return (((val << n) | (val >> (8 - n))) & 0xFF);
	};

	for(int i = 0; i < 256; i++){
		uint8_t inv = inverse(static_cast<uint8_t>(i));
		S_table[i] = inv ^ rotl(inv, 1) ^ rotl(inv, 2) 
			^ rotl(inv, 3) ^ rotl(inv, 4) ^ 0x63;
	}
}
	

int main(void)
{
	std::array<uint8_t, 256> arr{};
	set_table(arr);

	int a = 10;

	std::cout << a << std::endl;

	return 0;
}
