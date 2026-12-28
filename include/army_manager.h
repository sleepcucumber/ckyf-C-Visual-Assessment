// 军队管理类：所有单位的增删查改
#ifndef ARMY_MANAGER_H_
#define ARMY_MANAGER_H_

#include <memory>
#include <string>
#include <vector>
#include "unit.h"
namespace abyss {
//为了头文件包含兼容，把settle(配置)的生命和定义放在了管理类
typedef struct settle{
    std::vector<std::string> idlst;
    std::vector<std::string> namelst;
    std::vector<int> hplst;
    std::vector<int> atklst;    
} settle;
//负责管理当前场上某一阵营的信息，并存储该阵营对应的智能指针shared_ptr。小骷髅id给法师自己算
class  UnitList{ 
    private:
    std::vector<std::shared_ptr<Unit>> lst_; //注意到spawnenemyunit需要共享指针，所以此处应做兼容
    public:
    UnitList(settle stage);
    ~UnitList();
    void DragonSoul(std::shared_ptr<class Unit> unit);
    void Addskel(const std::string& id,const std::string& name,int hp,int atk);
    std::vector<class Unit*> findalive();
};

}  // namespace abyss
#endif  // ARMY_MANAGER_H_
