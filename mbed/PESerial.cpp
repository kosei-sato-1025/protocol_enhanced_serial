/*
 * PESerial.cpp
 * 
 *  Created on: 2024/12/8
 *      Author: K.Sato
 *      version: 1.1 (Refactored)
 */

#include "PESerial.h"

namespace {
    constexpr unsigned char END_CHAR = '\n';
    constexpr int MAX_OUTPUT_SIZE = 255;
    constexpr int HEADER_SIZE = 2;
}

/**
 * @brief データをエンコードして送信バッファに格納
 */
bool PESerial::Encode(const PEMessage& msg, unsigned char* output) {
    if (msg.length > 63) return false; // 最大長を超える場合はエラー

    output[0] = msg.id; // ID設定
    output[1] = msg.length << 2;

    switch (msg.type_code) {
        case 'B': // char型
            output[1] |= 0b01; 
            std::memcpy(&output[HEADER_SIZE], msg.data.charData, msg.length);
            break;
        case 'i': // int型
            output[1] |= 0b10;
            for (int i = 0; i < msg.length; ++i) {
                int value = msg.data.intData[i];
                for (int j = 0; j < 4; ++j) {
                    output[HEADER_SIZE + i * 4 + j] = (value >> (24 - j * 8)) & 0xFF;
                }
            }
            break;
        case 'f': // float型
            output[1] |= 0b11;
            for (int i = 0; i < msg.length; ++i) {
                int value = *(int*)(&msg.data.floatData[i]);
                for (int j = 0; j < 4; ++j) {
                    output[HEADER_SIZE + i * 4 + j] = (value >> (24 - j * 8)) & 0xFF;
                }
            }
            break;
        default:
            return false; // 無効な型コード
    }

    output[HEADER_SIZE + msg.length * ((msg.type_code == 'B') ? 1 : 4)] = END_CHAR; // 終端文字
    return true;
}

/**
 * @brief 入力データをデコードしてPEMessageに格納
 */
bool PESerial::Decode(const unsigned char* input, PEMessage& msg) {
    msg.id = input[0];
    msg.length = input[1] >> 2;
    unsigned char typeCode = input[1] & 0b11;

    switch (typeCode) {
        case 0b01: // char型
            msg.type_code = 'B';
            std::memcpy(msg.data.charData, &input[HEADER_SIZE], msg.length);
            break;
        case 0b10: // int型
            msg.type_code = 'i';
            for (int i = 0; i < msg.length; ++i) {
                msg.data.intData[i] = (input[HEADER_SIZE + i * 4] << 24) |
                                      (input[HEADER_SIZE + i * 4 + 1] << 16) |
                                      (input[HEADER_SIZE + i * 4 + 2] << 8) |
                                      input[HEADER_SIZE + i * 4 + 3];
            }
            break;
        case 0b11: // float型
            msg.type_code = 'f';
            for (int i = 0; i < msg.length; ++i) {
                int temp = (input[HEADER_SIZE + i * 4] << 24) |
                           (input[HEADER_SIZE + i * 4 + 1] << 16) |
                           (input[HEADER_SIZE + i * 4 + 2] << 8) |
                           input[HEADER_SIZE + i * 4 + 3];
                msg.data.floatData[i] =  *((float*)(&temp));
            }
            break;
        default:
            msg.type_code = 0;
            return false; // 無効な型コード
    }
    return true;
}

/**
 * @brief コンストラクタ
 */
PESerial::PESerial(Serial &_serial) : serial(_serial), input_buffer_index(0), input_expected_length(HEADER_SIZE) {}

/**
 * @brief PEMessageをシリアル通信で送信
 */
bool PESerial::Write(const PEMessage& msg) {
    unsigned char output[MAX_OUTPUT_SIZE];
    if (!Encode(msg, output)) return false;

    int total_length = HEADER_SIZE + ((msg.type_code == 'B') ? msg.length : msg.length * 4) + 1;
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
            input_expected_length = (input_buffer[1] >> 2) * ((input_buffer[1] & 0b11) == 0b01 ? 1 : 4) + HEADER_SIZE;
        }

        if (input_buffer[input_buffer_index] == END_CHAR && input_buffer_index == input_expected_length) { // 終端文字受信
            input_buffer_index = 0;
            input_expected_length = HEADER_SIZE;
            return Decode(input_buffer, msg);
        } 
        
        if (++input_buffer_index >= MAX_OUTPUT_SIZE) { // バッファオーバーフロー対策
            input_buffer_index = 0;
            return false;
        }
    }
    return false;
}
