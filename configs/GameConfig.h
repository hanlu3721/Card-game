#pragma once
#include "cocos2d.h"
#include <vector>

enum class Suit { HEARTS, DIAMONDS, CLUBS, SPADES };   //定义扑克牌花色
//单张牌结构配置
struct CardConfig {
    Suit suit;
    int rank; // 1=A, 2~10, 11=J, 12=Q, 13=K
    // 构造函数(默认)
    CardConfig() : suit(Suit::HEARTS), rank(1) {}  // 默认设置花色为红桃，点数为1
    // 构造函数(构造一张卡牌)
    CardConfig(Suit s, int r) : suit(s), rank(r) {}
};
//声明全局变量
namespace GameConfig {
    extern const char* kCardBaseImage;   //声明卡牌底图指针（路径）
    extern const char* kBtnBackImage;     //声明返回按钮指针（路径）
    extern std::vector<cocos2d::Vec2> kTopPositions;   //声明上半区卡牌位置
    extern std::vector<cocos2d::Vec2> kLeftBottomPositions;     //声明下半区左侧卡牌位置
    extern std::vector<cocos2d::Vec2> kRightBottomPositions;     //声明下半区右侧卡牌位置
    extern cocos2d::Vec2 kBackBtnPosition;     //声明返回按钮位置

    // 声明批量生成一副牌
    std::vector<CardConfig> createDeck();
}