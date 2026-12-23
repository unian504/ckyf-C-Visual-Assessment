// ============================================================
//  枯骨陵寝 · vector 与 STL 算法
//
//  【本关目标】用 STL 算法替换手写循环。
//
//  C 的做法                          C++ 的做法
//  -------------------------------   ---------------------------------
//  Unit arr[10]; int n = 0;          std::vector<Unit> arr;
//  for (i=0; i<n; i++) if (...)       std::min_element(b, e, lambda)
//  手写循环判断存在                   std::find_if(b, e, lambda)
//  手写计数器                         std::count_if(b, e, lambda)
//
//  ────────────────────────────────────────────────────────────
//  【怎么作答】
//  每个知识点都给了**完整写法**，在它下方留白处照着打一遍。
//  一共 4 个知识点。下面的 Unit / Hero / Monster 类和 main 里的
//  战斗循环都已经写好，不用改。
//  ────────────────────────────────────────────────────────────
// ============================================================
#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace std;

class Unit {
 public:
  Unit(std::string id, std::string name, int hp, int atk)
      : id_(std::move(id)), name_(std::move(name)), hp_(hp), atk_(atk) {}
  virtual ~Unit() = default;

  virtual bool IsHero() const = 0;
  virtual int Power() const { return atk_; }

  const std::string& Id() const { return id_; }
  const std::string& Name() const { return name_; }
  int Hp() const { return hp_; }
  int Atk() const { return atk_; }
  bool Alive() const { return hp_ > 0; }

  int TakeDamage(int damage) {
    const int actual = damage < hp_ ? damage : hp_;
    hp_ -= actual;
    return actual;
  }

  void Announce() const {
    std::cout << "SPAWN " << id_ << ' ' << name_ << ' ' << hp_ << ' '
              << atk_ << '\n';
  }

 protected:
  std::string id_;
  std::string name_;
  int hp_;
  int atk_;
};

class Hero : public Unit {
 public:
  Hero(std::string id, std::string name, int hp, int atk)
      : Unit(std::move(id), std::move(name), hp, atk) {}
  bool IsHero() const override { return true; }
};

class Monster : public Unit {
 public:
  Monster(std::string id, std::string name, int hp, int atk)
      : Unit(std::move(id), std::move(name), hp, atk) {}
  bool IsHero() const override { return false; }
};

// ============================================================
//  知识点 1：迭代器区间 —— STL 算法的「找对象」方式
//
//  语法：
//    · STL 算法不接收容器，而接收「一对迭代器」左闭右开区间 [begin, end)
//    · .begin() 指向第一个元素，.end() 指向「最后一个元素的**下一个**」，
//      它是哨兵，不能解引用
//    · 所有算法都是这个形状：std::xxx(first, last, ...)
//    · 好处：同一套算法既能用 vector，也能用数组、list、字符串
//
//  写法（照抄一遍，这是一个空函数的签名示范）：
//      int CountAliveEnemies(
//          const std::vector<std::unique_ptr<Unit>>& units) {
//        // 函数体在知识点 2 里写
//      }
//
//  >>> 知识点 1：在下面写 CountAliveEnemies 的函数签名和一对大括号 <<<
        int CountAliveEnemies(
          const std::vector<std::unique_ptr<Unit>>& units) {
         return static_cast<int>(std::count_if(
            units.begin(), units.end(),
            [](const std::unique_ptr<Unit>& u) {
              return !u->IsHero() && u->Alive();
            }));
       }


// ============================================================
//  知识点 2：std::count_if —— 按条件计数
//
//  语法：
//    · 头文件 <algorithm>
//    · 签名：std::count_if(first, last, pred) → 返回满足 pred 的元素个数
//    · pred 可以是函数、函数对象或 lambda
//    · lambda 写法：[捕获列表](参数) { 函数体 }
//        这里不需要捕获外部变量，所以捕获列表写 []
//
//  完整写法（照抄一遍，替换掉上面整个 CountAliveEnemies 函数）：
//      int CountAliveEnemies(
//          const std::vector<std::unique_ptr<Unit>>& units) {
//        return static_cast<int>(std::count_if(
//            units.begin(), units.end(),
//            [](const std::unique_ptr<Unit>& u) {
//              return !u->IsHero() && u->Alive();
//            }));
//      }
//
//  注意：count_if 返回的是 ptrdiff_t（有符号整数），
//        直接当 int 用可能报警告，所以加 static_cast<int>。
//
//  >>> 知识点 2：把 CountAliveEnemies 改成上面的 count_if 版本 <<<


// ============================================================
//  知识点 3：std::find_if —— 找第一个满足条件的元素
//
//  语法：
//    · 签名：std::find_if(first, last, pred) → 返回迭代器
//    · 找到就返回指向它的迭代器，找不到返回 last
//    · 所以判断「有没有找到」要跟 end() 比：
//          std::find_if(b, e, pred) != e
//    · 要取元素本身，用 *it 解引用
//
//  完整写法（照抄一遍，写成一个新函数）：
//      Unit* FirstAliveEnemy(
//          const std::vector<std::unique_ptr<Unit>>& units) {
//        const auto it = std::find_if(
//            units.begin(), units.end(),
//            [](const std::unique_ptr<Unit>& u) {
//              return !u->IsHero() && u->Alive();
//            });
//        return it == units.end() ? nullptr : it->get();
//      }
//
//  >>> 知识点 3：在下面写 FirstAliveEnemy <<<
Unit* FirstAliveEnemy(
          const std::vector<std::unique_ptr<Unit>>& units) {
          const auto it = std::find_if(
              units.begin(), units.end(),
              [](const std::unique_ptr<Unit>& u) {
                return !u->IsHero() && u->Alive();
              });
          return it == units.end() ? nullptr : it->get();
      }


