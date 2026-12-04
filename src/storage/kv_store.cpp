#include "storage/kv_store.hpp"


namespace kv {
    // Implementation details would go here

    void kv_store::put(std::string key, std::string value) 
    {
        data_.insert_or_assign(std::move(key), std::move(value));
    }

    std::optional<std::string> kv_store::get(std::string_view key) const{
        auto it = data_.find(key);
        if(it != data_.end()) {
            return it->second;
        }
        return std::nullopt;
    }

    std::optional<std::string> kv_store::putandgetvalue(const std::string& key, const std::string& value) {
        put(key, value);
        return get(key);
    }

    bool kv_store::del(std::string_view key) {
        auto it = data_.find(key);
        if(it == data_.end()) {
            return false;
        }

        data_.erase(it); // Erase the key directly for string_view is not supported that's why we use the iterator
        return true;
    }

    bool kv_store::exists(std::string_view key) const {
        return data_.find(key) != data_.end();
    }

    std::size_t kv_store::size() const {
        return data_.size();
    }

    void kv_store::clear() {
        data_.clear();
    }
}