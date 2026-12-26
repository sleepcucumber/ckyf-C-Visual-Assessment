#include "enemy.h"
#include "report.h"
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
    // Mage::Mage(std::string id, std::string name, int hp, int atk) : Unit(id,name,hp,atk) 
    // {Announce();}
    // Mage::~Mage() =default;
    // bool Mage::IsHero() const {return false;}
    // void Mage::OnTurn (BattleContext& ctx) {}
    // void Mage::Summon(BattleContext& ctx){} //召唤等名册和battlecontext做好再补,但应修改形参，多一个用于检查当前场上的敌人数量的参数
    // void Recover(Unit* enm)
    // {
    // //多一步“寻找伤势最重的怪物”的步骤
    // int r = 14;
    // enm->Heal(r);
    // }
    
}  // namespace abyss
