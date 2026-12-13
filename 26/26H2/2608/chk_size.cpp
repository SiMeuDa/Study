#include <iostream>
#include <string>
#include <vector>
#include <cstdint>
using namespace std;

int main()
{
	string str;

	cout << "uint8_t: " << sizeof(uint8_t) << endl;
	cout << "char : " << sizeof(char) << endl;

	cout << "input: ";
	cin >> str;

	vector<uint8_t> msg(str.length());

	for(size_t i = 0; i < str.length(); i++)
	{
		msg[i] = static_cast<uint8_t>(str[i]);
	}

	for(auto k : msg)
		cout << k;
	cout << endl;

	return 0;

}
