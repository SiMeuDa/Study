#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int test(int*, char*);

int main(void)
{
	int i_key;
	char* s_key;

	i_key = 12;
	s_key = NULL;


	if(test(&i_key, s_key) != 0)
	{
		fprintf(stderr, "[SYSTEM]: FAIL\n");
		free(s_key);
		return -1;
	}
	
	printf("[SYSTEM]: SUCCESS\n");
	
	free(s_key);
	return 0;
}


int test(int* key, char* msg)
{
	//if null string come first, msg is null -> it is always true
	if((strlen(msg) > 10) || msg == NULL)
		return -1;
	else
		return 0;
}
