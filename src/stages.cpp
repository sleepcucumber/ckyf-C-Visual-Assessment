// 三关的敌人配置
//
// 每一关的敌人名单与数值见左侧任务简报的「关卡设计表」。
// 你要自己设计一种数据结构，把三关的配置表达出来。
#include<iostream>
#include<vector>
#include "stages.h"
#include "report.h"
#include "army_manager.h"
#include "enemy.h"
namespace abyss {

// 在这里定义三关的配置
// 在这里实现三关的主循环
// 对BattleContext的子类进行定义 simple用于前两关，danger用于第三关
// class danger : public BattleContext{    
//     UnitList mster_;
//     UnitList hero_;
//     int round_;
//     public:
//     danger(settle mons,settle hero);
//     ~danger();
//     void SpawnEnemy(const std::string& id, const std::string& name,int hp, int atk) override;
//     void SpawnEnemyUnit(std::shared_ptr<class Unit> unit) override;
//     std::vector<class Unit*> AliveOf(bool hero_side) override;
//     void Petrify(const std::string& unit_id, int turns) override;  
//     bool gameover();
//     int startturn(simple stage); 
// };

danger::danger(settle hero,settle mons) : hero_(hero),mster_(mons),round_(0),soul_(false),x_(0),cnt_(0),target_("None") {};
danger::~danger() = default;
void danger::SpawnEnemy(const std::string& id, const std::string& name,int hp, int atk) {
        mster_.Addskel(id,name,hp,atk);
    }
void danger::SpawnEnemyUnit(std::shared_ptr<class Unit> unit) 
    {
        soul_ = true;
        std::vector<class Unit*> lst1 = mster_.findalive();
        auto d = lst1[0];
        d->Heal(360);
        mster_.DragonSoul(unit);
    }
std::vector<class Unit*> danger::AliveOf(bool hero_side)  {
        std::vector<Unit*> output;
        if(hero_side)
        {
            output = mster_.findalive();
        } 
        else 
        {
            output = hero_.findalive();
        }
        return output;
    }
void danger::Petrify(const std::string& unit_id, int turns) {
        target_ = unit_id;
        cnt_ = turns;
    }
bool danger::gameover() {
        std::vector<class Unit*> lst1 = mster_.findalive();
        std::vector<class Unit*> lst2 = hero_.findalive();
        if(lst1.size() == 0 || lst2.size() == 0)
        {
            return true;
        }
        return false;
    }
void danger::cntcut()
{
    if(cnt_ != 0 && target_ != "None")
    {
        cnt_--;
    }
    else
    {
        cnt_ = 0;  
        target_ = "None";
    }
}
int danger::startturn(danger& stage){  //1表示赢，2表示输,3表示继续
        round_++;
        if(soul_ == true)
        for(auto x : hero_.findalive())
        {
            x->Heal(12);
        }
        for(auto x : hero_.findalive())
        {
            if(hero_.findalive().size() == 0) {return 2;} //保险，吸取mage的s指针的教训
            if(x->Alive() == true && !(x->Id() == target_ && cnt_ > 0))
            {
                if(x->Id() == "cleric" && target_ != "None" && cnt_ > 0)   //如果龙转阶段之后把石化的目标杀了呢？  在怪物总体结束行动后判定
                {
                    Petrify("None" , 0);
                }
                else {x->OnTurn(stage);}              
            }
            auto s = mster_.findalive();
            if(s.size() == 1 && s[0]->Id() == "dragon" && s[0]->Hp() <= 90 && soul_ == false)
            {
                auto k = std::make_shared<Soul>("soul","龙灵",90,28);
                SpawnEnemyUnit(k);
                x_ = 1;
            }
        }
        if(mster_.findalive().size() == 0)
            {return 1;}
        for(auto x : mster_.findalive())
        {
            if(mster_.findalive().size() == 0) {return 1;}
            if(x->Id() == "soul" && x_ == 1)
            {
                x_ = 0;
                continue;
            }
            if(x->Alive() == true)
            x->OnTurn(stage);
        }  
        if((hero_.findalive()).size() == 0)
            {return 2;}
        cntcut();
        int flag = 0; //用于寻找是否有活着的目标；若在下方循环找到，则flag = 1;
        for(auto x : hero_.findalive())
        {
            if(x->Id() == target_ && cnt_ > 0)
            flag = 1;
        }
        if(flag == 0)
        {
            target_ = "None";
            cnt_ = 0;
        }
        return 3;
    }
//净化时，艾琳负责传入（"None",0）
//我有一计：！直接检测到target不为none且轮到艾琳回合，我就不给她发onturn 了，直接净化不就好了




