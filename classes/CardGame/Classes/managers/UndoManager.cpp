#include "UndoManager.h"

UndoManager::UndoManager()
{
}

void UndoManager::pushUndoRecord(const UndoModel& record)
{
    bool wasEmpty = _undoStack.empty();
    _undoStack.push_back(record);

    if (wasEmpty && _onUndoStackChangedCallback)
        _onUndoStackChangedCallback(true);
}

UndoModel UndoManager::popUndoRecord()
{
    UndoModel record = _undoStack.back();
    _undoStack.pop_back();

    if (_undoStack.empty() && _onUndoStackChangedCallback)
        _onUndoStackChangedCallback(false);

    return record;
}

void UndoManager::clear()
{
    bool hadUndo = !_undoStack.empty();
    _undoStack.clear();

    if (hadUndo && _onUndoStackChangedCallback)
        _onUndoStackChangedCallback(false);
}
