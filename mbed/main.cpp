#include <iostream>
#include "PESerial.h"


//fff
// PEMessage構造体とPECoreクラスは前述の通り
int main() {
    // 書き込みメッセージの作成
    unsigned char id = 1;
    unsigned char charData[] = {'H', 'e', 'l', 'l', 'o'};
    int intData[] = {10, 200, 300, 400, 500};
    float floatData[] = {0.5, 0.25, 0.125, 0.0625, 0.0001};
    int length = 5;

    // PEMessage構造体のインスタンスを作成（intデータ）
    PEMessage msg;
    msg.setMessage(id, intData, length);
    //msg.setMessage(id, floatData, length);
    //msg.setMessage(id, charData, length);

    // 出力用バッファ
    unsigned char output[256];  // 十分に大きなバッファを用意

    // メッセージの書き込み
    if (PECore::encode(msg, output)) {
        printf("書き込み成功！\n");
    } else {
        std::cout << "書き込みエラー" << std::endl;
    }

    // 読み込みメッセージの作成
    PEMessage readMsg;

    // メッセージの読み込み
    if (PECore::decode(output, readMsg)) {
        std::cout << "読み込み成功！ID: " << (int)readMsg.id << std::endl;
        std::cout << "データの長さ: " << readMsg.length << std::endl;
        std::cout << "型コード: " << readMsg.type_code << std::endl;

        // データの表示 (int型データ)
        if (readMsg.type_code == 'i') {
            std::cout << "データ（int配列）: ";
            for (int i = 0; i < readMsg.length; ++i) {
                std::cout << readMsg.data.intData[i] << " ";
            }
            std::cout << std::endl;
        }
        else if (readMsg.type_code == 'f') {
            std::cout << "データ（float配列）: ";
            for (int i = 0; i < readMsg.length; ++i) {
                std::cout << readMsg.data.floatData[i] << " ";
            }
            std::cout << std::endl;
        }
        else if (readMsg.type_code == 'B') {
            std::cout << "データ（char配列）: ";
            for (int i = 0; i < readMsg.length; ++i) {
                std::cout << readMsg.data.charData[i] << " ";
            }
            std::cout << std::endl;
        }
    } else {
        std::cout << "読み込みエラー" << std::endl;
    }

    return 0;
}
