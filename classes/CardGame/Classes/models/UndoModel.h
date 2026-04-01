#pragma once
#include "cocos2d.h"
#include "CardModel.h"
#include <memory>

/**
 * @file UndoModel.h
 * @brief 单条回退记录数据模型
 *
 * 存储一次可撤销操作所需的所有数据快照，用于恢复操作前的状态。
 * 由 UndoManager 管理，不包含任何逻辑。
 *
 * 回退类型说明：
 *   - UndoType::PLAYFIELD_TO_TRAY : 桌面牌移动到手牌区顶部
 *   - UndoType::STACK_TO_TRAY     : 备用牌堆翻牌到手牌区顶部
 */
class UndoModel
{
public:
    /// 回退操作类型枚举
    enum class UndoType
    {
        PLAYFIELD_TO_TRAY,  ///< 桌面牌 -> 手牌区顶部（需求2）
        STACK_TO_TRAY       ///< 备用牌堆翻牌 -> 手牌区顶部（需求1）
    };

    /**
     * @brief 构造一条回退记录
     * @param type          操作类型
     * @param movedCardId   被移动的卡牌 ID
     * @param prevTrayCard  操作前手牌区顶牌的完整数据（nullptr 表示无）
     * @param prevCardPos   被移动卡牌的原始坐标
     */
    UndoModel(UndoType type,
              int movedCardId,
              std::shared_ptr<CardModel> prevTrayCard,
              cocos2d::Vec2 prevCardPos);

    // =====================
    // Getter
    // =====================

    /** @brief 获取回退操作类型 */
    UndoType getType() const { return _type; }

    /** @brief 获取被移动的卡牌 ID */
    int getMovedCardId() const { return _movedCardId; }

    /** @brief 获取操作前手牌顶牌的完整数据 */
    std::shared_ptr<CardModel> getPrevTrayCard() const { return _prevTrayCard; }

    /** @brief 获取被移动卡牌的原始坐标 */
    cocos2d::Vec2 getPrevCardPos() const { return _prevCardPos; }

private:
    UndoType                     _type;            ///< 回退类型
    int                          _movedCardId;     ///< 被移动的卡牌 ID
    std::shared_ptr<CardModel>   _prevTrayCard;    ///< 操作前手牌顶牌完整数据
    cocos2d::Vec2                _prevCardPos;     ///< 被移动卡牌的原始坐标
};
