#include "mbed.h"
#include "PESerial.h"
#include "general_lib.h"

PESerial pc(USBTX, USBRX, 921600);

void PCRxIrq(){
	PEMessage msg;
	if(pc.Read(msg)){
		pc.Write(msg);
	}
}

int main()
{
	pc.Attach(PCRxIrq);

	while (true)
	{
		AdjustCycle(10000);
	}
}
