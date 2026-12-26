#include "battle.h"
#include "unit.h"
#include "army_manager.h"
#include "stages.h"
namespace abyss {

// 在这里实现三关的主循环
//对BattleContext的子类进行定义 simple用于前两关，danger用于第三关
class simple : public BattleContext{
    UnitList mster_;
    UnitList hero_;
    public:
    simple(settle hero,settle mons) : mster_(mons) ,hero_(hero){

    }
    ~simple() = default;
    void SpawnEnemy(const std::string& id, const std::string& name,int hp, int atk);
    void SpawnEnemyUnit(std::shared_ptr<class Unit> unit);
    std::vector<class Unit*> AliveOf(bool hero_side);
    void Petrify(const std::string& unit_id, int turns);                
};

class danger : public BattleContext{
    public:
    ~danger() = default;                          
};



int runstage1(void)    //0为lose,1为win
{

}
int runstage2(void)
{

}
int runstage3(void)
{

}
//执行战斗的函数定义
void abyss::RunAllStages()
{
    int result = runstage1();
    if(result == 0) {
        std::cout << "LOSE" << '\n';
        return ;
    }
    result = runstage2();
    if(result == 0) {
    std::cout << "LOSE" << '\n';
    return ;
    }
    result = runstage2();
    if(result == 0) {
    std::cout << "LOSE" << '\n';
    return ;
    }
    std::cout << "WIN" << '\n';
}
}  // namespace abyss
