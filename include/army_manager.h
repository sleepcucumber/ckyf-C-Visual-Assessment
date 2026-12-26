// 军队管理类：所有单位的增删查改
#ifndef ARMY_MANAGER_H_
#define ARMY_MANAGER_H_

#include <memory>
#include <string>
#include <vector>
#include "army_manager.h"
#include "unit.h"

namespace abyss {

//负责管理当前场上怪物的个数，个体信息，并存储所有敌人对应的智能指针unique_ptr。skelid负责记录第二关深渊法师已经召唤了多少骷髅，以计算id
class  UnitList{ 
    private:
    std::vector<std::shared_ptr<Unit>> enemylst_; //注意到spawnenemyunit需要共享指针，所以此处应做兼容
    int skelid_;
    public:
    UnitList(settle stage) ;
    ~UnitList();
    void Addskel(); //搭配SpawnEnemy使用；实现SE内部应该调用Addmstr。Announce在怪物本身构造时调用，不单独SPAWN.
    void Popunit();
    void DragonSoul();
    std::vector<class Unit*> findalive();
};

}  // namespace abyss

#endif  // ARMY_MANAGER_H_
