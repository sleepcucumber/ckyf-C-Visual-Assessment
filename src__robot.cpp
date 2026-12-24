#include "robot.h"

namespace abyss {
//Warrior
Warrior::Warrior(std::string id, std::string name, int hp, int atk,int armor) : Unit(std::string id, std::string name, int hp, int atk),armor_(armor)                              
{
    Announce();}
Warrior::~Warrior() = default;
bool Warrior::IsHero() const {return true;}
void Warrior::OnTurn(BattleContext& ctx) {} //这又是做什么的？不知道
int Warrior::TakeDamaged(int damage)
{
    int hurt = damage - armor_ > 0? damage-armor_ : 0;
    hurt = std::min(hurt,hp_);
    hp_ -= hurt;
    return hurt;
}
//Shield
Sheild::Sheild(std::string id, std::string name, int hp, int atk,int armor) : Unit(std::string id, std::string name, int hp, int atk),armor_(armor)
{Announce();}
Sheild::~Sheild() = default;
bool Sheild::IsHero() const{return true;}
void Sheild::OnTurn(BattleContext& ctx) {}
int Sheild::TakeDamaged(int damage)
{
    int hurt = damage - armor_ > 0? damage-armor_ : 0;
    hurt = std::min(hurt,hp_);
    hp_ -= hurt;
    return hurt;
}
//Cleric
Cleric::Cleric(std::string id, std::string name, int hp, int atk,int armor) : Unit(std::string id, std::string name, int hp, int atk),armor_(armor)
{Announce();}
Cleric::~Cleric() = default;
bool Cleric::IsHero() const{return true;}
void Cleric::OnTurn(BattleContext& ctx) {}
int Cleric::TakeDamaged(int damage)
{
    int hurt = damage - armor_ > 0? damage-armor_ : 0;
    hurt = std::min(hurt,hp_);
    hp_ -= hurt;
    return hurt;
}
int Recover(std::unique_ptr<Unit> hero)
{
    int r = 15;
    hero->HEAL(r);
    return r;
}
//用法：传入目标单位的智能指针.

}  // namespace abyss
//12.24，我方英雄单位除onturn函数外均已做完。记得补onturn定义，当前为空函数。