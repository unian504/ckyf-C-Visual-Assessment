// 三关配置的声明
#ifndef STAGES_H_
#define STAGES_H_

#include "army_manager.h"

namespace abyss {

// 在这里声明构造三关的函数
extern vector<shared_ptr<Unit>> play;
void init();
void stage1();
void stage2();
void stage3();


}  // namespace abyss

#endif  // STAGES_H_
