#include "mbed.h"
#include "PESerial.h"
#include "QEI.h"
#include "general_lib.h"

Serial serial(USBTX, USBRX);
PESerial pc(serial);
QEI encoder(p28,p27,NC,0,QEI::X4_ENCODING);

int enc[1];

int main(){
	serial.baud(115200);
	PEMessage msg;
	while(true){
		AdjustCycle(10000);

		enc[0]=encoder.getPulses();
		pc.write(PEMessage(0x01, enc, 1));

		if(pc.read(msg)){
			pc.write(msg);
		}
	}
}
