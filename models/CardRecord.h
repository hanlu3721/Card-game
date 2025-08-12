#pragma once
#include "cocos2d.h"

// 定义操作记录结构
struct ActionRecord {
    cocos2d::Node* card;    //储存卡牌指针
    cocos2d::Vec2 oldPos;     //记录操作前坐标    
    cocos2d::Vec2 newPos;     //记录操作后坐标
    int oldZOrder;    //记录操作前层级
    int newZOrder;   //记录操作后层级
    int rightBottomCardValue;    //记录右下角卡牌点数
    int leftBottomIndex;   //记录左下角可点击索引
};

//定义操作记录管理类
class CardRecord {
public:
    //添加记录
    static void addRecord(cocos2d::Node* card,
        const cocos2d::Vec2& oldPos,
        int oldZ,
        const cocos2d::Vec2& newPos,
        int newZ,
        int rightBottomCardValue,
        int leftBottomIndex);
    static void addRecord(int rightBottomCardValue);   // 初始状态或只记录点数(刚生成)
    static void undoLast();    // 回退最近一次操作 
    static void clear();   // 清空所有记录
    static void restoreZOrders();     //回复层级
private:
    static std::stack<ActionRecord> _actionHistory;
};