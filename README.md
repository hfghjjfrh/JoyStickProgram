# PICマイコン ジョイスティック制御 説明書

## 概要

このプログラムは、PICマイコンでジョイスティックを読み取り、上下左右の方向に応じてRBポートのLEDを点灯させるサンプルです。

## クロックとコンフィグ設定

```c
#define _XTAL_FREQ 16000000
#pragma config FOSC = INTOSC    // 内部クロック使用
#pragma config WDTE = OFF       // ウォッチドッグタイマー無効
#pragma config PWRTE = OFF
#pragma config MCLRE = ON
#pragma config CP = OFF
#pragma config BOREN = ON
#pragma config CLKOUTEN = OFF
#pragma config IESO = OFF
#pragma config FCMEN = OFF
```

* 内部クロック16MHzで動作
* 必要に応じてウォッチドッグや電源オンタイマーを設定

## ピン設定

* RA0, RA1: ADC入力（ジョイスティックX,Y）
* RB0〜RB3: 出力LED

```c
void init(){
    ANSELA = 0x03; // RA0, RA1をアナログ入力に設定
    TRISA =  0x03;
    ADCON1 = 0x80; // ADC設定
    TRISB = 0x00;  // PORTB出力
    ADCON0bits.ADON = 1; // ADC有効化
}
```

## ADC読み取り関数

* `readx()`: X軸値読み取り
* `ready()`: Y軸値読み取り

```c
unsigned int readx(){
    ADCON0bits.CHS = 1;
    __delay_ms(3);
    ADCON0bits.GO_nDONE = 1;
    while(ADCON0bits.GO_nDONE);
    return ((ADRESH << 8) + ADRESL);
}

unsigned int ready(){
    ADCON0bits.CHS = 0;
    __delay_ms(3);
    ADCON0bits.GO_nDONE = 1;
    while(ADCON0bits.GO_nDONE);
    return ((ADRESH << 8) + ADRESL);
}
```

* ADC変換完了まで待機し、10bitの値を返す

## メインループ

```c
void main(void) {
    init();
    while(1){
        unsigned int valuey = ready();
        unsigned int valuex = readx();
        RB0=RB1=RB2=RB3=0;

        if(valuey < 400){ RB0 =1; }       // 上
        else if(valuey > 600){ RB1 = 1; } // 下
        else if(valuex < 400){ RB2 = 1; } // 左
        else if(valuex > 600){ RB3 = 1; } // 右

        __delay_ms(1);
    }
}
```

* X,Y値に応じて対応するLEDを点灯
* しきい値は400と600で設定
