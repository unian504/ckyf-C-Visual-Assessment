// ============================================================
//  魂火之约 · 构造函数、析构函数与 RAII
//
//  【本关目标】为 Unit 加上构造与析构函数，让对象的「出生」和「消亡」
//              都有明确的时机 —— 这是 C 里没有的机制。
//
//  C 的做法                          C++ 的做法
//  -------------------------------   ---------------------------------
//  struct Unit u;  // 未初始化         Unit u("阿德里安", 100, 18);  // 构造
//  void unit_init(Unit* u, ...);     // 不需要单独 init 函数
//  void unit_destroy(Unit* u);       ~Unit() 自动被调用
//  free(p);  // 忘了就泄漏            RAII：出作用域自动析构
//
//  ────────────────────────────────────────────────────────────
//  【怎么作答】
//  每个知识点都给了**完整写法**，在它下方留白处照着打一遍。
//  一共 5 个知识点。全部写对，判题就会看到 CTOR / DESTROY 配对。
//  ────────────────────────────────────────────────────────────
// ============================================================

#include <iostream>
#include <string>
#include <utility>
using namespace std;

class Unit {
 public:
  // ============================================================
  //  知识点 1：初始化列表
  //
  //  语法：
  //    · 构造函数参数表后面加冒号，开始写初始化列表
  //    · 顺序要和成员声明顺序一致（这里是 name_ / hp_ / atk_）
  //    · 为什么用它：成员「直接以目标值构造」，
  //      不会先默认构造一次再赋值，少一次无用功
  //    · std::move(name) 把参数里的字符串「搬」进成员，避免深拷贝
  //    · 要 #include <utility> 才能用 std::move
  //
  //  写法（照抄一遍）：
  //      Unit(std::string name, int hp, int atk)
  //          : name_(std::move(name)), hp_(hp), atk_(atk) {
  //        // 函数体在知识点 2 里补
  //      }
  //
  //  >>> 知识点 1：在下面写构造函数（先只写初始化列表和空函数体）<<<
  Unit(std::string name, int hp, int atk):name_(std::move(name)),hp_(hp),atk_(atk){
        std::cout << "CTOR " << name_ << '\n';
      }

  // ============================================================
  //  知识点 2：构造函数体里做「对象出生」该做的事
  //
  //  语法：
  //    · 初始化列表负责赋初值，函数体负责「额外动作」
  //    · 这里我们要在构造时打印一行 CTOR，判题靠它数构造次数
  //    · 注意 '\n' 用单引号（字符），不要用双引号
  //
  //  写法（照抄一遍，加在上面的函数体里）：
  //        std::cout << "CTOR " << name_ << '\n';
  //
  //  >>> 知识点 2：把这一行加到上面构造函数的 { } 里 <<<
  //  （提示：也可以现在就回头，把知识点 1 和 2 合起来写完整）


  // ============================================================
  //  知识点 3：析构函数
  //
  //  语法：
  //    · 函数名是「~类名」，没有参数，没有返回类型
  //    · 不能重载（只能有一个），不能带参数
  //    · 对象离开作用域时**自动调用**，不需要你手动调
  //    · 这里打印一行 DESTROY，判题靠它数析构次数
  //
  //  写法（照抄一遍）：
  //      ~Unit() {
  //        std::cout << "DESTROY " << name_ << '\n';
  //      }
  //
  //  >>> 知识点 3：在下面写析构函数 <<<
       ~Unit() {
            std::cout << "DESTROY " << name_ << '\n';
         }
  


  // ============================================================
  //  知识点 4：RAII 的效果 —— 作用域决定生命周期
  //
  //  这一段**不用你写**（main 里已经准备好了），但你写对前三个知识点后，
  //  会看到这样的输出：
  //      CTOR 阿德里安
  //      CTOR 哥布林斥候
  //      ……战斗过程……
  //      DESTROY 哥布林斥候
  //      DESTROY 阿德里安
  //
  //  注意析构顺序和构造顺序**相反**：后构造的先析构（像栈一样）。
  //  这就是 RAII —— 资源的释放时机由作用域自动保证，
  //  不需要记得在每条 return 路径上写 free。


  // ============================================================
  //  知识点 5：只读接口 + 扣血
  //
  //  这一关把访问器一并写全，方便你对照「const 成员函数」的写法。
  //
  //  写法（照抄一遍）：
  //      const std::string& Name() const { return name_; }
  //      int Hp() const { return hp_; }
  //      int Atk() const { return atk_; }
  //      bool Alive() const { return hp_ > 0; }
  //
  //      int TakeDamage(int damage) {
  //        const int actual = damage < hp_ ? damage : hp_;
  //        hp_ -= actual;
  //        return actual;
  //      }
  //
  //      void Announce(const char* id) const {
  //        std::cout << "SPAWN " << id << ' ' << name_ << ' ' << hp_ << ' '
  //                  << atk_ << '\n';
  //      }
  //
  //  >>> 知识点 5：在下面写这六个函数 <<<
         const std::string& Name() const { return name_; }
         int Hp() const { return hp_; }
         int Atk() const { return atk_; }
         bool Alive() const { return hp_ > 0; }
    
          int TakeDamage(int damage) {
            const int actual = damage < hp_ ? damage : hp_;
            hp_ -= actual;
            return actual;
          }
    
          void Announce(const char* id) const {
            std::cout << "SPAWN " << id << ' ' << name_ << ' ' << hp_ << ' '
                      << atk_ << '\n';
          }


 private:
  std::string name_;
  int hp_;
  int atk_;
};

// ============================================================
//  以下战斗循环已经写好，不需要你改。
// ============================================================
int main() {
  {
    // 对象在这里构造（写对知识点 1、2 后应该输出两行 CTOR）
    Unit hero("阿德里安", 100, 18);
    Unit goblin("哥布林斥候", 60, 12);

    hero.Announce("hero");
    goblin.Announce("goblin");
    std::cout << "MSG 石门在身后合拢，战斗开始！\n";

    bool finished = false;
    int guard = 0;
    while (!finished && guard < 200) {
      ++guard;

      if (hero.Alive() && goblin.Alive()) {
        const int dmg = goblin.TakeDamage(hero.Atk());
        std::cout << "ATTACK hero goblin " << dmg << '\n';
        if (!goblin.Alive()) std::cout << "DIE goblin\n";
      }

      if (goblin.Alive() && hero.Alive()) {
        const int dmg = hero.TakeDamage(goblin.Atk());
        std::cout << "ATTACK goblin hero " << dmg << '\n';
        if (!hero.Alive()) std::cout << "DIE hero\n";
      }

      if (!hero.Alive() || !goblin.Alive()) finished = true;
    }

    std::cout << (hero.Alive() ? "WIN" : "LOSE") << '\n';
  }
  // ← 对象离开作用域，析构函数自动执行（写对知识点 3 后输出两行 DESTROY）
  return 0;
}
