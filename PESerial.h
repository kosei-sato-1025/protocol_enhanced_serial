/*
 * PESerial.h
 *
 *  Created on: 2024/12/8
 *      Author: K.Sato
 *      version: 1.0
 */

#ifndef PESERIAL_H_
#define PESERIAL_H_

//#define MBED
//#define HAL

#include <cstring> // std::memcpy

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
    void setMessage(unsigned char _id, unsigned char*  _charData, int _length){
        id = _id;
        std::memcpy(data.charData, _charData, _length);
        length = _length;
        type_code = 'B';
    }
    void setMessage(unsigned char _id, int*  _intData, int _length){
        id = _id;
        std::memcpy(data.intData, _intData, _length * sizeof(int));
        length = _length;
        type_code = 'i';
    }
    void setMessage(unsigned char _id, float*  _floatData, int _length){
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


class PESerial {
public:
    // 書き込みメソッド
    static bool encode(const PEMessage& msg, unsigned char* output);
    // 読み込みメソッド
    static bool decode(const unsigned char* input, PEMessage& msg);
};

#ifdef MBED
#include "mbed.h"
class MBED_PESerial{
public:
    MBED_PESerial(Serial &serial);
    bool write(const PEMessage& msg);
    bool read(PEMessage& msg);
private:
    Serial& serial;
    unsigned char input[256];
    int input_index; //今input配列の何番目を指すか
    int input_length; //受信すべき長さ
};
#endif

#ifdef HAL
#include "stm32f4xx.h"
#include "stm32f4_discovery.h"
class HAL_PESerial{
public:
    HAL_PESerial(UART_HandleTypeDef *huart);
    bool Transmit(const PEMessage& msg);
    bool Receive(PEMessage& msg);
    bool Transmit_IT(const PEMessage& msg, UART_HandleTypeDef *_huart);
    bool Receive_IT(PEMessage& msg, UART_HandleTypeDef *_huart);
private:
    UART_HandleTypeDef *huart
    unsigned char output[256];
    int output_size;
    unsigned char input[256];
    int input_size;
};

class HAL_PESerial_IT{
public:
    HAL_PESerial(UART_HandleTypeDef *huart);
    bool Transmit_IT(const PEMessage& msg, UART_HandleTypeDef *_huart);
    bool Receive_IT(PEMessage& msg, UART_HandleTypeDef *_huart);
private:
    UART_HandleTypeDef *huart
    unsigned char output[256];
    int output_size;
    unsigned char input[256];
    int input_size;
};
#endif

#endif
