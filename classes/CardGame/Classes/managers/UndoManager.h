#pragma once
#include "../models/UndoModel.h"
#include "../models/GameModel.h"
#include <vector>
#include <memory>
#include <functional>

/**
 * @file UndoManager.h
 * @brief 撤销操作管理器
 *
 * 属于 managers 层，作为 GameController 的成员变量，
 * 负责维护回退记录栈并提供回退所需的数据。
 *
 * 职责：
 *   - 记录每次操作前的状态快照（UndoModel）
 *   - 弹出最近一条回退记录供 Controller 使用
 *   - 查询是否有可回退记录
 *
 * 约束：
 *   - 禁止实现为单例
 *   - 禁止反向依赖 Controller
 *   - 与其他模块的交互通过回调接口实现
 */
class UndoManager
{
public:
    /// 回退记录变化回调（当栈为空或非空状态切换时触发）
    using OnUndoStackChangedCallback = std::function<void(bool hasUndo)>;

    UndoManager();
    ~UndoManager() = default;

    /**
     * @brief 注册回退栈状态变化回调
     * @param cb 回调函数，参数为是否还有可回退记录
     */
    void setOnUndoStackChangedCallback(const OnUndoStackChangedCallback& cb)
    {
        _onUndoStackChangedCallback = cb;
    }

    /**
     * @brief 记录一次可撤销操作
     * @param record 回退记录（由 Controller 构造后传入）
     */
    void pushUndoRecord(const UndoModel& record);

    /**
     * @brief 弹出最近一条回退记录
     * @return 弹出的 UndoModel；若栈为空行为未定义，调用前须先检查 hasUndo()
     */
    UndoModel popUndoRecord();

    /**
     * @brief 查询是否有可回退记录
     * @return true 表示有记录可回退
     */
    bool hasUndo() const { return !_undoStack.empty(); }

    /**
     * @brief 清空所有回退记录（关卡重新开始时调用）
     */
    void clear();

private:
    std::vector<UndoModel>          _undoStack;                  ///< 回退记录栈（尾部为栈顶）
    OnUndoStackChangedCallback      _onUndoStackChangedCallback; ///< 状态变化回调
};
