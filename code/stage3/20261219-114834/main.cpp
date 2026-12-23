// ============================================================
//  血脉分枝 · 继承与虚函数多态
//
//  【本关目标】熔岩区的新敌人「熔岩巨兽」有狂暴特性：
//              血量降到一半以下，攻击力翻倍。
//
//  C 的做法                          C++ 的做法
//  -------------------------------   ---------------------------------
//  用 type 字段 + switch 分支         virtual int Power() const 自动分派
//  if (e.type == RAGE) ...           monster->Power() 会调到派生类版本
//  函数指针表模拟虚函数表             编译器替你生成
//
//  ────────────────────────────────────────────────────────────
//  【怎么作答】
//  每个知识点都给了**完整写法**，在它下方留白处照着打一遍。
//  一共 6 个知识点。全部写对，多态才会生效、巨兽才会狂暴。
//  ────────────────────────────────────────────────────────────
// ============================================================

#include <iostream>
#include <memory>
#include <string>
#include <utility>
using namespace std;

class Unit {
 public:
  Unit(std::string id, std::string name, int hp, int atk)
      : id_(std::move(id)), name_(std::move(name)), hp_(hp), max_hp_(hp),
        atk_(atk) {}

  // ============================================================
  //  知识点 1：虚析构函数
  //
  //  语法：
  //    · 析构函数前加 virtual
  //    · 只要一个类可能被当作基类用（通过基类指针 delete），
  //      析构就必须是 virtual
  //    · 否则 delete 基类指针时，派生类的析构不会被调用 → 资源泄漏
  //
  //  写法（照抄一遍）：
  //      virtual ~Unit() = default;
  //  （= default 表示「用编译器生成的默认实现」，比写空函数体更清楚）
  //
  //  >>> 知识点 1：在下面写虚析构 <<<
         virtual ~Unit()=default;


  // ============================================================
  //  知识点 2：纯虚函数 —— 让基类变成「抽象类」
  //
  //  语法：
  //    · 声明末尾写 "= 0" 就变成纯虚函数
  //    · 含纯虚函数的类是抽象类，**不能直接实例化**
  //    · 每个派生类都必须实现它，否则派生类也是抽象的
  //    · 这里让每个派生类表态「自己是勇者还是敌人」
  //
  //  写法（照抄一遍）：
  //      virtual bool IsHero() const = 0;
  //
  //  >>> 知识点 2：在下面写纯虚函数 IsHero <<<
          virtual bool IsHero() const=0;


  // ============================================================
  //  知识点 3：虚函数 —— 允许派生类改写行为
  //
  //  语法：
  //    · 加 virtual，派生类可以 override 它
  //    · 加虚函数会引入 vtable（虚函数表），通过基类指针调用时
  //      运行期才决定调哪个版本 —— 这就是「多态」
  //    · 基类给一个默认实现（返回 atk_），派生类不写就用这个
  //
  //  写法（照抄一遍）：
  //      virtual int Power() const { return atk_; }
  //
  //  >>> 知识点 3：在下面写虚函数 Power <<<
          virtual int Power() const { return atk_; }


  // ============================================================
  //  知识点 4：只读访问器
  //
  //  写法（照抄一遍）：
  //      const std::string& Id() const { return id_; }
  //      const std::string& Name() const { return name_; }
  //      int Hp() const { return hp_; }
  //      int Atk() const { return atk_; }
  //      bool Alive() const { return hp_ > 0; }
  //
  //  >>> 知识点 4：在下面写这五个访问器 <<<
          const std::string& Id() const { return id_; }
          const std::string& Name() const { return name_; }
          int Hp() const { return hp_; }
          int Atk() const { return atk_; }
          bool Alive() const { return hp_ > 0; }


