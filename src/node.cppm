export module dagflow:node;

import std;
import :common.types;
import :context;


namespace dagflow {


namespace concepts {

template <typename T>
concept node = requires(T t, Context &ctx, std::string_view sv) {
  { t.name() } -> std::same_as<std::string>;
  { t.load(sv) } -> std::same_as<void>;
  { t.process(ctx) } -> std::same_as<void>;  
};

} // namespace concepts

export class Node {
public:
  template <concepts::node T>
  Node(T &&impl_obj) : self_(std::make_unique<Model<T>>(std::forward<T>(impl_obj))) {}

  Node(const Node &) = delete;
  Node &operator=(const Node &) = delete;
  Node(Node &&) noexcept = default;
  Node &operator=(Node &&) noexcept = default;

  auto name() -> std::string { return self_->name(); }
  auto load(std::string_view path) -> void { self_->load(path); }

  auto process(Context &ctx) -> void { self_->process(ctx); }

  template <typename T> auto as() -> T * {
    if (self_->type() == typeid(T)) {
      return &static_cast<Model<T> *>(self_.get())->self_;
    }
    return nullptr;
  }

private:
  struct Concept {
    virtual ~Concept() = default;
    virtual auto name() -> std::string = 0;
    virtual auto load(std::string_view path) -> void = 0;
    virtual auto process(Context &ctx) -> void = 0;
    virtual auto type() const -> const std::type_info & = 0;
  };

  template <concepts::node T> struct Model : Concept {
    Model(T &&impl_obj) : impl_obj_(std::move(impl_obj)) {}

    auto name() -> std::string override { return impl_obj_.name(); }
    auto load(std::string_view path) -> void override { impl_obj_.load(path); }

    auto process(Context &ctx) -> void override { impl_obj_.process(ctx); }

    auto type() const -> const std::type_info & override { return typeid(T); }

    auto get() -> T & { return impl_obj_; }

    T impl_obj_;
  };

  std::unique_ptr<Concept> self_;
};

} // namespace dagflow