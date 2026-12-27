#include "enemy.h"
#include "report.h"
#include "stages.h"
#include "army_manager.h"
#include <cmath> //查了下四舍五入的资料，std::round采用中点远离零的舍入方式，返回的是double,参数也是double（有重载）
#include <iterator> //可用std::size()求数组元素个数
namespace abyss {

// 在这里实现所有敌人类型
//我突然发现，我这么安排好像用不上ishero……
//无机制普通小怪
    EzEnemy::EzEnemy(std::string id, std::string name, int hp, int atk) :Unit(id,name,hp,atk)
    {Announce();}
    EzEnemy::~EzEnemy() =default;
    bool EzEnemy::IsHero() const {return false;};
    void EzEnemy::OnTurn (BattleContext& ctx) {
    auto aim = ctx.AliveOf(false);
    Unit* min = aim[0];
    for(auto x : aim)
    {
        if(x->Hp() < min->Hp())
        min = x;
        if(x->Id() == "shield")
        {
            min = x;
            break;
        }
    }
    auto dmg = min->TakeDamage(atk_);
    Attack(this->id_,min->Id(),dmg);
    if(min->Alive() == false)
    Die(min->Id());
    }

//第二关深渊法师
    Mage::Mage(std::string id, std::string name, int hp, int atk) : Unit(id,name,hp,atk) ,turn_(0),id_(1)
    {Announce();}
    Mage::~Mage() =default;
    bool Mage::IsHero() const {return false;}
    //之前忘了考虑怪物上限和小骷髅id更改了。现在补
    void Mage::OnTurn (BattleContext& ctx) {
        turn_++;
        if(turn_%3 == 0)
        {
            auto mst = ctx.AliveOf(true);
            if(std::size(mst) < 5)
                this->Summon(ctx);
        }
        this->Recover(ctx);
    }
    void Mage::Summon(BattleContext& ctx){
        std::string id = "skel" + id_;
        ctx.SpawnEnemy(id,"小骷髅",35,11);
        id_++;
    }
    void Mage::Recover(BattleContext& ctx)
{
    auto aim = ctx.AliveOf(false);
    Unit* max = aim[0];
    for(auto x : aim)
    {
        if(x->MaxHp() - x->Hp() > max->MaxHp() - max->Hp())
        max = x;
    }
    int r = 14;
    max->Heal(r);
}

//重甲
    Sage::Sage(std::string id, std::string name, int hp, int atk) : Unit(id,name,hp,atk){Announce();}
    Sage::~Sage() =default;
    bool Sage::IsHero() const {return false;};
    void Sage::OnTurn (BattleContext& ctx) {
    auto aim = ctx.AliveOf(false);
    Unit* min = aim[0];
    for(auto x : aim)
    {
        if(x->Hp() < min->Hp())
        min = x;
        if(x->Id() == "shield")
        {
            min = x;
            break;
        }
    }
    auto dmg = min->TakeDamage(atk_);
    Attack(this->id_,min->Id(),dmg);
    if(min->Alive() == false)
    Die(min->Id());
    }
    int Sage::TakeDamage(int damage) {
    int actual = (int)std::round(damage*0.7);
    actual = std::min(actual, hp_);
    hp_ -= actual;
    return actual;
    };

//龙
// class Dragon : public Unit{
//     int form_; //1冰霜，2烈焰，3岩石;构造时默认1
//     int turn_; //记录回合数，默认为0
//     float resist_;
//     int power_;
    Dragon::Dragon(std::string id, std::string name, int hp, int atk) : Unit(id,name,hp,atk),form_(1),turn_(1),resist_(0.5),power_(22) {Announce();}
    Dragon::~Dragon() =default;
    bool Dragon::IsHero() const {return false;}
    void Dragon::OnTurn (BattleContext& ctx) {
        if(turn_%4 == 0)
        {
            Change(ctx);
        }

        turn_++; //最后一步
    }
    int Dragon::TakeDamage(int damage) {
        int actual = (int)std::round(damage*resist_);
        actual = std::min(actual, hp_);
        hp_ -= actual;
        return actual;
    };
    int Dragon::Power() const {return power_;};
    void Dragon::Change(BattleContext& ctx) { //发动change时，应：1，调整数据 2，向接口发送石化指令（需先找到英雄方最高血量的id）
        switch (form_)
        {
            case 1:
            {
                power_ = 48;
                resist_ = 1.0;
                form_ ++;
                break;
            }
            case 2:
            {
                power_ = 32;
                resist_ = 0.9;
                form_ ++;
                break;
            }
            case 3:
            {
                power_ = 22;
                resist_ = 0.5;
                form_ = 1;
                break;
            }
        }
        auto aim = ctx.AliveOf(false);
        Unit* max = aim[0];
        for(auto x : aim)
        {
            if(x->Hp() > max->Hp())
            max = x;
        }
        ctx.Petrify(max->Id(),2);
    }
//龙灵
}  // namespace abyss
