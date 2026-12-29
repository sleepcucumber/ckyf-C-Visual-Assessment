// 三关配置的声明
#ifndef STAGES_H_
#define STAGES_H_
#include "army_manager.h"
namespace abyss {

// 在这里声明构造三关的函数
class danger : public BattleContext{    
    UnitList hero_;
    UnitList mster_;
    int round_;
    std::string target_;
    int cnt_;
    bool soul_; //是否召唤过龙灵
    int x_;//是否为召唤龙灵后的首回合
    public:
    danger(settle hero,settle mons);
    ~danger();
    void SpawnEnemy(const std::string& id, const std::string& name,int hp, int atk) override;
    void SpawnEnemyUnit(std::shared_ptr<class Unit> unit) override;
    std::vector<class Unit*> AliveOf(bool hero_side) override;
    void Petrify(const std::string& unit_id, int turns) override;   //每个英雄单独设一个石化变量（bool） 和石化函数。先调Alifof获得Unit* 数组  
    bool gameover();
    void cntcut();
    int startturn(danger& stage); 
};
class simple : public BattleContext{
    UnitList hero_;
    UnitList mster_;
    int round_;
    public:
    simple(settle hero,settle mons);
    ~simple();
    void SpawnEnemy(const std::string& id, const std::string& name,int hp, int atk) override;
    void SpawnEnemyUnit(std::shared_ptr<class Unit> unit) override;
    std::vector<class Unit*> AliveOf(bool hero_side) override;
    void Petrify(const std::string& unit_id, int turns) override;
    bool gameover();
    int startturn(simple& stage);          
};


int runstage1(void);    //0为lose,1为win
int runstage2(void);
int runstage3(void);
}  // namespace abyss

#endif  // STAGES_H_
