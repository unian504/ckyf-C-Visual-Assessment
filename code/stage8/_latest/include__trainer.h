// 训练场接口（只读）
//
//  Trainer 负责把三种训练场景跑起来。
//  **你不需要改这个文件**，但需要实现 trainer.cpp 里标了 TODO 的函数。
#ifndef TRAINER_H_
#define TRAINER_H_

#include <memory>
#include <string>
#include <vector>

#include "common.h"

namespace witch {

// 女巫的学徒：勇者方
class Apprentice : public Unit {
 public:
  Apprentice(std::string id, std::string name, int hp, int atk)
      : Unit(std::move(id), std::move(name), hp, atk) {}

  bool IsHero() const override { return true; }
};

// 训练用的木桩人偶：敌方，没有任何特殊行为
class Dummy : public Unit {
 public:
  Dummy(std::string id, std::string name, int hp, int atk)
      : Unit(std::move(id), std::move(name), hp, atk) {}

  bool IsHero() const override { return false; }
};

// 会「回血」的稻草人：血量低于一半时，每次攻击后自愈 4 点。
// 这是本关唯一需要你 override 的派生类。
class Scarecrow : public Unit {
 public:
  Scarecrow(std::string id, std::string name, int hp, int atk)
      : Unit(std::move(id), std::move(name), hp, atk) {}

  bool IsHero() const override { return false; }

  // >>> TODO 5 在这里写 Power() override <<<
  int Power() const override {
       const_cast<Scarecrow*>(this)->hp_ =std::min(hp_+4, max_hp_);
       return hp_ * 2 <= max_hp_ ? atk_ * 2 : atk_;

   }
};

// 三个训练场景
void TrainingGround1();   // 单体对练
void TrainingGround2();   // 群体对练
void TrainingGround3();   // 会回血的稻草人

}  // namespace witch

#endif  // TRAINER_H_