    simple::simple(settle hero,settle mons) : hero_(hero),mster_(mons) ,round_(0){

    }
    simple::~simple() = default;
    void simple::SpawnEnemy(const std::string& id, const std::string& name,int hp, int atk) {
        mster_.Addskel(id,name,hp,atk);
    }
    void simple::SpawnEnemyUnit(std::shared_ptr<class Unit> unit) 
    {
        auto x = unit->Hp();
        std::cout << x;
    }
    std::vector<class Unit*> simple::AliveOf(bool hero_side)  {
        std::vector<Unit*> output;
        if(hero_side)
        {
            output = mster_.findalive();
        } 
        else 
        {
            output = hero_.findalive();
        }
        return output;
    }
    void simple::Petrify(const std::string& unit_id, int turns) {
        //瞎胡写过一下unused
        std::cout << unit_id << turns << '\n';
    }
    bool simple::gameover() {
        std::vector<class Unit*> lst1 = hero_.findalive();
        std::vector<class Unit*> lst2 = mster_.findalive();
        if(lst1.size() == 0 || lst2.size() == 0)
        {
            return true;
        }
        return false;
    }
    int simple::startturn(simple& stage){  //1表示赢，2表示输,3表示继续
        round_++;
        Unit* s = nullptr;
        for(auto x : hero_.findalive())
        {
            if(hero_.findalive().size() == 0) {return 2;} //保险，吸取mage的s指针的教训
            if(x->Alive() == true)
            x->OnTurn(stage);
        }
        if(mster_.findalive().size() == 0) return 1;
        for(auto x : mster_.findalive())
        {
            if(x->Id() == "mage")
            {
                s = x;
                continue;
            }
            if(mster_.findalive().size() == 0) {return 1;}
            if(x->Alive() == true)
            x->OnTurn(stage);
        }
        if(s != nullptr)
        s->OnTurn(stage);
        if((hero_.findalive()).size() == 0)
            {return 2;}   //bug:第一关和法师死后没有s
        return 3;
    }                


//切记，传参先传mst再传hero
int runstage1(void)    //0为lose,1为win
{
    settle hero{{"warrior","shield","cleric"},{"卡尔文","布莱恩","艾琳"},{150,180,130},{24,11,4}},
    monster{{"gob1","gob2","a1","a2","a3"},{"哥布林","哥布林","骷髅弓箭手","骷髅弓箭手","骷髅弓箭手"},{55,55,40,40,40},{16,16,12,12,12}};
    StageMark(1,"区区哥布林……借过一下");
    simple stage1(hero,monster);
    while(true)//持续为真，让内部决定是否break
    {
        int result = stage1.startturn(stage1);
        if(result == 1)
        {
            return 1;
        }
        else if(result == 2)
        {
            return 0;
        }
    }
}
int runstage2(void)
{
    settle hero{{"warrior","shield","cleric"},{"卡尔文","布莱恩","艾琳"},{150,180,130},{24,11,4}},
    monster{{"mage","sg1","sg2"},{"深渊法师","重甲1","重甲2"},{130,75,75},{15,18,18}};
    StageMark(2,"深渊法师？哒哒哒哒哒……");
    simple stage2(hero,monster);
    while(true)//持续为真，让内部决定是否break
    {
        int result = stage2.startturn(stage2);
        if(result == 1)
        {
            return 1;
        }
        else if(result == 2)
        {
            return 0;
        }
    }
}
int runstage3(void)
{
    settle hero{{"warrior","shield","cleric"},{"卡尔文","布莱恩","艾琳"},{150,180,130},{24,11,4}},
    monster{{"dragon"},{"巨龙"},{360},{32}};
    StageMark(3,"屠龙勇者？");
    danger stage3(hero,monster);
    while(true)//持续为真，让内部决定是否break
    {
        int result = stage3.startturn(stage3);
        if(result == 1)
        {
            return 1;
        }
        else if(result == 2)
        {
            return 0;
        }
    }
}
//执行战斗的函数定义
};  // namespace abyss
