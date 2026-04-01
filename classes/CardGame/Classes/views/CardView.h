#pragma once
#include "cocos2d.h"
#include "../models/CardModel.h"
#include <functional>

/**
 * @file CardView.h
 * @brief 单张纸牌的 UI 视图组件
 *
 * 负责单张卡牌的渲染显示（正面/背面切换）以及点击事件的转发。
 * 视图层只负责显示和接收用户输入，不包含业务逻辑。
 *
 * 使用方式：
 *   auto cardView = CardView::create(cardModel);
 *   cardView->setOnClickCallback([](int cardId){ ... });
 */
class CardView : public cocos2d::Node
{
public:
    /// 卡牌点击回调类型，参数为卡牌 ID
    using OnClickCallback = std::function<void(int cardId)>;

    /**
     * @brief 工厂方法，创建并初始化一个 CardView
     * @param model 对应的 CardModel（只读引用，视图不持有所有权）
     * @return 初始化成功返回 CardView*，否则返回 nullptr
     */
    static CardView* create(const CardModel* model);

    /**
     * @brief 注册点击回调（由 Controller 在初始化时调用）
     * @param cb 回调函数，参数为卡牌 ID
     */
    void setOnClickCallback(const OnClickCallback& cb) { _onClickCallback = cb; }

    /**
     * @brief 播放卡牌移动动画（平移到目标坐标）
     * @param targetPos 目标世界坐标
     * @param duration  动画时长（秒）
     * @param onComplete 动画完成回调（可为空）
     */
    void playMoveAnimation(const cocos2d::Vec2& targetPos,
                           float duration,
                           const std::function<void()>& onComplete = nullptr);

    /**
     * @brief 刷新卡牌显示（正面/背面）
     * @param faceUp true 显示正面，false 显示背面
     */
    void refreshDisplay(bool faceUp);

    /**
     * @brief 获取关联的卡牌 ID
     * @return 卡牌 ID
     */
    int getCardId() const { return _cardId; }

    /**
     * @brief 设置是否允许点击（翻开且未被覆盖时为 true）
     * @param enabled true 允许点击
     */
    void setClickEnabled(bool enabled);

private:
    bool init(const CardModel* model);

    /// 注册触摸事件监听器
    void setupTouchListener();

    int                        _cardId;             ///< 关联的卡牌 ID
    int                        _face;               ///< 点数（用于加载图片）
    int                        _suit;               ///< 花色（用于加载图片）
    bool                       _clickEnabled;       ///< 是否允许点击
    cocos2d::Node*             _frontNode;          ///< 正面节点（包含底板+数字+花色）
    cocos2d::Node*             _backNode;           ///< 背面节点（蓝色底板）
    cocos2d::EventListenerTouchOneByOne* _touchListener; ///< 触摸监听器
    OnClickCallback            _onClickCallback;    ///< 点击回调
};
