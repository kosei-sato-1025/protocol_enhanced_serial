#include <iostream>
#include "PESerial.h"

// PEMessage構造体は前述の通り
int main() {
    // 書き込みメッセージの作成
    unsigned char id = 1;
    unsigned char charData[] = {'H', 'e', 'l', 'l', 'o'};
    int intData[] = {10, 200, 300, 400, 500};
    float floatData[] = {0.5, 0.25, 0.125, 0.0625, 0.0001};
    int length = 5;

    // PEMessage構造体のインスタンスを作成（intデータ）
    PEMessage write_msg;
    write_msg.SetMessage(id, intData, length);
    //msg.setMessage(id, floatData, length);
    //msg.setMessage(id, charData, length);

    PESerial pc(serial);

    // メッセージの書き込み
    if (pc.Write(write_msg)) {
        printf("書き込み成功！\n");
    } else {
        std::cout << "書き込みエラー" << std::endl;
    }

    // 読み込みメッセージの作成
    PEMessage read_msg;

    // メッセージの読み込み
    if (pc.Read(read_msg)){
        std::cout << "読み込み成功！ID: " << (int)read_msg.id << std::endl;
        std::cout << "データの長さ: " << read_msg.length << std::endl;
        std::cout << "型コード: " << read_msg.type_code << std::endl;

        // データの表示 (int型データ)
        if (read_msg.type_code == 'i') {
            std::cout << "データ（int配列）: ";
            for (int i = 0; i < read_msg.length; ++i) {
                std::cout << read_msg.data.intData[i] << " ";
            }
            std::cout << std::endl;
        }
        else if (read_msg.type_code == 'f') {
            std::cout << "データ（float配列）: ";
            for (int i = 0; i < read_msg.length; ++i) {
                std::cout << read_msg.data.floatData[i] << " ";
            }
            std::cout << std::endl;
        }
        else if (read_msg.type_code == 'B') {
            std::cout << "データ（char配列）: ";
            for (int i = 0; i < read_msg.length; ++i) {
                std::cout << read_msg.data.charData[i] << " ";
            }
            std::cout << std::endl;
        }
    } else {
        std::cout << "読み込みエラー" << std::endl;
    }

    return 0;
}
