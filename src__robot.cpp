#include "robot.h"
//12.23写到这里了
namespace abyss {
//Warrior
Warrior::Warrior(std::string id, std::string name, int hp, int atk,int armor) : Unit(std::string id, std::string name, int hp, int atk),armor_(armor)                              
{}
Warrior::~Warrior() = default;
bool Warrior::IsHero() const {return true;}
int Power() const {} //这是做什么用的？
void Warrior::OnTurn(BattleContext& ctx) {} //这又是做什么的？不知道
int TakeDamaged(int damage)
{
    int hurt = 
}
//Shield

//Cleric



}  // namespace abyss
