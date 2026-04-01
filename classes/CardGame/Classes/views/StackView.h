#pragma once
#include "cocos2d.h"
#include "CardView.h"
#include "../models/CardModel.h"
#include <functional>
#include <memory>

/**
 * @file StackView.h
 * @brief 底部区域视图：备用牌堆 + 手牌区顶牌（Tray）
 *
 * 负责展示备用牌堆（背面朝上的牌叠）和手牌区当前顶牌，
 * 并通过回调通知 Controller 用户点击了备用牌堆。
 *
 * 职责：
 *   - 显示备用牌堆数量及顶部背面图片
 *   - 显示手牌区顶牌（正面朝上）
 *   - 点击备用牌堆后触发回调（需求1），由 Controller 决策
 *   - 提供手牌区顶牌替换的平移动画
 */
class StackView : public cocos2d::Node
{
public:
    /// 点击备用牌堆的回调
    using OnStackClickCallback = std::function<void()>;

    /**
     * @brief 工厂方法
     * @return 创建成功返回 StackView*，否则 nullptr
     */
    static StackView* create();

    /**
     * @brief 注册备用牌堆点击回调
     * @param cb 回调函数
     */
    void setOnStackClickCallback(const OnStackClickCallback& cb)
    {
        _onStackClickCallback = cb;
    }

    /**
     * @brief 初始化手牌区顶牌显示
     * @param trayModel 当前手牌顶牌 CardModel（只读）
     */
    void initTrayCard(const CardModel* trayModel);

    /**
     * @brief 刷新备用牌堆数量显示
     * @param count 当前备用牌堆剩余张数
     */
    void refreshStackCount(int count);

    /**
     * @brief 播放新牌平移到手牌区顶部的动画（替换 Tray）
     * @param newCardModel  新的手牌顶牌 CardModel（只读）
     * @param fromWorldPos  新牌的起始世界坐标（备用牌堆位置或桌面牌位置）
     * @param onComplete    动画完成回调
     */
    void playReplaceTrayAnimation(const CardModel* newCardModel,
                                  const cocos2d::Vec2& fromWorldPos,
                                  const std::function<void()>& onComplete = nullptr);

    /**
     * @brief 获取手牌区顶牌的世界坐标（供 Controller 传给桌面牌动画使用）
     * @return 手牌区顶牌的世界坐标
     */
    cocos2d::Vec2 getTrayWorldPosition() const;

    /**
     * @brief 获取备用牌堆的世界坐标（供回退动画使用）
     * @return 备用牌堆的世界坐标
     */
    cocos2d::Vec2 getStackWorldPosition() const;

    /**
     * @brief 获取当前手牌区 CardView（回退时需要移走）
     * @return 当前 Tray CardView*，不存在返回 nullptr
     */
    CardView* getTrayCardView() const { return _trayCardView; }

private:
    bool init();

    /// 注册备用牌堆触摸事件
    void setupStackTouchListener();

    cocos2d::Sprite*            _stackSprite;           ///< 备用牌堆背面图片
    cocos2d::Label*             _stackCountLabel;       ///< 备用牌堆数量标签
    CardView*                   _trayCardView;          ///< 手牌区顶牌视图
    OnStackClickCallback        _onStackClickCallback;  ///< 备用牌堆点击回调
};
