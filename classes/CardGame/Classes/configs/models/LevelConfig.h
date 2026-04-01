#pragma once
#include "cocos2d.h"
#include <vector>

/**
 * @file LevelConfig.h
 * @brief 关卡配置数据模型（静态配置）
 *
 * 存储从 JSON 配置文件解析出的关卡静态数据，
 * 包含主牌区卡牌信息和备用牌堆信息。
 * 属于 configs 层，仅保存原始配置，不含业务逻辑。
 */

/// 单张卡牌的配置信息
struct CardConfig
{
    int cardFace;    ///< 点数，对应 CardFaceType 枚举
    int cardSuit;    ///< 花色，对应 CardSuitType 枚举
    float posX;      ///< 在主牌区的 X 坐标（仅主牌区有效）
    float posY;      ///< 在主牌区的 Y 坐标（仅主牌区有效）

    CardConfig() : cardFace(0), cardSuit(0), posX(0.0f), posY(0.0f) {}
    CardConfig(int face, int suit, float x = 0.0f, float y = 0.0f)
        : cardFace(face), cardSuit(suit), posX(x), posY(y) {}
};

/**
 * @brief 完整关卡配置
 *
 * 包含主牌区（Playfield）和备用牌堆（Stack）两部分配置数据。
 */
struct LevelConfig
{
    int levelId;                         ///< 关卡 ID
    std::vector<CardConfig> playfieldCards; ///< 主牌区卡牌配置列表
    std::vector<CardConfig> stackCards;     ///< 备用牌堆卡牌配置列表（从上到下顺序）

    LevelConfig() : levelId(0) {}
};
