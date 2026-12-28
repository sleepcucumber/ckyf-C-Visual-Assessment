#include "battle.h"
#include "stages.h"
namespace abyss {



void RunAllStages()
{
    int result = runstage1();
    if(result == 0) {
        return ;
    }
    result = runstage2();
    if(result == 0) {
    return ;
    }
    result = runstage3();
    if(result == 0) {
    return ;
    }
    std::cout << "WIN" << '\n';
}
}  // namespace abyss
