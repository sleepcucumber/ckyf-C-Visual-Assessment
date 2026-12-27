#include "robot.h"
#include "report.h"
//onturn内，每次发起攻击行动时记得调用地方的alive，若非，则调用Die进行播报
namespace abyss {
//Warrior
Warrior::Warrior(std::string id, std::string name, int hp, int atk) : Unit(id, name, hp, atk),armor_(2) ,is_petrified_(0)                             
{
    Announce();}
Warrior::~Warrior() = default;
bool Warrior::IsHero() const {return true;}
//注，aliveof括号里需要填是否为英雄阵营
void Warrior::OnTurn(BattleContext& ctx) {
    if(is_petrified_ > 0)
    {
        return ;
    }
    auto aim = ctx.AliveOf(true);
    Unit* min = aim[0];
    for(auto x : aim)
    {
        if(x->Hp() < min->Hp())
        {min = x;}
        if(x->Id() == "mage" || x->Id() == "soul")
        {
            min = x;
            break;
        }
    }
    auto dmg = min->TakeDamage(atk_);
    Attack(this->id_,min->Id(),dmg);
    if(min->Alive() == false)
    Die(min->Id());
} //负责回合内执行动作
int Warrior::TakeDamage(int damage)
{
    int hurt = damage - armor_ > 0? damage-armor_ : 0;
    hurt = std::min(hurt,hp_);
    hp_ -= hurt;
    return hurt;
}
//Shield
Shield::Shield(std::string id, std::string name, int hp, int atk) : Unit(id,name, hp,atk),armor_(4),is_petrified_(0)
{Announce();}
Shield::~Shield() = default;
bool Shield::IsHero() const{return true;}
void Shield::OnTurn(BattleContext& ctx) {
    if(is_petrified_ > 0)
    {
        return ;
    }
    auto aim = ctx.AliveOf(true);
    Unit* min = aim[0];
    for(auto x : aim)
    {
        if(x->Hp() < min->Hp())
        {min = x;}
        if(x->Id() == "mage" || x->Id() == "soul")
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
int Shield::TakeDamage(int damage)
{
    int hurt = damage - armor_ > 0? damage-armor_ : 0;
    hurt = std::min(hurt,hp_);
    hp_ -= hurt;
    return hurt;
}
//Cleric
Cleric::Cleric(std::string id, std::string name, int hp, int atk) : Unit(id, name, hp, atk),armor_(0),is_petrified_(0)
{Announce();}
Cleric::~Cleric() = default;
bool Cleric::IsHero() const{return true;}
void Cleric::OnTurn(BattleContext& ctx) {
    if(is_petrified_ > 0)
    {
        return ;
    }
    //补净化判定
    Recover(ctx);
}
//我试着做一个重载来区别两种关卡
int Cleric::TakeDamage(int damage)
{
    
    int hurt = damage - armor_ > 0? damage-armor_ : 0;
    hurt = std::min(hurt,hp_);
    hp_ -= hurt;
    return hurt;
}
void Cleric::Recover(BattleContext& ctx) //发现bug:血量最少不等于伤势最重，应用差值.同步修改法师
{
    auto aim = ctx.AliveOf(false);
    Unit* max = aim[0];
    for(auto x : aim)
    {
        if(x->MaxHp() - x->Hp() > max->MaxHp() - max->Hp())
        max = x;
    }
    int r = 15;
    max->Heal(r);
}

bool Cleric::Purify(BattleContext& ctx) //进行净化则返回true，否则返回false,用于判断onturn内是否执行治疗
{

}
//用法：传入目标单位的裸指针.

}  // namespace abyss
//12.24，我方英雄单位除onturn函数外均已做完。记得补onturn定义，当前为空函数。
//12.26 几乎完工，但石化判定还没写