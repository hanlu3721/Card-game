#ifndef __CARD_CLICK_H__
#define __CARD_CLICK_H__

#include "cocos2d.h"
#include "views/CardViews.h"
#include <unordered_map>

//上下半区分区规则
enum class CardArea
{
	TopArea,         // 上半区
	LeftBottom,      // 下半区左侧
	RightBottom      // 下半区右侧
};

class CardClick
{
public:
    static void bindClickEvents(const std::vector<cocos2d::Node*>& cards, const cocos2d::Vec2& targetPos);    // 上半部分移动至右下 
    static void bindClickEventsForLeftBottom(const std::vector<cocos2d::Node*>& cards, const cocos2d::Vec2& targetPos);   // 左下移动至右下
    static bool onCardTouchBegan(cocos2d::Touch* touch, cocos2d::Event* event);    // 触摸开始
    static void onCardTouchEnded(cocos2d::Touch* touch, cocos2d::Event* event);    // 触摸结束
    static void bindBackButtonClick(cocos2d::Node* buttonNode);    // 设置回退操作
    static void onBackButtonClicked();    // 回退逻辑
    static int topZ;    //移动分配更高的z
    static int moveCardWithTop(cocos2d::Node* card, const cocos2d::Vec2& pos, float time);     //移动并置顶
private:
    static cocos2d::Vec2 _targetPos;    // 所有点击牌添加移动目标
    static std::unordered_map<cocos2d::Node*, CardArea> _cardAreaMap;    // 记录卡牌所属区域
};
#endif