// ============================================================
//  知识点 4：std::min_element —— 找最小元素（带自定义比较）
//
//  语法：
//    · 签名：std::min_element(first, last[, comp]) → 返回迭代器
//    · 不传 comp 时用 operator<，但 Unit 没有，所以要自己给
//    · comp 的形式：(a, b) -> bool，表示「a 是否应该排在 b 前面」
//    · **必须满足严格弱序**：用 < ，不要用 <=
//      写错的话行为未定义（可能崩溃，也可能选错元素）
//
//  本关的难点：直接对整个区间取最小会选到**尸体**（血量 0）。
//  所以要先把活着的挑出来，再在里面找最小。
//
//  完整写法（照抄一遍）：
//      Unit* WeakestEnemy(const std::vector<std::unique_ptr<Unit>>& units,
//                         const Unit& actor) {
//        std::vector<Unit*> alive;
//        std::copy_if(units.begin(), units.end(),
//                     std::back_inserter(alive),
//                     [&actor](const std::unique_ptr<Unit>& u) {
//                       return u->Alive() && u->IsHero() != actor.IsHero();
//                     });
//        if (alive.empty()) return nullptr;
//        const auto it = std::min_element(
//            alive.begin(), alive.end(),
//            [](const Unit* a, const Unit* b) { return a->Hp() < b->Hp(); });
//        return *it;
//      }
//
//  说明：
//    · std::copy_if(first, last, 输出迭代器, pred) 把满足条件的拷贝到别处
//    · std::back_inserter(alive) 是「尾插迭代器」，需要 #include <iterator>
//    · 捕获列表 [&actor] 表示「按引用捕获外部变量 actor」
//
//  >>> 知识点 4：在下面写 WeakestEnemy <<<
Unit* WeakestEnemy(const std::vector<std::unique_ptr<Unit>>& units,
                         const Unit& actor) {
          std::vector<unique_ptr<Unit> alive;
          std::copy_if(units.begin(), units.end(),
                     std::back_inserter(alive),
                     [&actor](const std::unique_ptr<Unit>& u) {
                      return u->Alive() && u->IsHero() != actor.IsHero();
                     });
       if (alive.empty()) return nullptr;
        const auto it = std::min_element(
           alive.begin(), alive.end(),
            [](const unique_ptr<Unit> a, const unique_ptr<Unit> b) { return a->Hp() < b->Hp(); });
        return it->get;
      }


int main() {
  std::vector<std::unique_ptr<Unit>> units;
  units.push_back(std::make_unique<Hero>("hero", "阿德里安", 140, 16));
  units.push_back(std::make_unique<Monster>("skel_a", "骷髅兵甲", 50, 8));
  units.push_back(std::make_unique<Monster>("skel_b", "骷髅兵乙", 30, 6));
  units.push_back(std::make_unique<Monster>("skel_c", "骷髅弓手", 40, 10));

  for (const auto& u : units) u->Announce();
  std::cout << "MSG 骨堆里传来咔哒声。\n";

  bool finished = false;
  int guard = 0;
  while (!finished && guard < 400) {
    ++guard;

    const int alive = CountAliveEnemies(units);
    if (alive == 0) break;

    Unit* hero = units[0].get();
    if (!hero->Alive()) break;

    Unit* target = WeakestEnemy(units, *hero);
    if (target == nullptr) break;

    if (hero->Alive() && target->Alive()) {
      const int dmg = target->TakeDamage(hero->Power());
      std::cout << "ATTACK hero " << target->Id() << ' ' << dmg << '\n';
      if (!target->Alive()) {
        std::cout << "DIE " << target->Id() << '\n';
      }
    }

    for (const auto& u : units) {
      if (u->IsHero() || !u->Alive() || !hero->Alive()) continue;
      const int dmg = hero->TakeDamage(u->Power());
      std::cout << "ATTACK " << u->Id() << " hero " << dmg << '\n';
      if (!hero->Alive()) {
        std::cout << "DIE hero\n";
        break;
      }
    }

    if (!hero->Alive()) finished = true;
  }

  // ============================================================
  //  知识点 5：用 find_if 判胜负（最后一个考点）
  //
  //  完整写法（照抄一遍，替换掉下面这段手写循环）：
  //      const bool hero_alive =
  //          std::find_if(units.begin(), units.end(),
  //                       [](const std::unique_ptr<Unit>& u) {
  //                         return u->IsHero() && u->Alive();
  //                       }) != units.end();
  //
  //  >>> 知识点 5：把下面的手写循环改成上面这一句 <<<
        const bool hero_alive =
            std::find_if(units.begin(), units.end(),
                         [](const std::unique_ptr<Unit>& u) {
                           return u->IsHero() && u->Alive();
                         }) != units.end();
  
  std::cout << (hero_alive ? "WIN" : "LOSE") << '\n';
  return 0;
}
