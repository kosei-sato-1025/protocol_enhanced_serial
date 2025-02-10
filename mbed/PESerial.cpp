
/*
 * PESerial.cpp
 *
 *  Created on: 2025/2/11
 *      Author: K.Sato
 *      version: 3.0
 */

#include "PESerial.h"

/**
 * @brief コンストラクタ
 */
PESerial::PESerial(PinName tx, PinName rx, int _baud) : serial(new Serial(tx, rx))
{
    serial->baud(_baud);
    END = 0x23;
    ESC = 0x24;
    ESC_END = 0x25;
    ESC_ESC = 0x26;
    escape_mode = 0;
    MAX_LEN = 256;
    input_buf_sp = 0;
}

/**
 * @brief
 */
bool PESerial::WriteRowData(const unsigned char *output, int output_length)
{
    for (int i = 0; i < output_length; i++)
    {
        if (output[i] == ESC)
        {
            serial->putc(ESC);
            serial->putc(ESC_ESC);
        }
        else if (output[i] == END)
        {
            serial->putc(ESC);
            serial->putc(ESC_END);
        }
        else
        {
            serial->putc(output[i]);
        }
    }
    serial->putc(END);
    return true;
}

/**
 * @brief
 */
int PESerial::ReadRowData()
{
    while (1)
    {
        if (serial->readable())
        {
            input_buf[input_buf_sp] = serial->getc();

            // 終端処理
            if (input_buf[input_buf_sp] == END)
            { // データ長を計算
                int temp_sp = input_buf_sp;
                input_buf_sp = 0;
                return temp_sp;
            }

            // エスケープ処理
            else if (input_buf[input_buf_sp] == ESC)
            {
                escape_mode = 1;
            }

            else if (input_buf[input_buf_sp] == ESC_END && escape_mode == 1)
            {
                input_buf[input_buf_sp] = END;
                input_buf_sp++;
                escape_mode = 0;
            }

            else if (input_buf[input_buf_sp] == ESC_ESC && escape_mode == 1)
            {
                input_buf[input_buf_sp] = ESC;
                input_buf_sp++;
                escape_mode = 0;
            }

            else if (escape_mode == 1)
            {
                escape_mode = 0;
                input_buf_sp = 0;
                return false;
            }

            // その他
            else
            {
                if (input_buf_sp >= MAX_LEN - 1)
                {
                    input_buf_sp = 0;
                    return false;
                }

                input_buf_sp++;
            }
        }
        else
        {
            return false;
        }
    }
}

/**
 * @brief
 */
bool PESerial::Write(const PEMessage &msg)
{
    if (msg.length > 63)
        return false; // 最大長を超える場合はエラー

    unsigned char output[256];
    switch (msg.type_code)
    {
    case 'B': // char型
        output[1] = 0b01;
        std::memcpy(&output[2], msg.data.char_data, msg.length);
        break;
    case 'i': // int型
        output[1] = 0b10;
        for (int i = 0; i < msg.length; ++i)
        {
            int value = msg.data.int_data[i];
            for (int j = 0; j < 4; ++j)
            {
                output[2 + i * 4 + j] = (value >> (24 - j * 8)) & 0xFF;
            }
        }
        break;
    case 'f': // float型
        output[1] = 0b11;
        for (int i = 0; i < msg.length; ++i)
        {
            int value = *(int *)(&msg.data.float_data[i]);
            for (int j = 0; j < 4; ++j)
            {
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
    return WriteRowData(output, output_length);
}

/**
 * @brief
 */
bool PESerial::Read(PEMessage &msg)
{
    int input_length = ReadRowData();
    if (input_length <= 2)
    {
        return false;
    }

    int id = input_buf[0];
    int length = input_buf[1] >> 2;
    unsigned char typeCode = input_buf[1] & 0b11;

    if (input_length != 2 + length * ((typeCode == 0b01) ? 1 : 4))
    {
        return false;
    }

    switch (typeCode)
    {
    case 0b01: // char型
        msg.type_code = 'B';
        std::memcpy(msg.data.char_data, &input_buf[2], length);
        break;
    case 0b10: // int型
        msg.type_code = 'i';
        for (int i = 0; i < length; ++i)
        {
            msg.data.int_data[i] = (input_buf[2 + i * 4] << 24) |
                                   (input_buf[2 + i * 4 + 1] << 16) |
                                   (input_buf[2 + i * 4 + 2] << 8) |
                                   input_buf[2 + i * 4 + 3];
        }
        break;
    case 0b11: // float型
        msg.type_code = 'f';
        for (int i = 0; i < length; ++i)
        {
            int temp = (input_buf[2 + i * 4] << 24) |
                       (input_buf[2 + i * 4 + 1] << 16) |
                       (input_buf[2 + i * 4 + 2] << 8) |
                       input_buf[2 + i * 4 + 3];
            msg.data.float_data[i] = *((float *)(&temp));
        }
        break;
    default:
        return false; // 無効な型コード
    }
    msg.id = id;
    msg.length = length;
    return true;
}
