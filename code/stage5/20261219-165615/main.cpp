
// ============================================================
//  缚魂塔 · 智能指针与所有权
//
//  【本关目标】用智能指针替代 C 的 malloc/free，并理解三种所有权。
//
//  C 的做法                          C++ 的做法
//  -------------------------------   ---------------------------------
//  Unit* u = malloc(...);            auto u = std::make_unique<Unit>(...);
//  free(u);  // 忘了就泄漏           自动释放，不可能忘
//  多个指针指向同一块，谁 free？       shared_ptr 引用计数，最后一个释放
//  双向引用互相持有                  一方用 weak_ptr 打破循环
//
//  ────────────────────────────────────────────────────────────
//  【怎么作答】
//  每个知识点都给了**完整写法**，在它下方留白处照着打一遍。
//  一共 6 个知识点。判题会检查 CTOR / DESTROY 数量：
//  用错智能指针会导致对象不析构，直接判错。
//  ────────────────────────────────────────────────────────────
// ============================================================

#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

// 灵魂核心：被多个单位共享
struct SoulCore {
  std::string name;
  explicit SoulCore(std::string n) : name(std::move(n)) {}
};

class Unit {
 public:
  Unit(std::string id, std::string name, int hp, int atk)
      : id_(std::move(id)), name_(std::move(name)), hp_(hp), atk_(atk) {
    std::cout << "CTOR " << id_ << '\n';
  }
  virtual ~Unit() { std::cout << "DESTROY " << id_ << '\n'; }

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

  // ============================================================
  //  知识点 3：std::shared_ptr 成员 —— 「共享所有权」
  //
  //  语法：
  //    · std::shared_ptr<T> 内部有一个**引用计数**
  //    · 每拷贝一次计数 +1，每销毁一次 -1，归零时才 delete
  //    · 所以多个对象可以「共同拥有」同一份数据，最后一个用完的负责释放
  //    · 用 std::move 把参数搬进成员，少一次计数增减
  //
  //  写法（照抄一遍）：
  //      void AttachCore(std::shared_ptr<SoulCore> core) {
  //        core_ = std::move(core);
  //      }
  //
  //  >>> 知识点 3：在下面写 AttachCore <<<
        void AttachCore(std::shared_ptr<SoulCore> core) {
          core_ = std::move(core);
        }


  // ============================================================
  //  知识点 4：std::weak_ptr 成员 —— 「观察但不拥有」
  //
  //  语法：
  //    · std::weak_ptr<T> 不增加引用计数，所以不会影响对象何时销毁
  //    · 它解决的问题是**循环引用**：
  //        A 持 shared_ptr 指向 B，B 也持 shared_ptr 指向 A
  //        → 两边计数都永远 ≥ 1 → 谁都不会释放 → 内存泄漏
  //      把其中一边改成 weak_ptr，环就断了
  //    · 用之前要用 lock() 先「升级」成 std::shared_ptr：
  //        if (auto sp = weak.lock()) { /* sp 有效 */ } else { /* 已销毁 */ }
  //
  //  写法（照抄一遍）：
  //      void WatchCore(std::weak_ptr<SoulCore> core) {
  //        core_watch_ = core;
  //      }
  //
  //      std::string WatchedName() const {
  //        if (auto locked = core_watch_.lock()) {
  //          return locked->name;
  //        }
  //        return "（已消散）";
  //      }
  //
  //  >>> 知识点 4：在下面写 WatchCore 和 WatchedName <<<
       void WatchCore(std::weak_ptr<SoulCore> core) {
          core_watch_ = core;
        }
  
        std::string WatchedName() const {
          if (auto locked = core_watch_.lock()) {
            return locked->name;
          }
          return "（已消散）";
        }

