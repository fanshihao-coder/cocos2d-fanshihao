#pragma once

/**
 * @file CardTypes.h
 * @brief 定义纸牌游戏中使用的所有枚举类型和常量
 * 
 * 包含花色类型(CardSuitType)和点数类型(CardFaceType)的枚举定义，
 * 以及卡牌相关的常量值。供全项目各层使用。
 */

// ============================
// 花色类型枚举
// ============================
enum CardSuitType
{
    CST_NONE = -1,
    CST_CLUBS,      // 梅花
    CST_DIAMONDS,   // 方块
    CST_HEARTS,     // 红桃
    CST_SPADES,     // 黑桃
    CST_NUM_CARD_SUIT_TYPES
};

// ============================
// 点数类型枚举
// ============================
enum CardFaceType
{
    CFT_NONE = -1,
    CFT_ACE,    // A
    CFT_TWO,    // 2
    CFT_THREE,  // 3
    CFT_FOUR,   // 4
    CFT_FIVE,   // 5
    CFT_SIX,    // 6
    CFT_SEVEN,  // 7
    CFT_EIGHT,  // 8
    CFT_NINE,   // 9
    CFT_TEN,    // 10
    CFT_JACK,   // J
    CFT_QUEEN,  // Q
    CFT_KING,   // K
    CFT_NUM_CARD_FACE_TYPES
};

// ============================
// 游戏区域常量
// ============================
namespace GameConstants
{
    // 设计分辨率
    static const float kDesignWidth  = 1080.0f;
    static const float kDesignHeight = 2080.0f;

    // 主牌区尺寸
    static const float kPlayfieldWidth  = 1080.0f;
    static const float kPlayfieldHeight = 1500.0f;

    // 底牌堆区域尺寸
    static const float kStackAreaWidth  = 1080.0f;
    static const float kStackAreaHeight = 580.0f;

    // 卡牌尺寸（参考值）
    static const float kCardWidth  = 140.0f;
    static const float kCardHeight = 190.0f;

    // 卡牌移动动画时长（秒）
    static const float kCardMoveDuration = 0.25f;

    // 底牌堆区域中 tray（手牌顶牌）的屏幕坐标
    static const float kTrayPositionX = 540.0f;
    static const float kTrayPositionY = 1780.0f;

    // 备用牌堆屏幕坐标
    static const float kStackPositionX = 200.0f;
    static const float kStackPositionY = 1780.0f;
}
