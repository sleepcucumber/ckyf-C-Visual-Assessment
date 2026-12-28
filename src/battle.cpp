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
