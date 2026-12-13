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
	uint8_t result = 0;
	uint16_t AB = 0;
	uint16_t Ab = static_cast<uint16_t>(A), aB = static_cast<uint16_t>(B);
        constexpr uint16_t C = 0x011B;

	//polynomial multiply
	for(std::size_t i = 0; i < 8; i++)
	{
		if(aB & 0x01u)
			AB ^= Ab;

		Ab <<= 1;
		aB >>= 1;
	}

	//polynomial divide with C(GF(2^8) standard polynomial)

	for(std::size_t i = 0; i < 8; i++)
		if(AB & (0x0001u << (15 - i)))
			AB ^= static_cast<uint16_t>(C << (7 - i));
	
	return static_cast<uint8_t>(AB);
}

uint8_t inverse(uint8_t A)
{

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
	return 0;
}
