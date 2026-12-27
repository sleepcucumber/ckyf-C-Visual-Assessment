// 三关配置的声明
#ifndef STAGES_H_
#define STAGES_H_

namespace abyss {

// 在这里声明构造三关的函数
class danger : public BattleContext{

};
class simple : public BattleContext{
    UnitList mster_;
    UnitList hero_;
    int round_;
    public:
    simple(settle mons,settle hero);
    ~simple();
    void SpawnEnemy(const std::string& id, const std::string& name,int hp, int atk) override;
    void SpawnEnemyUnit(std::shared_ptr<class Unit> unit) override;
    std::vector<class Unit*> AliveOf(bool hero_side) override;
    void Petrify(const std::string& unit_id, int turns) override;
    bool gameover();
    int startturn(simple stage);          
};

typedef struct settle{
    std::vector<std::string> idlst;
    std::vector<std::string> namelst;
    std::vector<int> hplst;
    std::vector<int> atklst;    
} settle;

int runstage1(void);    //0为lose,1为win
int runstage2(void);
int runstage3(void);
}  // namespace abyss

#endif  // STAGES_H_
