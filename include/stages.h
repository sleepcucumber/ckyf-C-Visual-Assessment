// 三关配置的声明
#ifndef STAGES_H_
#define STAGES_H_

namespace abyss {

// 在这里声明构造三关的函数
typedef struct settle{
    std::vector<std::string> idlst;
    std::vector<std::string> namelst;
    std::vector<int> hplst;
    std::vector<int> atklst;    
} settle;

int runstage1(void);    //0为lose,1为win
int runstage2(void);
int runstage3(void);
}  // namespace abyss

#endif  // STAGES_H_
