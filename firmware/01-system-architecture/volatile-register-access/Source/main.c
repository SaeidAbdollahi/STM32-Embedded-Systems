#include <stdint.h>

#define SRAM_ADDRESS 0x20000000U

int main()
{
	uint32_t value = 0;
	uint32_t volatile *p = (uint32_t*)0x20000000U;
	
	while(1)
	{
		value = *p;
		if(value)
			break;
	}
	
	while(1)
	{
		
	}
		
	return 0;
}


