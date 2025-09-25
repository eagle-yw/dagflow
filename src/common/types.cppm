
export module dagflow:common.types;


import std; 

namespace dagflow {

// === type ===
export using Bytes = std::vector<std::uint8_t>;
export using BytesView = std::span<const std::uint8_t>;
export using Byte = std::uint8_t;
export using Size = std::size_t;

export using i32 = std::int32_t;
export using i64 = std::int64_t;
export using f32 = float;

// === Concepts ===
export template <typename T>
concept Copyable = std::is_copy_constructible_v<T> && std::is_copy_assignable_v<T>;

export template <typename T>
concept NonCopyable = !Copyable<T>;

export template <typename T>
concept Movable = std::is_move_constructible_v<T> && std::is_move_assignable_v<T>;

export template <typename T>
concept NonMovable = !Movable<T>;

} // namespace dagflow