  // ============================================================
  //  知识点 5：扣血 + 登场
  //
  //  写法（照抄一遍）：
  //      int TakeDamage(int damage) {
  //        const int actual = damage < hp_ ? damage : hp_;
  //        hp_ -= actual;
  //        return actual;
  //      }
  //
  //      void Announce() const {
  //        std::cout << "SPAWN " << id_ << ' ' << name_ << ' ' << hp_ << ' '
  //                  << atk_ << '\n';
  //      }
  //
  //  >>> 知识点 5：在下面写这两个函数 <<<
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
  int max_hp_;
  int atk_;
};

// ============================================================
//  知识点 6：派生类 + override
//
//  语法：
//    · 继承写法：class Hero : public Unit { ... };
//    · public 继承表示「是一个」的关系
//    · override 写在函数声明末尾，让编译器检查「确实重写了基类虚函数」
//      —— 写错函数名或参数时会直接报错，是很重要的保险
//    · 派生类构造函数用初始化列表把参数转交给基类
//
//  下面三个类**都要你写**。照着注释里的完整写法打一遍：
//
//  ── Hero（勇者）──────────────────────────────────────────
//      class Hero : public Unit {
//       public:
//        Hero(std::string id, std::string name, int hp, int atk)
//            : Unit(std::move(id), std::move(name), hp, atk) {}
//        bool IsHero() const override { return true; }
//      };
//
//  ── Monster（普通敌人）────────────────────────────────────
//      class Monster : public Unit {
//       public:
//        Monster(std::string id, std::string name, int hp, int atk)
//            : Unit(std::move(id), std::move(name), hp, atk) {}
//        bool IsHero() const override { return false; }
//      };
//
//  ── RageMonster（狂暴敌人）────────────────────────────────
//  狂暴规则：血量降到一半或以下时，攻击力翻倍。
//  两个要点：
//    · 用一个私有辅助函数判断「是否已过半血」
//    · 判断用整数比较：hp_ * 2 <= max_hp_，不要用浮点
//
//      class RageMonster : public Unit {
//       public:
//        RageMonster(std::string id, std::string name, int hp, int atk)
//            : Unit(std::move(id), std::move(name), hp, atk) {}
//        bool IsHero() const override { return false; }
//        int Power() const override {
//          return Raged() ? atk_ * 2 : atk_;
//        }
//
//       private:
//        bool Raged() const { return hp_ * 2 <= max_hp_; }
//      };
//
//  >>> 知识点 6：在下面写三个派生类 <<<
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
class RageMonster : public Unit {
         public:
         RageMonster(std::string id, std::string name, int hp, int atk)
             : Unit(std::move(id), std::move(name), hp, atk) {}
         bool IsHero() const override { return false; }
         int Power() const override {
          return Raged() ? atk_ * 2 : atk_;
          }
         private:
         bool Raged() const { return hp_ * 2 <= max_hp_; }
        };



// ============================================================
//  以下战斗循环已经写好，不需要你改。
// ============================================================
int main() {
  std::unique_ptr<Unit> hero =
      std::make_unique<Hero>("hero", "阿德里安", 200, 24);
  std::unique_ptr<Unit> monster =
      std::make_unique<RageMonster>("magma", "熔岩巨兽", 100, 12);

  hero->Announce();
  monster->Announce();
  std::cout << "MSG 熔岩在脚下裂开，巨兽醒了。\n";

  bool finished = false;
  int guard = 0;
  while (!finished && guard < 300) {
    ++guard;

    if (hero->Alive() && monster->Alive()) {
      const int dmg = monster->TakeDamage(hero->Power());
      std::cout << "ATTACK hero magma " << dmg << '\n';
      if (!monster->Alive()) {
        std::cout << "DIE magma\n";
      }
    }

    if (monster->Alive() && hero->Alive()) {
      const int dmg = hero->TakeDamage(monster->Power());
      std::cout << "ATTACK magma hero " << dmg << '\n';
      if (!hero->Alive()) {
        std::cout << "DIE hero\n";
      }
    }

    if (!hero->Alive() || !monster->Alive()) finished = true;
  }

  std::cout << (hero->Alive() ? "WIN" : "LOSE") << '\n';
  return 0;
}
