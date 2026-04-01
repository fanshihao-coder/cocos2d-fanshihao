#pragma once
#include "../utils/CardTypes.h"
#include "cocos2d.h"

/**
 * @file CardModel.h
 * @brief 纸牌数据模型（运行时动态数据）
 *
 * 存储单张纸牌的完整运行时状态，包括点数、花色、位置、翻开状态和唯一ID。
 * 属于 models 层，支持序列化/反序列化以实现存档功能。
 * 不包含任何业务逻辑或 UI 逻辑。
 */
class CardModel
{
public:
    /**
     * @brief 构造函数
     * @param id    卡牌唯一 ID（游戏运行期间不变）
     * @param face  点数枚举值
     * @param suit  花色枚举值
     * @param pos   在主牌区的初始坐标（备用牌堆中为 (0,0)）
     */
    CardModel(int id, int face, int suit, cocos2d::Vec2 pos);

    // =====================
    // Getter 方法
    // =====================

    /** @brief 获取卡牌唯一 ID */
    int getId() const { return _id; }

    /** @brief 获取点数枚举值 */
    int getFace() const { return _face; }

    /** @brief 获取花色枚举值 */
    int getSuit() const { return _suit; }

    /** @brief 获取当前坐标 */
    cocos2d::Vec2 getPosition() const { return _position; }

    /** @brief 是否已翻开（翻开的牌可被点击操作） */
    bool isFaceUp() const { return _isFaceUp; }

    // =====================
    // Setter 方法
    // =====================

    /** @brief 更新卡牌坐标 */
    void setPosition(const cocos2d::Vec2& pos) { _position = pos; }

    /** @brief 设置翻开/覆盖状态 */
    void setFaceUp(bool faceUp) { _isFaceUp = faceUp; }

    // =====================
    // 序列化支持
    // =====================

    /**
     * @brief 序列化为 ValueMap（用于存档）
     * @return cocos2d::ValueMap，包含所有字段
     */
    cocos2d::ValueMap serialize() const;

    /**
     * @brief 从 ValueMap 反序列化（用于读档）
     * @param data 存档数据
     */
    void deserialize(const cocos2d::ValueMap& data);

private:
    int  _id;                   ///< 卡牌唯一 ID
    int  _face;                 ///< 点数，对应 CardFaceType
    int  _suit;                 ///< 花色，对应 CardSuitType
    cocos2d::Vec2 _position;    ///< 当前坐标
    bool _isFaceUp;             ///< 是否翻开
};
