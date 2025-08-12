#include "CardMatch.h"
#include <cmath>

int CardMatch::_clickPoint = -1;  //初始化点击点数
int CardMatch::_rightBottomPoint = -1;   //初始化右下角点数
//设置点击点数
void CardMatch::setClickPoint(int cardValue) {
    _clickPoint = cardValue;
}
//设置右下角点数
void CardMatch::setRightBottomPoint(int cardValue) {
    _rightBottomPoint = cardValue;
}
//获取点击点数
int CardMatch::getClickPoint() {
    return _clickPoint;
}
//获取右下角点数
int CardMatch::getRightBottomPoint() {
    return _rightBottomPoint;
}
//设置比较规则（点击点和右下角点数对比）
bool CardMatch::compareCardValues() {
    if (_clickPoint > _rightBottomPoint)
    {
        return true;
    }
    else {
        return false;
    }
}