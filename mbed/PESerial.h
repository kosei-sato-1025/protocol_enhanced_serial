
/*
 * PESerial.h
 *
 *  Created on: 2024/3/3
 *      Author: K.Sato
 *      version: 4.0
 */

#ifndef PESERIAL_H_
#define PESERIAL_H_

#include <cstring> // std::memcpy
#include "mbed.h"

struct PEMessage
{
    PEMessage()
    {
    }
    PEMessage(unsigned char _id, unsigned char *_char_data, int _length)
    {
        id = _id;
        std::memcpy(data.char_data, _char_data, _length);
        length = _length;
        type_code = 'B';
    }
    PEMessage(unsigned char _id, int *_int_data, int _length)
    {
        id = _id;
        std::memcpy(data.int_data, _int_data, _length * sizeof(int));
        length = _length;
        type_code = 'i';
    }
    PEMessage(unsigned char _id, float *_float_data, int _length)
    {
        id = _id;
        std::memcpy(data.float_data, _float_data, _length * sizeof(float));
        length = _length;
        type_code = 'f';
    }
    void SetMessage(unsigned char _id, unsigned char *_char_data, int _length)
    {
        id = _id;
        std::memcpy(data.char_data, _char_data, _length);
        length = _length;
        type_code = 'B';
    }
    void SetMessage(unsigned char _id, int *_int_data, int _length)
    {
        id = _id;
        std::memcpy(data.int_data, _int_data, _length * sizeof(int));
        length = _length;
        type_code = 'i';
    }
    void SetMessage(unsigned char _id, float *_float_data, int _length)
    {
        id = _id;
        std::memcpy(data.float_data, _float_data, _length * sizeof(float));
        length = _length;
        type_code = 'f';
    }
    unsigned char id;
    union
    {
        unsigned char char_data[64]; // 'B' の場合: 最大64個のunsigned char
        int int_data[64];            // 'i' の場合: 最大64個のint
        float float_data[64];        // 'f' の場合: 最大64個のfloat
    } data;
    int length;
    char type_code; // 型コード: 'B', 'i', 'f'
};

class PESerial
{
public:
    PESerial(PinName tx, PinName rx, int _baud = 9600);
    // 書き込みメソッド
    bool Write(const PEMessage &msg);
    // 読み込みメソッド
    bool Read(PEMessage &msg);
    bool WriteRowData(const unsigned char *output, int output_lenght);
    int ReadRowData();
    void Attach(void (*fptr)(void));
    void Detach();
    unsigned char read_row_data[256]; //perfect data
    int read_row_data_sp; // 今input配列の何番目を指すか
private:
    void RxIrqHandler();
    void (*RxIrqFPtr)(void);
    Serial *serial;
    unsigned char END;
    unsigned char ESC;
    unsigned char ESC_END;
    unsigned char ESC_ESC;
    bool escape_mode;
    int MAX_LEN;
    unsigned char input_buf[256];
    int input_buf_sp; // 今input配列の何番目を指すか
};

#endif
