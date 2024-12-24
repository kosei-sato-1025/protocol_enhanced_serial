/*
 * PESerial.cpp
 * 
 *  Created on: 2024/12/8
 *      Author: K.Sato
 *      version: 1.0
 */

#include "PESerial.h"

/**
 * @brief コンストラクタ
 */
PESerial::PESerial(Serial &_serial) : serial(_serial), input_buffer_index(0), input_expected_length(2) {}

/**
 * @brief PEMessageをシリアル通信で送信
 */
bool PESerial::Write(const PEMessage& msg) {
    unsigned char output[255];
    if (!Encode(msg, output)){
    	return false;
    }

    int total_length = 2 + ((msg.type_code == 'B') ? msg.length : msg.length * 4) + 1;
    for (int i = 0; i < total_length; ++i) {
        serial.putc(output[i]);
    }
    return true;
}

/**
 * @brief シリアル通信からPEMessageを読み込む
 */
bool PESerial::Read(PEMessage& msg) {
    while (serial.readable()) {
        input_buffer[input_buffer_index] = serial.getc();

        if (input_buffer_index == 1) { // データ長を計算
            input_expected_length = (input_buffer[1] >> 2) * ((input_buffer[1] & 0b11) == 0b01 ? 1 : 4) + 2;
        }

        if (input_buffer[input_buffer_index] == '\n' && input_buffer_index == input_expected_length) { // 終端文字受信
            input_buffer_index = 0;
            input_expected_length = 255;
            return Decode(input_buffer, msg);
        }

        if (++input_buffer_index >= 255) { // バッファオーバーフロー対策
            input_buffer_index = 0;
            return false;
        }
    }
    return false;
}

/**
 * @brief データをエンコードして送信バッファに格納
 */
bool PESerial::Encode(const PEMessage& msg, unsigned char* output) {
    if (msg.length > 63) return false; // 最大長を超える場合はエラー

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
    output[2 + msg.length * ((msg.type_code == 'B') ? 1 : 4)] = '\n'; // 終端文字
    return true;
}

/**
 * @brief 入力データをデコードしてPEMessageに格納
 */
bool PESerial::Decode(const unsigned char* input, PEMessage& msg) {
    int id = input[0];
    int length = input[1] >> 2;
    unsigned char typeCode = input[1] & 0b11;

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
