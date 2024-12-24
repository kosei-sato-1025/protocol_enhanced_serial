#include "mbed.h"
#include "PESerial.h"
#include "QEI.h"

Serial serial(USBTX, USBRX);
PESerial pc(serial);
QEI encoder(p9,p10,NC,624,QEI::X4_ENCODING);

float enc[1];
unsigned char st[4]={0xee, 0xfe, 0x33, 0x55};

int main(){
	serial.baud(9600);
	PEMessage msg;
	while(true){
		enc[0]=(encoder.getPulses())/1000;
		if(pc.Read(msg)){
			pc.Write(msg);
		}
	}
}
