#pragma once
#include <cstddef>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>

namespace kv {
class kv_store {
 public:
  void put(std::string key, std::string value);
  std::optional<std::string> get(std::string_view key) const;
  bool del(std::string_view key);
  bool exists(std::string_view key) const;
  std::size_t size() const;
  void clear();

 private:
  struct heterogeneous_hash {
    using is_transparent = void;
    std::size_t operator()(std::string_view key) const noexcept {
      return std::hash<std::string_view>{}(key);
    }
  };

  std::unordered_map<std::string, std::string, heterogeneous_hash,
                     std::equal_to<>>
      data_;
};
}  // namespace kv
