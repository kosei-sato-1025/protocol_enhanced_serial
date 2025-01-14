/*
 * PESerial.cpp
 * 
 *  Created on: 2024/12/8
 *      Author: K.Sato
 *      version: 2.0
 */

#include "PESerial.h"

/**
 * @brief コンストラクタ
 */
PESerial::PESerial(Serial &_serial) : serial(_serial){}

/**
 * @brief 
 */
bool PESerial::write_row_data(const unsigned char* output, int output_length) {
    for(int i; i<output_length; i++){
        if(output[i] == ESC){
            serial.putc(ESC);
            serial.putc(ESC_ESC);
        }
        else if(output[i] == END){
            serial.putc(END);
            serial.putc(ESC_END);
        }
        else{
            serial.putc(output[i]);
        }
    }
    serial.putc(END);
    return true;
}

/**
 * @brief
 */
int PESerial::read_row_data(unsigned char* input) {
    while (serial.readable()) {
        input_buf[input_sp] = serial.getc();

        // 終端処理
        if (input_buf[input_sp] == END) { // データ長を計算
            int temp_sp = input_sp;
            input_sp = 0;
            input = input_buf;
            return temp_sp + 1;
        }

        // エスケープ処理
        else if (input_buf[input_sp] == ESC) {
            escape_mode = 1;
        }
        
        else if (input_buf[input_sp] == ESC_END && escape_mode == 1) {
            input_buf[input_sp] == END;
        }

        else if (input_buf[input_sp] == ESC_ESC && escape_mode == 1) {
            input_buf[input_sp] == ESC;
        }

        else if(escape_mode == 1){
            escape_mode == 0;
            input_sp = 0;
            return false;
        }

        // その他
        else {
            if(input_sp >= MAX_LEN-1){
                input_sp = 0;
                return false;
            }

            input_sp++;
        }
    }
    return false;
}

/**
 * @brief 
 */
bool PESerial::write(const PEMessage& msg) {
    if (msg.length > 63) return false; // 最大長を超える場合はエラー

    unsigned char output[256];
    switch (msg.type_code) {
        case 'B': // char型
            output[1] = 0b01;
            std::memcpy(&output[2], msg.data.charData, msg.length);
            break;
        case 'i': // int型
            output[1] = 0b10;
            for (int i = 0; i < msg.length; ++i) {
                int value = msg.data.intData[i];
                for (int j = 0; j < 4; ++j) {
                    output[2 + i * 4 + j] = (value >> (24 - j * 8)) & 0xFF;
                }
            }
            break;
        case 'f': // float型
            output[1] = 0b11;
            for (int i = 0; i < msg.length; ++i) {
                int value = *(int*)(&msg.data.floatData[i]);
                for (int j = 0; j < 4; ++j) {
                    output[2 + i * 4 + j] = (value >> (24 - j * 8)) & 0xFF;
                }
            }
            break;
        default:
            return false; // 無効な型コード
    }
    output[0] = msg.id; // ID設定
    output[1] |= msg.length << 2;
    int output_length = 2 + msg.length * ((msg.type_code == 'B') ? 1 : 4);
    return write_row_data(output, output_length);
}

/**
 * @brief 
 */
bool PESerial::read(PEMessage& msg) {
    unsigned char input[256];
    int input_length = read_row_data(input);
    if(input_length <=2){
        return false;
    }

    int id = input[0];
    int length = input[1] >> 2;
    unsigned char typeCode = input[1] & 0b11;

    if (input_length != 2 + length * ((typeCode==0b01) ? 1 : 4)){
        return false;
    }

    switch (typeCode) {
        case 0b01: // char型
            msg.type_code = 'B';
            std::memcpy(msg.data.charData, &input[2], length);
            break;
        case 0b10: // int型
            msg.type_code = 'i';
            for (int i = 0; i < length; ++i) {
                msg.data.intData[i] = (input[2 + i * 4] << 24) |
                                      (input[2 + i * 4 + 1] << 16) |
                                      (input[2 + i * 4 + 2] << 8) |
                                      input[2 + i * 4 + 3];
            }
            break;
        case 0b11: // float型
            msg.type_code = 'f';
            for (int i = 0; i < length; ++i) {
                int temp = (input[2 + i * 4] << 24) |
                           (input[2 + i * 4 + 1] << 16) |
                           (input[2 + i * 4 + 2] << 8) |
                           input[2 + i * 4 + 3];
                msg.data.floatData[i] =  *((float*)(&temp));
            }
            break;
        default:
            return false; // 無効な型コード
    }
    msg.id = id;
    msg.length = length;
    return true;
}
