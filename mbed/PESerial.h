/*
 * PESerial.h
 *
 *  Created on: 2024/12/8
 *      Author: K.Sato
 *      version: 1.0
 */

#ifndef PESERIAL_H_
#define PESERIAL_H_

#include <cstring> // std::memcpy
#include "mbed.h"

struct PEMessage {
    PEMessage(){
    }
    PEMessage(unsigned char _id, unsigned char*  _charData, int _length){
        id = _id;
        std::memcpy(data.charData, _charData, _length);
        length = _length;
        type_code = 'B';
    }
    PEMessage(unsigned char _id, int*  _intData, int _length){
        id = _id;
        std::memcpy(data.intData, _intData, _length * sizeof(int));
        length = _length;
        type_code = 'i';
    }
    PEMessage(unsigned char _id, float*  _floatData, int _length){
        id = _id;
        std::memcpy(data.floatData, _floatData, _length * sizeof(float));
        length = _length;
        type_code = 'f';
    }
    void SetMessage(unsigned char _id, unsigned char*  _charData, int _length){
        id = _id;
        std::memcpy(data.charData, _charData, _length);
        length = _length;
        type_code = 'B';
    }
    void SetMessage(unsigned char _id, int*  _intData, int _length){
        id = _id;
        std::memcpy(data.intData, _intData, _length * sizeof(int));
        length = _length;
        type_code = 'i';
    }
    void SetMessage(unsigned char _id, float*  _floatData, int _length){
        id = _id;
        std::memcpy(data.floatData, _floatData, _length * sizeof(float));
        length = _length;
        type_code = 'f';
    }
    unsigned char id;
    union {
        unsigned char charData[64];   // 'B' の場合: 最大64個のunsigned char
        int intData[64];     // 'i' の場合: 最大64個のint
        float floatData[64]; // 'f' の場合: 最大64個のfloat
    } data;
    int length;
    char type_code; // 型コード: 'B', 'i', 'f'
};

class PESerial{
public:
    PESerial(Serial &serial);
    // 書き込みメソッド
    bool Write(const PEMessage& msg);
    // 読み込みメソッド
    bool Read(PEMessage& msg);
private:
    static bool Encode(const PEMessage& msg, unsigned char* output);
    static bool Decode(const unsigned char* input, PEMessage& msg);
    Serial& serial;
    unsigned char input_buffer[256];
    int input_buffer_index; //今input配列の何番目を指すか
    int input_expected_length; //受信すべき長さ
};

#endif
