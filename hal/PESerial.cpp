/*
 * PESerial.cpp
 *
 *  Created on: 2024/12/8
 *      Author: K.Sato
 *      version: 1.0
 */
#include "PESerial.h"

bool PESerial::encode(const PEMessage& msg, unsigned char* output) {
        if (msg.length > 63) return 0; // 長さが63を超える場合はエラー

        output[0] = msg.id;

        // 型コードに基づくデータサイズ計算とコピー
        if (msg.type_code == 'B') {
            output[1] = msg.length << 2 | 0b01; 
            for (int i = 0; i < msg.length; ++i) {
                output[2 + i] = msg.data.charData[i];
            }
            output[2 + msg.length] = '\n'; // 終端文字

        } else if (msg.type_code == 'i') {
            output[1] = msg.length << 2 | 0b10; 

            for (int i = 0; i < msg.length; ++i) {
                int value = msg.data.intData[i];
                output[2 + i * 4] = (value >> 24) & 0xFF;
                output[2 + i * 4 + 1] = (value >> 16) & 0xFF;
                output[2 + i * 4 + 2] = (value >> 8) & 0xFF;
                output[2 + i * 4 + 3] = value & 0xFF;
            }
            output[2 + msg.length*4] = '\n'; // 終端文字

        } else if (msg.type_code == 'f') {
            output[1] = msg.length << 2 | 0b11; 
            for (int i = 0; i < msg.length; ++i) {
                int value = *(int*)(&msg.data.floatData[i]);
                output[2 + i * 4] = (value >> 24) & 0xFF;
                output[2 + i * 4 + 1] = (value >> 16) & 0xFF;
                output[2 + i * 4 + 2] = (value >> 8) & 0xFF;
                output[2 + i * 4 + 3] = value & 0xFF;
            }  
            output[2 + msg.length*4] = '\n'; // 終端文字
        } else {
            return 0; // 無効な型コード
        }
        return 1; // パケット全体の長さ
    }
    
bool PESerial::decode(const unsigned char* input, PEMessage& msg) {
        msg.id = input[0];
        msg.length = input[1] >> 2;
        char typeCode = input[1] & 0b11;

        if (typeCode == 0b01) { // char
            msg.type_code = 'B';
            for (int i = 0; i < msg.length; ++i) {
                msg.data.charData[i] = input[2 + i];
            }
        } else if (typeCode == 0b10) { // int
            msg.type_code = 'i';
            for (int i = 0; i < msg.length; ++i) {
                msg.data.intData[i] =
                    (input[2 + i * 4] << 24) |
                    (input[2 + i * 4 + 1] << 16) |
                    (input[2 + i * 4 + 2] << 8) |
                    (input[2 + i * 4 + 3]);
            }
        } else if (typeCode == 0b11) { // float
            msg.type_code = 'f';
            for (int i = 0; i < msg.length; ++i) {
                int temp =
                    (input[2 + i * 4] << 24) |
                    (input[2 + i * 4 + 1] << 16) |
                    (input[2 + i * 4 + 2] << 8) |
                    (input[2 + i * 4 + 3]);
                msg.data.floatData[i] = *((float*)(&temp));
            }
        } else {
            msg.data.charData[0] = '\0'; // 無効な型
            msg.type_code = 0;
            return 0;
        }

        return 1;
    }

#ifdef MBED
MBED_PESerial::MBED_PESerial(Serial &_serial):serial(_serial){
    input_index = 0;
    input_length = 255;
}

bool MBED_PESerial::write(const PEMessage& msg){
    unsigned char output[255];
    if(PESerial::encode(msg, output) != 1){
        return 0;
    }
    int output_index = 0;
    int output_lenght = msg.type_code == 'B' ? msg.length + 2 : (msg.length * 4) + 2
    for (output_index; output_index<=output_lenght; output_index++){
        serial.putc(output[output_index]);
    }
}

bool MBED_PESerial::read(PEMessage& msg){
    while(1){
        if(serial.readable()){
            input[input_index] = serial.getc();
            if(input[input_index]=='\n' and input_index == input_length){
                input_index = 0;
                input_length = 255;
                PESerial::decode(input, msg);
                return 1;
            }
            else if(input_index == 1){
                input_length = (input[1] & 0b11) == 0b01 ? (input[1]>>2) + 2 : (input[1]>>2)*4 + 2
            }
            else if(input_index >= input_length){
                input_index = 0;
                input_length = 255;
                return 0;
            }
            else{
                input_index++;
            }
        }
        else{
            return 0;
        }
    }
}
#endif

#ifdef HAL
HAL_PESerial::HAL_PESerial(UART_HandleTypeDef *_huart){
    huart = _huart;
    output_size = 0;
    input_size = 0;
}

bool MBED_PESerial::Transmit(const PEMessage& msg){
    if(PESerial::encode(msg, output) != 1){
        return 0;
    }
    output_size = 0;
    while(1){
        HAL_UART_Transmit(&huart, &output[output_size], 1, 100);
        if(output[output_size] == '\n'){
            return 1;
        }
        else if(output_size >= 255){
            return 0;
        }
        else{
            output_size++;
        }
    }
}

bool HAL_PESerial::Receive(PEMessage& msg){
    while(1){
        if(HAL_UART_Receive(&huart, &input[input_size] , 1, 3000)){
            if(input[input_size]=='\n'){
                input_size = 0;
                PESerial::decode(input, msg);
                return 1;
            }
            else if(input_size >= 255){
                return 0;
            }
            else{
                input_size++;
            }
        }
        else{
            return 0;
        }
    }
}

HAL_PESerial_IT::HAL_PESerial_IT(UART_HandleTypeDef *_huart){
    huart = _huart;
    output_size = 0;
    input_size = 0;
}

bool MBED_PESerial_IT::Transmit_IT(const PEMessage& msg, UART_HandleTypeDef *_huart){
    if( _huart == huart){
        if(PESerial::encode(msg, output) != 1){
            return 0;
        }
        output_size = 0;
        while(1){
            if(output[output_size] == '\n'){
                break;
            }
            else if(output_size >= 255){
                return 0;
            }
            else{
                output_size++;
            }
        }
        HAL_UART_Transmit_IT(&huart, output, output_size);
        return 1;
    }
    else{
        return 0;
    }
}

bool HAL_PESerial_IT::Receive_IT(PEMessage& msg, UART_HandleTypeDef *_huart){
    if(_huart == huart){
        HAL_UART_Receive_IT(&huart, &input[input_size] , 1)
        if(input[input_size]=='\n'){
            input_size = 0;
            PESerial::decode(input, msg);
            return 1;
        }
        else if(input_size >= 255){
            return 0;
        }
        else{
            input_size++;
        }
    }
    else{
        return 0;
    }
}
#endif