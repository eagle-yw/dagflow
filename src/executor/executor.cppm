export module dagflow:executor;

import :common.types;

import std;

namespace dagflow {

namespace concepts {

template <typename T>
concept executor = requires(T t, std::function<void()> fn, Size n) {
  { t.start(n) } -> std::same_as<void>;
  { t.submit(fn) } -> std::same_as<void>;
  { t.stop() } -> std::same_as<void>;
} && std::movable<T> && !std::copyable<T>;

} // namespace concepts

export class Executor {
public:
  template <concepts::executor T>
  Executor(T &&impl_obj)
      : self_(std::make_unique<Model<T>>(std::forward<T>(impl_obj))) {}

  Executor(const Executor &) = delete;
  Executor &operator=(const Executor &) = delete;
  Executor(Executor &&) noexcept = default;
  Executor &operator=(Executor &&) noexcept = default;

  void start(Size n) { self_->start(n); }
  void submit(std::function<void()> fn) { self_->submit(std::move(fn)); }
  void stop() { self_->stop(); }

  template <typename T> auto as() -> T * {
    if (self_->type() == typeid(T)) {
      return &static_cast<Model<T> *>(self_.get())->impl_obj_;
    }
    return nullptr;
  }

private:
  struct Concept {
    virtual ~Concept() = default;
    virtual void start(Size n) = 0;
    virtual void submit(std::function<void()> fn) = 0;
    virtual void stop() = 0;
    virtual auto type() const -> const std::type_info & = 0;
  };

  template <concepts::executor T> struct Model : Concept {
    Model(T &&obj) : impl_obj_(std::move(obj)) {}

    void start(Size n) override { impl_obj_.start(n); }
    void submit(std::function<void()> fn) override {
      impl_obj_.submit(std::move(fn));
    }
    void stop() override { impl_obj_.stop(); }
    auto type() const -> const std::type_info & override { return typeid(T); }

    T impl_obj_; // 模板对象，实际执行器实现
  };

  std::unique_ptr<Concept> self_; // 类型擦除对象
};

} // namespace dagflow