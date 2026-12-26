#include "battle.h"
#include "unit.h"
#include "army_manager.h"
#include "stages.h"
#include "report.h"
namespace abyss {



void RunAllStages()
{
    int result = runstage1();
    if(result == 0) {
        Msg("这波卡了");
        return ;
    }
    // result = runstage2();
    // if(result == 0) {
    // Msg("饿啊——");
    // return ;
    // }
    // result = runstage3();
    // if(result == 0) {
    // Msg("（男人吸气）这不是外挂？");
    // return ;
    // }
    Msg("Let's gooooo!");
    std::cout << "WIN" << '\n';
}
}  // namespace abyss
