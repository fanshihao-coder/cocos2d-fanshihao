#pragma once
#include "../models/LevelConfig.h"
#include <string>

/**
 * @file LevelConfigLoader.h
 * @brief 关卡配置加载器
 *
 * 负责从 JSON 文件中加载关卡配置数据，并解析为 LevelConfig 结构体。
 * 属于 configs 层，仅处理配置文件的读取与解析，不含游戏业务逻辑。
 *
 * 使用方式：
 *   LevelConfig config = LevelConfigLoader::loadLevelConfig(1);
 */
class LevelConfigLoader
{
public:
    /**
     * @brief 根据关卡ID加载对应的关卡配置
     * @param levelId 关卡编号（从1开始）
     * @return 解析完成的 LevelConfig 对象；若文件不存在则返回空配置
     */
    static LevelConfig loadLevelConfig(int levelId);

    /**
     * @brief 从指定 JSON 字符串中解析关卡配置
     * @param jsonContent JSON 字符串内容
     * @param levelId     关卡 ID（写入 LevelConfig）
     * @return 解析完成的 LevelConfig 对象
     */
    static LevelConfig parseFromJsonString(const std::string& jsonContent, int levelId);

private:
    /**
     * @brief 获取关卡配置文件的资源路径
     * @param levelId 关卡编号
     * @return 相对资源路径，例如 "configs/level_1.json"
     */
    static std::string getLevelConfigPath(int levelId);
};
