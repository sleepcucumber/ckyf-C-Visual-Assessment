#include "enemy.h"
#include "report.h"
#include "stages.h"
#include "army_manager.h"
#include <cmath> //查了下四舍五入的资料，std::round采用中点远离零的舍入方式，返回的是double,参数也是double（有重载）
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
    void Mage::OnTurn (BattleContext& ctx) {
        turn_++;
        if(turn_%3 == 0)
        {
            this->Summon(ctx);
        }
        this->Recover(ctx);
    }
    void Mage::Summon(BattleContext& ctx){
        std::string id = "skel" + id_;
        ctx.SpawnEnemy(id,"小骷髅",35,11);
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
}  // namespace abyss
