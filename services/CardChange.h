#pragma once
#include <vector>
#include "cocos2d.h"

//管理左下角牌的点击规则
class CardChange {
public:
	static void order(const std::vector<cocos2d::Node*>& cards);	// 初始化牌的顺序(从右到左)
	static bool canClick(cocos2d::Node* cardNode);	//检查卡牌是否可点击
	static void moveToNext();	//点击成功后记录下一张牌
	static int getNextIndex();	//获取当前可点击牌的索引
	static void setNextIndex(int index);	//修改当前可点击牌的索引
	static void restoreZOrders();	// 恢复左下角牌的ZOrder
private:
	static int _nextIndex;	//当前可点击牌的索引
	static std::vector<cocos2d::Node*> _cardList;	//储存卡牌顺序
};