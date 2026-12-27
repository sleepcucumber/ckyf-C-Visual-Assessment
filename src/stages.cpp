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
//对BattleContext的子类进行定义 simple用于前两关，danger用于第三关
//构造关卡时先输入monster再hero

    simple::simple(settle mons,settle hero) : mster_(mons) ,hero_(hero),round_(0){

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
        std::vector<class Unit*> lst1 = mster_.findalive();
        std::vector<class Unit*> lst2 = mster_.findalive();
        if(lst1.size() == 0 || lst2.size() == 0)
        {
            return true;
        }
        return false;
    }
    int simple::startturn(simple stage){  //1表示赢，2表示输,3表示继续
        round_++;
        std::string msg = "start round " + round_ +'!';
        Unit* s = nullptr;
        Msg(msg);
        if(round_ == 10)
        Msg("会赢吗");
        for(auto x : hero_.findalive())
        {
            if(hero_.findalive().size() == 0) {return 2;} //保险，吸取mage的s指针的教训
            if(x->Alive() == true)
            x->OnTurn(stage);
            if((mster_.findalive()).size() == 0)
            {return 1;}
        }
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
            if((hero_.findalive()).size() == 0)
            {return 2;}
        }
        if(s != nullptr)
        s->OnTurn(stage);   //bug:第一关和法师死后没有s
        return 3;
    }                

//应该有一个检查动作检测是否有一方团灭，最好是一动一检。这里选择放在startturn里，放onturn不好停止战斗

//切记，传参先传mst再传hero
int runstage1(void)    //0为lose,1为win
{
    settle hero{{"warrior","shield","cleric"},{"卡尔文","布莱恩","艾琳"},{150,180,130},{24,11,4}},
    monster{{"gob1","gob2","a1","a2","a3"},{"哥布林","哥布林","骷髅弓箭手","骷髅弓箭手","骷髅弓箭手"},{55,55,40,40,40},{16,16,12,12,12}};
    simple stage1(monster,hero);
    StageMark(1,"区区哥布林……借过一下");
    Msg("战斗开始！");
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
    simple stage2(monster,hero);
    StageMark(2,"深渊法师？哒哒哒哒哒……");
    Msg("战斗开始！");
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
    simple stage3(monster,hero);
    StageMark(3,"屠龙勇者？");
    Msg("战斗开始！");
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
