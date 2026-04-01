# 纸牌游戏程序设计文档

## 一、项目概述

基于 **Cocos2d-x 3.17** 实现的纸牌消除小游戏，采用 **MVC 架构**，设计分辨率 1080×2080。

### 核心需求

| 需求 | 描述 |
|------|------|
| 需求1 | 点击备用牌堆，翻出一张牌替换手牌区顶牌（平移动画） |
| 需求2 | 点击桌面牌，若与手牌区顶牌点数差为1则匹配消除（平移动画） |
| 需求3 | 点击回退按钮，反向还原上一次操作（可连续多次回退） |

---

## 二、目录结构

```
Classes/
├── AppDelegate.h / .cpp          # 应用程序代理，设置分辨率并启动游戏
├── main.cpp                      # 程序入口
│
├── configs/                      # 静态配置层
│   ├── models/
│   │   ├── LevelConfig.h         # 关卡配置数据结构（CardConfig / LevelConfig）
│   │   └── CardResConfig.h       # 卡牌 UI 资源路径配置
│   └── loaders/
│       ├── LevelConfigLoader.h   # 关卡 JSON 加载声明
│       └── LevelConfigLoader.cpp # 从 JSON 文件解析 LevelConfig
│
├── models/                       # 运行时数据模型层
│   ├── CardModel.h / .cpp        # 单张纸牌数据（ID、点数、花色、坐标、翻开状态）
│   ├── GameModel.h / .cpp        # 游戏整体数据（主牌区、备用堆、手牌顶牌）
│   └── UndoModel.h / .cpp        # 单条回退记录数据（操作类型、移动牌ID、原坐标）
│
├── views/                        # 视图层
│   ├── CardView.h / .cpp         # 单张卡牌视图（正/背面图片、点击事件）
│   ├── PlayFieldView.h / .cpp    # 主牌区视图（卡牌布局、匹配动画）
│   ├── StackView.h / .cpp        # 底部区域视图（备用堆、手牌顶牌替换动画）
│   └── GameView.h / .cpp         # 游戏主场景视图（组合所有子视图、回退按钮）
│
├── controllers/                  # 控制器层
│   ├── PlayFieldController.h/.cpp # 主牌区业务逻辑（匹配判断、undo记录）
│   ├── StackController.h / .cpp  # 底部区域业务逻辑（翻牌、tray 更新）
│   └── GameController.h / .cpp  # 游戏总控制器（初始化、协调子控制器、处理undo）
│
├── managers/                     # 管理器层
│   └── UndoManager.h / .cpp      # 回退记录栈管理（push/pop、状态变化回调）
│
├── services/                     # 服务层（无状态）
│   ├── GameModelFromLevelGenerator.h/.cpp # LevelConfig -> GameModel 转换
│   └── MatchService.h / .cpp     # 匹配规则判断（点数差1，无花色限制）
│
└── utils/                        # 工具层
    ├── CardTypes.h               # 枚举（CardSuitType / CardFaceType）+ 游戏常量
    ├── CardStringUtils.h         # 花色/点数字符串转换工具
    └── CardStringUtils.cpp

Resources/
└── configs/
    └── level_1.json              # 关卡1配置文件
```

---

## 三、模块职责与边界

### 3.1 configs 层

- **职责**：存储和加载静态配置，不含任何业务逻辑
- `LevelConfig`：纯数据结构，存储从 JSON 解析出的关卡配置
- `CardResConfig`：提供静态方法获取各类 UI 资源路径
- `LevelConfigLoader`：读取 JSON 文件并解析为 `LevelConfig`（使用 RapidJSON）

### 3.2 models 层

- **职责**：存储运行时动态数据，支持序列化/反序列化（存档功能）
- `CardModel`：一张牌的完整运行时状态（位置可变、翻开状态可变）
- `GameModel`：整局游戏数据（主牌区 vector、备用堆 vector、tray shared_ptr）
- `UndoModel`：一条回退记录（类型、被移动牌ID、原始坐标、前任 tray ID）

### 3.3 views 层

- **职责**：负责 UI 渲染和用户输入捕获，不含业务逻辑
- 通过回调接口将用户输入传递给 Controller
- 可持有 `const` 指针引用 Model 数据（仅用于显示）
- `CardView`：单张牌的 Sprite + 触摸监听
- `PlayFieldView`：维护 `cardId -> CardView` 映射，提供批量初始化和单张动画接口
- `StackView`：备用堆 Sprite + 数量标签 + 手牌区顶牌 CardView
- `GameView`：根场景，组合 PlayFieldView + StackView + 回退按钮

### 3.4 controllers 层

- **职责**：协调 Model 与 View，处理业务逻辑
- `PlayFieldController`：匹配判断 → undo记录 → Model更新 → 触发动画 → 通知外部
- `StackController`：翻牌 → undo记录 → Model更新 → 触发动画 → 通知外部
- `GameController`：启动流程、协调子控制器通信、处理回退

### 3.5 managers 层

- **职责**：可持有 Model 数据，作为 Controller 成员变量，禁止单例，禁止反向依赖 Controller
- `UndoManager`：维护回退记录栈（`std::vector<UndoModel>`），通过回调通知栈状态变化

### 3.6 services 层

- **职责**：提供无状态的纯逻辑服务，不持有数据，可使用静态方法
- `MatchService`：提供 `canMatch()` 静态方法（点数差1判断）
- `GameModelFromLevelGenerator`：将 `LevelConfig` 转换为 `GameModel`（分配 ID、设置初始翻开状态）

---

