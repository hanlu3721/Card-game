#ifndef __CARD_MATCH_H__
#define __CARD_MATCH_H__

#include "cocos2d.h"

// 声明一个对比规则类
class CardMatch {
public:
    static bool compareCardValues();
    static void setClickPoint(int cardValue);
    static void setRightBottomPoint(int cardValue);
    static int getClickPoint();
    static int getRightBottomPoint();

private:
    static int _clickPoint;
    static int _rightBottomPoint;
};

#endif // __CARD_MATCH_H__