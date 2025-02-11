#include "mbed.h"
#include "PESerial.h"
#include "general_lib.h"

PESerial pc(USBTX, USBRX, 115200);

int main()
{
	PEMessage msg;
	while (true)
	{
		AdjustCycle(10000);

		if (pc.Read(msg))
		{
			pc.Write(msg);
		}
	}
}