## 四、组件通信流程

### 4.1 需求2：点击桌面牌匹配消除

```
用户点击桌面牌
    ↓
CardView 触摸事件 → _onClickCallback(cardId)
    ↓
PlayFieldView._onCardClickCallback(cardId)
    ↓
PlayFieldController::handleCardClick(cardId)
    ├─ MatchService::canMatch(*card, *tray)  [规则验证]
    ├─ UndoManager::pushUndoRecord(...)       [记录回退]
    ├─ GameModel::removePlayfieldCard(cardId) [更新模型]
    ├─ GameModel::setTrayCard(card)           [更新模型 tray]
    ├─ PlayFieldView::playCardMoveAnimation() [播放动画]
    └─ _onCardMatchedCallback(cardId)
           ↓
       GameController::onCardMatched()
           ├─ StackController::initView()     [刷新底部视图]
           └─ PlayFieldController::initView() [刷新主牌区点击状态]
```

### 4.2 需求1：点击备用牌堆翻牌

```
用户点击备用牌堆
    ↓
StackView 触摸事件 → _onStackClickCallback()
    ↓
StackController::handleStackClick()
    ├─ GameModel::popStackCard()              [取出堆顶牌]
    ├─ UndoManager::pushUndoRecord(...)       [记录回退]
    ├─ GameModel::setTrayCard(newCard)        [更新模型]
    ├─ StackView::refreshStackCount()        [刷新数量]
    └─ StackView::playReplaceTrayAnimation() [播放翻牌动画]
           ↓ 动画完成
       _onTrayUpdatedCallback()
           ↓
       GameController::onTrayUpdated()
           └─ PlayFieldController::initView() [刷新匹配状态]
```

### 4.3 需求3：点击回退按钮

```
用户点击回退按钮
    ↓
GameView._onUndoBtnClickCallback()
    ↓
GameController::handleUndo()
    ├─ UndoManager::popUndoRecord()
    └─ 根据 UndoModel.type 分发：
       ┌─ PLAYFIELD_TO_TRAY:
       │   ├─ GameModel: 将被消除的牌加回 playfieldCards，还原 try
       │   ├─ StackController::initView() [刷新底部视图]
       │   └─ PlayFieldController::initView() [刷新主牌区]
       │
       └─ STACK_TO_TRAY:
           ├─ GameModel: 将翻出的牌压回备用堆，还原 tray
           ├─ StackController::initView() [刷新底部视图]
           └─ PlayFieldController::initView() [刷新主牌区]
```

---

## 五、如何扩展：新增一张卡牌类型

1. **`utils/CardTypes.h`**：在 `CardFaceType` 枚举中添加新点数（如 `CFT_JOKER`）
2. **`utils/CardStringUtils.cpp`**：在 `getFaceName()` switch 中增加对应 case
3. **`configs/models/CardResConfig.h`**：确认图片命名规则（自动生成路径，无需修改）
4. **资源**：添加对应图片到 `Resources/cards/` 目录
5. **关卡 JSON**：在 `level_X.json` 中使用新的 `CardFace` 值

> **无需修改任何业务逻辑代码**，因为匹配规则（点数差1）和数据流完全解耦。

---

## 六、如何扩展：新增一种回退操作类型

1. **`models/UndoModel.h`**：在 `UndoType` 枚举中添加新类型（如 `FLIP_PLAYFIELD_CARD`）
2. **`models/UndoModel.h`**：若需要额外字段，可在 `UndoModel` 中添加成员变量
3. **新 Controller**：在触发操作时，构造对应 `UndoModel` 并调用 `UndoManager::pushUndoRecord()`
4. **`controllers/GameController.cpp`**：在 `handleUndo()` 的 switch 语句中增加新分支，实现还原逻辑
5. **`UndoManager`**：无需修改（通用栈结构，对操作类型透明）

> 扩展点清晰，每次新增只需修改 `UndoModel` + `GameController`，其余模块完全透明。

---

## 七、关卡配置格式

```json
{
  "Playfield": [
    {"CardFace": 12, "CardSuit": 0, "Position": {"x": 250, "y": 1000}},
    ...
  ],
  "Stack": [
    {"CardFace": 2, "CardSuit": 0, "Position": {"x": 0, "y": 0}},
    ...
  ]
}
```

- `CardFace`：对应 `CardFaceType` 枚举（0=A, 1=2, ..., 12=K）
- `CardSuit`：对应 `CardSuitType` 枚举（0=梅花, 1=方块, 2=红桃, 3=黑桃）
- Stack 第一张自动作为初始手牌区顶牌（翻开），其余为备用牌堆

---

## 八、编码规范遵循情况

| 规范 | 执行情况 |
|------|----------|
| 类名大写开头 | ✅ `CardModel`, `GameView` 等 |
| 函数/变量名驼峰（小写开头） | ✅ `handleCardClick`, `_gameModel` |
| 私有成员 `_` 前缀 | ✅ `_cardId`, `_trayCard` |
| 常量 `k` 前缀 | ✅ `kDesignWidth`, `kCardMoveDuration` |
| 类注释完整 | ✅ 每个类头部均有 `@brief` + 职责说明 |
| 函数不超过50行 | ✅ 超长函数已拆分 |
| 类不超过500行 | ✅ 最大类约120行 |
| 单一职责原则 | ✅ 各层职责明确分离 |
| 禁止 Manager 单例 | ✅ `UndoManager` 作为 `GameController` 成员变量 |
| Service 可静态方法 | ✅ `MatchService` / `GameModelFromLevelGenerator` |
