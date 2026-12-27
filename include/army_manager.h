// 军队管理类：所有单位的增删查改
#ifndef ARMY_MANAGER_H_
#define ARMY_MANAGER_H_

#include <memory>
#include <string>
#include <vector>
#include "unit.h"
#include "stages.h"
namespace abyss {

//负责管理当前场上某一阵营的信息，并存储该阵营对应的智能指针shared_ptr。skelid负责记录第二关深渊法师已经召唤了多少骷髅，以计算id
class  UnitList{ 
    private:
    std::vector<std::shared_ptr<Unit>> lst_; //注意到spawnenemyunit需要共享指针，所以此处应做兼容
    public:
    UnitList(settle stage);
    ~UnitList();
    void DragonSoul();
    void Addskel(const std::string& id,const std::string& name,int hp,int atk);
    std::vector<class Unit*> findalive();
};

}  // namespace abyss

#endif  // ARMY_MANAGER_H_
