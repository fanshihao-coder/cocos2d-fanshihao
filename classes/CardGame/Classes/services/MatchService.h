#pragma once
#include "../models/CardModel.h"
#include "../models/UndoModel.h"

/**
 * @file MatchService.h
 * @brief 卡牌匹配规则服务（无状态）
 *
 * 提供卡牌匹配相关的业务规则判断，不持有任何数据。
 * 属于 services 层，可用静态方法直接调用。
 *
 * 匹配规则：
 *   - 桌面牌点数与手牌区顶牌点数相差恰好为 1（大1或小1）
 *   - 无花色限制
 */
class MatchService
{
public:
    /**
     * @brief 判断两张牌是否可以匹配消除
     * @param playfieldCard 主牌区卡牌（只读）
     * @param trayCard      手牌区顶牌（只读）
     * @return true 表示可以匹配
     */
    static bool canMatch(const CardModel& playfieldCard, const CardModel& trayCard);

    /**
     * @brief 判断一张牌是否处于可被操作的状态（翻开且未被覆盖）
     * @param card 卡牌（只读）
     * @return true 表示可被点击操作
     */
    static bool isCardOperable(const CardModel& card);
};
