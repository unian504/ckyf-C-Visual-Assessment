
// ============================================================
//  封印的准则 · struct 到 class 与封装
//
//  【本关目标】把 C 风格的「struct + 自由函数」改成 C++ 的封装类。
//
//  C 的做法                          C++ 的做法
//  -------------------------------   ---------------------------------
//  struct Unit { int hp; };          class Unit { private: int hp_; };
//  u.hp = 999;   // 谁都能改         u.hp_ = 999;  // 编译不通过
//  void damage(Unit* u, int d);      int Unit::TakeDamage(int d);
//  damage(&u, 10);                   u.TakeDamage(10);
//  const 只约束指针指向               const 成员函数承诺不修改对象
//
//  ────────────────────────────────────────────────────────────
//  【怎么作答】
//  下面每个知识点都给了**完整写法**，你要做的就是在它下方留白处
//  **照着打一遍**。打对了程序就跑得通；打错了编译会报错。
//  一共 5 个知识点，全部写完约 40 行。
//  ────────────────────────────────────────────────────────────
// ============================================================

#include <iostream>
#include <string>
#include <utility>

class Unit {
 public:
  // ============================================================
  //  知识点 1：class 与 private
  //
  //  语法：
  //    · class 和 struct 唯一的区别是默认访问权限：
  //        struct 默认 public，class 默认 private
  //    · 习惯上把数据成员放 private，对外只暴露函数
  //    · Google C++ Style 要求成员变量加下划线后缀：name_ / hp_ / atk_
  //
  //  写法（照抄一遍，写在类的最后面）：
  //      private:
  //       std::string name_;
  //       int hp_;
  //       int atk_;
  //
  //  >>> 知识点 1：在下面写 private 区和三个成员 <<<
         private:
           std::string name_;
           int hp_;
           int atk_;

  // ============================================================
  //  知识点 2：构造函数 + 初始化列表
  //
  //  语法：
  //    · 构造函数名与类名相同，没有返回类型
  //    · 初始化列表写在参数表后面，用冒号开始，逗号分隔
  //    · 它比在函数体里赋值更高效：成员直接以目标值构造
  //    · std::move 把字符串参数「搬」进成员，避免深拷贝
  //
  //  写法（照抄一遍）：
  //      Unit(std::string name, int hp, int atk)
  //          : name_(std::move(name)), hp_(hp), atk_(atk) {}
  //
  //  >>> 知识点 2：在下面写构造函数 <<<
         Unit(std::string name, int hp, int atk)
              : name_(std::move(name)), hp_(hp), atk_(atk) {}


  // ============================================================
  //  知识点 3：const 成员函数
  //
  //  语法：
  //    · 函数参数表后面加 const，表示「这个函数不修改对象」
  //    · 好处：编译器帮你检查；声明为 const 的对象也能调用它
  //    · 返回成员时用 const 引用（const std::string&），避免拷贝
  //
  //  写法（照抄一遍）：
  //      const std::string& Name() const { return name_; }
  //      int Hp() const { return hp_; }
  //      int Atk() const { return atk_; }
  //      bool Alive() const { return hp_ > 0; }
  //
  //  >>> 知识点 3：在下面写四个 const 成员函数 <<<
          const std::string& Name() const { return name_; }
          int Hp() const { return hp_; }
          int Atk() const { return atk_; }
          bool Alive() const { return hp_ > 0; }


  // ============================================================
  //  知识点 4：封装带来的「不变量保证」
  //
  //  这是本关最核心的一点：
  //    把 hp_ 设成 private，外部就不能直接写 hp_ = 999;
  //    所有扣血都必须走 TakeDamage()，于是「扣血不超过剩余血量」
  //    这条规则再也无法被绕过。
  //
  //  要求：
  //    · 返回**实际扣掉的血量**（不是传入的伤害值）
  //    · 实际扣血量不能超过剩余血量
  //    · 真的把 hp_ 减掉
  //    例如剩 6 血时受到 18 点伤害：实际只扣 6，返回 6，hp_ 变成 0
  //
  //  写法（照抄一遍）：
  //      int TakeDamage(int damage) {
  //        const int actual = damage < hp_ ? damage : hp_;
  //        hp_ -= actual;
  //        return actual;
  //      }
  //
  //  >>> 知识点 4：在下面写 TakeDamage <<<
           int TakeDamage(int damage) {
            const int actual = damage < hp_ ? damage : hp_;
            hp_ -= actual;
            return actual;
          }


  // ============================================================
  //  知识点 5：成员函数替换自由函数
  //
  //  语法：
  //    · 原来 C 里写 void announce(Unit* u, const char* id)，
  //      第一个参数永远是「自己」
  //    · 改成成员函数后，「自己」不用再传参，直接访问成员
  //    · 这个函数只读，所以也标 const
  //
  //  写法（照抄一遍）：
  //      void Announce(const char* id) const {
  //        std::cout << "SPAWN " << id << ' ' << name_ << ' ' << hp_ << ' '
  //                  << atk_ << '\n';
  //      }
  //
  //  >>> 知识点 5：在下面写 Announce <<<
           void Announce(const char* id) const {
            std::cout << "SPAWN " << id << ' ' << name_ << ' ' << hp_ << ' '
                      << atk_ << '\n';
          }
};

// ============================================================
//  以下是完整的战斗循环，已经写好了，不需要你改。
//  它调用你上面写的 Name() / Hp() / Atk() / Alive() / TakeDamage()。
//  只要上面五个知识点写对，它就能打出正确的战报。
// ============================================================
int main() {
  Unit hero("阿德里安", 100, 18);
  Unit goblin("哥布林斥候", 60, 12);

  hero.Announce("hero");
  goblin.Announce("goblin");
  std::cout << "MSG 石门在身后合拢，战斗开始！\n";

  bool finished = false;
  int guard = 0;
  while (!finished && guard < 300) {
    ++guard;

    // 勇者攻击哥布林
    if (hero.Alive() && goblin.Alive()) {
      const int dmg = goblin.TakeDamage(hero.Atk());
      std::cout << "ATTACK hero goblin " << dmg << '\n';
      if (!goblin.Alive()) {
        std::cout << "DIE goblin\n";
      }
    }

    // 哥布林反击
    if (goblin.Alive() && hero.Alive()) {
      const int dmg = hero.TakeDamage(goblin.Atk());
      std::cout << "ATTACK goblin hero " << dmg << '\n';
      if (!hero.Alive()) {
        std::cout << "DIE hero\n";
      }
    }

    if (!hero.Alive() || !goblin.Alive()) finished = true;
  }

  std::cout << (hero.Alive() ? "WIN" : "LOSE") << '\n';
  return 0;
}
