#pragma once
#include "cocos2d.h"
#include <string>

/**
 * @file StringUtils.h
 * @brief 字符串工具类
 *
 * 提供通用的字符串处理辅助功能，完全独立于业务逻辑。
 */
class CardStringUtils
{
public:
    /**
     * @brief 根据花色枚举获取花色名称字符串
     * @param suit 花色枚举值
     * @return 花色名称字符串
     */
    static std::string getSuitName(int suit);

    /**
     * @brief 根据点数枚举获取点数名称字符串
     * @param face 点数枚举值
     * @return 点数名称字符串
     */
    static std::string getFaceName(int face);

    /**
     * @brief 根据花色和点数枚举生成卡牌资源图片文件名（不含路径和后缀）
     * @param suit 花色枚举值
     * @param face 点数枚举值
     * @return 资源文件名字符串，例如 "clubs_ace"
     */
    static std::string getCardImageName(int suit, int face);

    /**
     * @brief 根据花色枚举获取颜色名称（"black" / "red"）
     * @param suit 花色枚举值
     * @return 颜色名称字符串
     */
    static std::string getSuitColor(int suit);

    /**
     * @brief 获取点数在资源文件中的简称（A / 2 / ... / K）
     * @param face 点数枚举值
     * @return 资源文件中使用的点数简称
     */
    static std::string getResourceFaceName(int face);
};
