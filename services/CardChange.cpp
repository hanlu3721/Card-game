#include "CardChange.h"


int CardChange::_nextIndex = 0; //初始化牌的顺序

//读取私有索引
int CardChange::getNextIndex() {
    return _nextIndex;
}


std::vector<cocos2d::Node*> CardChange::_cardList;//初始化储存卡牌顺序

// 设置最右边的牌可点
void CardChange::order(const std::vector<cocos2d::Node*>& cards) {
    _cardList = cards;//将传进来的牌列表赋值给cardlist
    _nextIndex = static_cast<int>(cards.size()) - 1;
}

//判断当前牌是否可点击
bool CardChange::canClick(cocos2d::Node* cardNode) {
    if (_nextIndex >= 0 && _nextIndex < _cardList.size()) {
        if (cardNode == _cardList[_nextIndex]) {
            _nextIndex--;// 点击顺序正确，移动到下一张
            return true;
        }
    }
    return false;
}

//给nextindex赋新值
void CardChange::setNextIndex(int index) {
    _nextIndex = index;
}

// 恢复卡牌显示顺序
void CardChange::restoreZOrders() {
    for (int i = 0; i < _cardList.size(); ++i) {
        if (i == _nextIndex) {
            _cardList[i]->setLocalZOrder(999); // 当前可点击的牌置顶
        }
        else {
            _cardList[i]->setLocalZOrder(i); // 其他牌恢复默认层级
        }
    }
}