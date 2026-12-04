#include <iostream>
#include "storage/kv_store.hpp"

int main() {
    kv::kv_store store;
    std::cout << "mini-kv initialized (keys: " << store.size() << ")\n";
    return 0;
}