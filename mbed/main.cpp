
#include "mbed.h"
#include "PESerial.h"
#include "general_lib.h"

PESerial pc(USBTX, USBRX, 115200);

void RxIRQ(){
	PEMessage msg;
	pc.Read(msg);
	pc.Write(PEMessage(msg));
}

int main()
{
	pc.Attach(RxIRQ);
	while (true)
	{
		AdjustCycle(10000);
		int data[1]={1};
		pc.Write(PEMessage(2, data, 1));
		pc.Detach();
	}
}
