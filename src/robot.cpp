#include "robot.h"
//onturn内，每次发起攻击行动时记得调用地方的alive，若非，则调用Die进行播报
namespace abyss {
//Warrior
Warrior::Warrior(std::string id, std::string name, int hp, int atk,int armor) : Unit(id, name, hp, atk),armor_(armor)                              
{
    Announce();}
Warrior::~Warrior() = default;
bool Warrior::IsHero() const {return true;}
void Warrior::OnTurn(BattleContext& ctx) {} //这又是做什么的？不知道
int Warrior::TakeDamage(int damage)
{
    int hurt = damage - armor_ > 0? damage-armor_ : 0;
    hurt = std::min(hurt,hp_);
    hp_ -= hurt;
    return hurt;
}
//Shield
Shield::Shield(std::string id, std::string name, int hp, int atk,int armor) : Unit(id,name, hp,atk),armor_(armor)
{Announce();}
Shield::~Shield() = default;
bool Shield::IsHero() const{return true;}
void Shield::OnTurn(BattleContext& ctx) {}
int Shield::TakeDamage(int damage)
{
    int hurt = damage - armor_ > 0? damage-armor_ : 0;
    hurt = std::min(hurt,hp_);
    hp_ -= hurt;
    return hurt;
}
//Cleric
Cleric::Cleric(std::string id, std::string name, int hp, int atk,int armor) : Unit(id, name, hp, atk),armor_(armor)
{Announce();}
Cleric::~Cleric() = default;
bool Cleric::IsHero() const{return true;}
void Cleric::OnTurn(BattleContext& ctx) {}
int Cleric::TakeDamage(int damage)
{
    
    int hurt = damage - armor_ > 0? damage-armor_ : 0;
    hurt = std::min(hurt,hp_);
    hp_ -= hurt;
    return hurt;
}
void Cleric::Recover(Unit* hero)
{
    //多一步“寻找伤势最重的队友”的步骤，在onturn里实现
    int r = 15;
    hero->Heal(r);
}
//用法：传入目标单位的智能指针.

}  // namespace abyss
//12.24，我方英雄单位除onturn函数外均已做完。记得补onturn定义，当前为空函数。