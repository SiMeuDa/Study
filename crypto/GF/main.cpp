#include <iostream>
#include <cstdint>
#include <string>
#include <string_view>
#include <limits>
using namespace std;

bool hex_input(uint8_t& val)
{
	std::string str;

	std::cin >> str;
	if((str.find("0x") != 0) || (str.length() != 4))
		return false;
	
	char hex[16] = {
	'0', '1', '2', '3',
	'4', '5', '6', '7',
	'8', '9', 'A', 'B',
	'C', 'D', 'E', 'F'
	};

	val = 0;
	
	for(std::size_t i = 2; i < str.length(); i++){
		for(std::size_t j = 0; j < 16; j++){
			if(str[i] == hex[j]){
				if(j < 10)
					val |= (hex[j] - '0') << (4 * (str.length() - 1 - i));
				else
					val |= (hex[j] - 'A' + 10) << (4 * (str.length() - 1 - i));
				break;
	}}}
	
	return true;
}

void hex_print(uint8_t val)
{
	uint8_t arr[2];
	char hex[16] = {
	'0', '1', '2', '3',
	'4', '5', '6', '7',
	'8', '9', 'A', 'B',
	'C', 'D', 'E', 'F'
	};

	arr[0] = (val & 0xF0) >> 4;
	arr[1] = val & 0x0F;

	cout << "0x" << hex[arr[0]] << hex[arr[1]] << endl;
}

uint8_t multiply(uint8_t A, uint8_t B)
{
	uint16_t AB = 0;
	uint16_t a = static_cast<uint16_t>(A), b = static_cast<uint16_t>(B);
        constexpr uint16_t C = 0x011B;

	//polynomial multiply
	for(std::size_t i = 0; i < 8; i++)
	{
		if(b & 0x01u)
			AB ^= a;

		a <<= 1;
		b >>= 1;
	}

	//polynomial divide with C(GF(2^8) standard polynomial)
	for(std::size_t i = 0; i < 8; i++)
		if(AB & (0x0100u << (7 - i)))
			AB ^= static_cast<uint16_t>(C << (7 - i));
	
	return static_cast<uint8_t>(AB);
}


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


int main(int argc, char* argv[])
{
	std::string ty;
	uint8_t A = 0, B = 0;

	cout << "=====================================" << endl;
	cout << "\tGalosis Field(GF(2^8))" << endl;
	cout << "=====================================" << endl << endl;

	do{
		cout << "A:\t\t";
		if(!hex_input(A)){
			cerr << "invalid input" << endl;
			continue;
		}

		cout << "B:\t\t";
		if(!hex_input(B)){
			cerr << "invalid input" << endl;
			continue;
		}
	
		cout << "add:\t\t";
	        hex_print(A ^ B);

		cout << "multiply:\t";
	       	hex_print(multiply(A, B));

		cout << "inverse(A):\t";
		hex_print(inverse(A));

		cout << "inverse(B):\t";
		hex_print(inverse(B));

		cout << "Try again?...(y/n)" << endl;
		cin >> ty;
		if((ty.find("n") == 0) or (ty.find("N") == 0))
			break;
	}while(true);

	for(uint8_t i = 1; i < 0xFF; ++i){
		if(multiply(i, inverse(i)) != 0x01){
			std::cerr << "invalid inverse logic(" << static_cast<int>(i) << ")" << std::endl;
			break;
	}}
	return 0;
}
