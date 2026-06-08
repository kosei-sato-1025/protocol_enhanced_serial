# protocol_enhanced_serial

マイコンとPCの間の通信を行うためのライブラリ

## 概要

- 通常のserial通信に上乗せで終端記号を追加し、１まとまりのデータを送れる。
- 上記のプロトコルに上乗せでint型、float型、char型のいずれかの配列を指定してid付きで送受信できるように拡張

## 使い方
- pc
    - PESerial.py　ライブラリのファイル
    - main.py　サンプルコード
- mbed
    - PESerial.cpp　ライブラリのcppファイル
    - PESerial.h　ライブラリのヘッダファイル
    - main.cpp　サンプルコード

## PCのライブラリ
各関数の説明
コンストラクタ
```python
PESerial(port, baudrate, timeout) 
```
**入力**
port：マイコンと接続しているポートをstr型で指定
baudrate：シリアル通信のボーレート
timeout：特に関係ない 1でいい

**出力**
なし

```python
Write(id, data, type_code)
```
**入力**
id：8bitで指定する
data：送りたいデータのlist
type_code：
char型　'B'
 int型　'i'
 float　'f'

**出力**
なし

```python
Read()
```
**入力**
なし

**出力**
(id, data, type_code)

```python
WriteRowData(output)
```
**入力**
bytes型の値

**出力**
なし

```python
ReadRowData()
```
**入力**
なし

**出力**
bytes型の値

サンプルコード

```python
from PESerial import PESerial
import time

def AdjustCycle(t_s):
    start_time = getattr(AdjustCycle, "static_count", 0)
    while True:
        now_time = time.time()
        if now_time - start_time > t_s:
            start_time = now_time
            setattr(AdjustCycle, "static_count", start_time)
            break


mbed = PESerial('/dev/tty.usbmodem1102', 115200, 1)

n = 0

while(1):
    AdjustCycle(0.01)

    if(n>=60000):
        n=0
    else:
        n+=1
    mbed.Write(0x00, [n], 'i') #書き込み方法

    rmsg = mbed.Read() #読み込み方法
    if(rmsg != False):
        print(rmsg)
```

## mbedのライブラリ
各関数の説明
コンストラクタ
```c++
PESerial(tx, rx, baudrate);
```
**入力**
tx：シリアル通信のTX　基本PCとの通信なのでUSBTX でいい
rx：シリアル通信のTX　基本PCとの通信なのでUSBTX でいい
baudrate：シリアル通信のボーレート

**出力**
書き込み成功でtrue

```c++
Write(const PEMessage& msg)
```
**入力**
送りたいデータの入ったPEMessage型のオブジェクト

**出力**
書き込み成功でtrue

```c++
Read(PEMessage& msg)
```
**入力**
受け取ったデータを入れたいPEMessage型のオブジェクト

**出力**
受け取り成功でtrue
受け取り失敗でfalse

```c++
WriteRowData(const unsigned char* output, int output_length) 
```
**入力**
unsigned char型の配列の先頭要素のポインタ
上記の配列の長さ

**出力**
書き込み成功でtrue

```c++
ReadRowData()
```
**入力**
なし

**出力**
受け取ったデータの長さ

**補足**
データの中身はPESerialクラスのinput_bufというメンバ変数を参照する

```c++
PEMessage
```
mbedでデータをやり取りするための構造体
**メンバ変数**
id：データに付与したいid　8bit
data：扱うデータの配列の共用体(unsigned char or int or float)
length：扱うデータの長さ
type_code：扱うデータの型

コンストラクタ
```c++
PEMessage(unsigned char id, (unsigned char or int or float)*  Data, int length)
```
入力
id：データに付与したいid　8bit
data：扱うデータの配列のポインタ(unsigned char or int or float)
length：扱うデータの長さ


サンプルコード

```c++
#include "mbed.h"
#include "PESerial.h"

PESerial pc(USBTX, USBRX, 115200);

int main()
{
	PEMessage msg;
	while (true)
	{
		AdjustCycle(10000);

		if (pc.Read(msg))
		{
			pc.Write(msg);
		}
	}
}
```
**補足**
AdjustCycleはgeneral_lib.hに入っている関数でinit.hライブラリからの移植

```c++
/*
 * 関数名	AdjustCycle
 *
 * 用途		マイコンの動作周期を調整する
 *
 * 引数		int t_us:目的の動作周期(us)
 *
 * 戻り値		なし
 *
 * 備考		関数実行時、前の実行時からt_us経っていない場合、t_us経つまで待つ
 * 			すでにt_us経っている場合、led3を点灯する
 */
void AdjustCycle(int t_us){
    if(AdCycle.read_us() == 0) AdCycle.start();
    
    while(AdCycle.read_us()<=t_us);
    AdCycle.reset();
}
```

## 使用上の注意
pc、mbedともに制御周期をAdjustCycleで定めています。
その理由は、制御周期を決めずに、頻繁に送受信するとpcとmbedのプログラムの実行される周期の違いによりデータの取りこぼしや送り過ぎによるリアルタイム性の低下を招きます。
必ず、何かしらの手段で制御周期をpcとmbedで同じになるようにしましょう。

## クレジット
- 作成者：佐藤康晴
- メールアドレス：satokoulego@gmail.com

## 保存場所
https://github.com/kosei-sato-1025/protocol_enhanced_serial.git
