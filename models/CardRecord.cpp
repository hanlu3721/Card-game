#include "CardRecord.h"
#include "services/CardMatch.h"
#include "services/CardChange.h"
#include "controllers/CardClick.h" 
#include "cocos2d.h"


//创建history保存历史记录
std::stack<ActionRecord> CardRecord::_actionHistory;
//记录一次操作
void CardRecord::addRecord(cocos2d::Node* card, const cocos2d::Vec2& oldPos, int oldZ,
    const cocos2d::Vec2& newPos, int newZ, int rightBottomCardValue, int leftBottomIndex) {
    ActionRecord record;
    record.card = card;//卡牌信息
    record.oldPos = oldPos;//移动前位置
    record.oldZOrder = oldZ;//移动前层级
    record.newPos = newPos;//移动后位置
    record.newZOrder = newZ;//移动后层级
    record.rightBottomCardValue = rightBottomCardValue;//右下角点数
    record.leftBottomIndex = leftBottomIndex;//左下角索引
    _actionHistory.push(record);    //保存至history
}

//初始状态只存点数（刚生成）
void CardRecord::addRecord(int rightBottomCardValue) {
    ActionRecord record;
    record.card = nullptr;
    record.oldPos = cocos2d::Vec2::ZERO;
    record.oldZOrder = 0;
    record.newPos = cocos2d::Vec2::ZERO;
    record.newZOrder = 0;
    record.rightBottomCardValue = rightBottomCardValue;
    _actionHistory.push(record);
}

//回退上一步操作
void CardRecord::undoLast() {
    if (_actionHistory.empty()) return;
    //移除栈顶操作
    ActionRecord last = _actionHistory.top();
    _actionHistory.pop();
    CardMatch::setRightBottomPoint(last.rightBottomCardValue);  //恢复右下角点数
    //查找是否还有要退回的牌
    if (last.card) {
        last.card->stopAllActions();
        // 临时置顶
        int tempZ = ++CardClick::topZ;
        last.card->setLocalZOrder(tempZ);
        last.card->setLocalZOrder(last.oldZOrder);
        cocos2d::ActionInterval* moveBack = cocos2d::MoveTo::create(0.3f, last.oldPos);
        cocos2d::CallFunc* restoreFunc = cocos2d::CallFunc::create([last]() mutable {
            if (last.card) {
                // 恢复为回退前的层级
                last.card->setLocalZOrder(last.oldZOrder);
            }
            // 恢复右下角点数和左下索引
            if (!_actionHistory.empty()) {
                CardMatch::setRightBottomPoint(_actionHistory.top().rightBottomCardValue);
                CardChange::setNextIndex(_actionHistory.top().leftBottomIndex);
            }
            else {
                // 没有更早记录时，恢复到 last 保存的值
                CardMatch::setRightBottomPoint(last.rightBottomCardValue);
                CardChange::setNextIndex(last.leftBottomIndex);
            }
            // 恢复左下角牌的层级（实现细节由 CardChange 管理）
            CardChange::restoreZOrders();
            });
        cocos2d::Sequence* seq = cocos2d::Sequence::create(moveBack, restoreFunc, nullptr);
        last.card->runAction(seq);
    }
}

//清空记录
void CardRecord::clear() {
    while (!_actionHistory.empty()) {
        _actionHistory.pop();
    }
}