 private:
  std::string id_;
  std::string name_;
  int hp_;
  int atk_;
  // >>> 知识点 3 的成员：在下面加 std::shared_ptr<SoulCore> core_; <<<
  std::shared_ptr<SoulCore> core_;
  // >>> 知识点 4 的成员：在下面加 std::weak_ptr<SoulCore> core_watch_; <<<
  std::weak_ptr<SoulCore> core_watch_;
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

int main() {
  {
    // ============================================================
    //  知识点 1：std::unique_ptr —— 「独占所有权」
    //
    //  语法：
    //    · std::unique_ptr<T> 独占对象，同一时刻只能有一个持有者
    //    · 不能拷贝，只能 std::move 转移
    //    · 脱离作用域时自动 delete —— 这就是 RAII
    //    · 用 std::make_unique<T>(...) 创建，比 new 安全：
    //        异常安全、不写 delete、不和裸指针混用
    //
    //  写法（照抄一遍）：
    //      std::vector<std::unique_ptr<Unit>> units;
    //      units.push_back(std::make_unique<Hero>("hero", "缚魂者", 110, 15));
    //      units.push_back(std::make_unique<Monster>("wisp_a", "游魂甲", 45, 9));
    //      units.push_back(std::make_unique<Monster>("wisp_b", "游魂乙", 45, 9));
    //
    //  >>> 知识点 1：在下面写这三行（替换掉空的声明）<<<
          std::vector<std::unique_ptr<Unit>> units;
          units.push_back(std::make_unique<Hero>("hero", "缚魂者", 110, 15));
          units.push_back(std::make_unique<Monster>("wisp_a", "游魂甲", 45, 9));
          units.push_back(std::make_unique<Monster>("wisp_b", "游魂乙", 45, 9));

    // ============================================================
    //  知识点 2：std::shared_ptr —— 「共享所有权」
    //
    //  语法：
    //    · std::make_shared<T>(...) 创建，比 std::shared_ptr<T>(new T) 更高效
    //      （一次分配同时放对象和控制块）
    //    · 两只游魂共享同一个核心：把同一个 std::shared_ptr 分别交给它们
    //    · 此时引用计数是 3（shared_core 自己 + 两个成员）
    //    · 可以用 shared_core.use_count() 查看当前计数
    //
    //  写法（照抄一遍）：
    //      auto shared_core = std::make_shared<SoulCore>("共鸣之核");
    //      units[1]->AttachCore(shared_core);
    //      units[2]->AttachCore(shared_core);
    //
    //  >>> 知识点 2：在下面写这三行 <<<
          auto shared_core = std::make_shared<SoulCore>("共鸣之核");
          units[1]->AttachCore(shared_core);
          units[2]->AttachCore(shared_core);


    // ============================================================
    //  知识点 5：std::weak_ptr 的用法 —— 观察而不延长生命
    //
    //  语法：
    //    · std::weak_ptr 可以从 std::shared_ptr 构造，不增加计数
    //    · 用 lock() 临时升级成 std::shared_ptr 才能访问对象
    //    · 对象已销毁时 lock() 返回空的 std::shared_ptr，
    //      所以必须用 if 判断，不能直接解引用
    //
    //  写法（照抄一遍）：
    //      std::weak_ptr<SoulCore> observer = shared_core;
    //      if (auto locked = observer.lock()) {
    //        core_name = locked->name;      // 只取名字，先不输出
    //      }
    //
    //  >>> 知识点 5：在下面写这三行 <<<
          std::weak_ptr<SoulCore> observer = shared_core;
          if (auto locked = observer.lock()) {
            shared_ptr  core_name = locked->name;      // 只取名字，先不输出
          }
    std::string core_name;

    for (const auto& u : units) u->Announce();
    std::cout << "MSG 塔顶的灵火忽明忽暗。\n";
    std::cout << "MSG 共鸣之核已唤醒：" << core_name << '\n';

    // ============================================================
    //  以下战斗循环与胜负判定已经写好，不需要你改。
    // ============================================================
    bool finished = false;
    int guard = 0;
    while (!finished && guard < 300) {
      ++guard;

      for (const auto& actor : units) {
        if (!actor->Alive()) continue;

        Unit* target = nullptr;
        for (const auto& other : units) {
          if (other->Alive() && other->IsHero() != actor->IsHero()) {
            target = other.get();
            break;
          }
        }
        if (target == nullptr) {
          finished = true;
          break;
        }

        const int dmg = target->TakeDamage(actor->Power());
        std::cout << "ATTACK " << actor->Id() << ' ' << target->Id() << ' '
                  << dmg << '\n';
        if (!target->Alive()) {
          std::cout << "DIE " << target->Id() << '\n';
        }
      }
    }

    // ============================================================
    //  知识点 6：观察对象销毁之后
    //
    //  语法：
    //    · 让 shared_core 提前 reset()，引用计数减 1
    //    · 但两只游魂还持有它，所以对象**还没销毁**
    //    · 只有当 units 也离开作用域时，计数归零，核心才真正销毁
    //
    //  注意：这一段**不输出任何事件**。
    //  判题按事件序列比对，多打一行 MSG 就会整体错位，
    //  所以这里只用代码验证「观察者还在」，结果不打印。
    //
    //  写法（照抄一遍）：
    //      shared_core.reset();
    //      const bool core_still_alive = !observer.expired();
    //      (void)core_still_alive;        // 只是验证，不输出
    //
    //  >>> 知识点 6：在下面写这一段 <<<
    shared_core.reset();
          const bool core_still_alive = !observer.expired();
          (void)core_still_alive;

    bool hero_alive = false;
    for (const auto& u : units) {
      if (u->IsHero() && u->Alive()) {
        hero_alive = true;
        break;
      }
    }
    std::cout << (hero_alive ? "WIN" : "LOSE") << '\n';
  }
  return 0;
}
