#include <gtest/gtest.h>

#include "storage/kv_store.hpp"

namespace {

TEST(KvStoreTest, StartsEmpty) {
    kv::kv_store store;

    EXPECT_EQ(store.size(), 0U);
    EXPECT_FALSE(store.exists("missing"));
}

TEST(KvStoreTest, PutAndGetValue) {
    kv::kv_store store;

    store.put("name", "Ada");

    const auto value = store.get("name");
    ASSERT_TRUE(value.has_value());
    EXPECT_EQ(*value, "Ada");
}

TEST(KvStoreTest, PutAndGetValueStoresAndReturnsValue) {
    kv::kv_store store;

    const auto value = store.putandgetvalue("name", "Ada");

    ASSERT_TRUE(value.has_value());
    EXPECT_EQ(*value, "Ada");
    EXPECT_TRUE(store.exists("name"));
    EXPECT_EQ(store.size(), 1U);
}

TEST(KvStoreTest, PutAndGetValueReturnsOverwrittenValue) {
    kv::kv_store store;
    store.put("name", "Ada");

    const auto value = store.putandgetvalue("name", "Grace");

    ASSERT_TRUE(value.has_value());
    EXPECT_EQ(*value, "Grace");
    EXPECT_EQ(store.size(), 1U);
}

TEST(KvStoreTest, PutOverwritesExistingValue) {
    kv::kv_store store;

    store.put("language", "C++");
    store.put("language", "Rust");

    ASSERT_TRUE(store.get("language").has_value());
    EXPECT_EQ(*store.get("language"), "Rust");
    EXPECT_EQ(store.size(), 1U);
}

TEST(KvStoreTest, MultipleKeysAreIndependent) {
    kv::kv_store store;

    store.put("first", "1");
    store.put("second", "2");

    ASSERT_TRUE(store.get("first").has_value());
    ASSERT_TRUE(store.get("second").has_value());
    EXPECT_EQ(*store.get("first"), "1");
    EXPECT_EQ(*store.get("second"), "2");
}

TEST(KvStoreTest, EmptyKeyAndEmptyValueAreSupported) {
    kv::kv_store store;

    store.put("", "");

    EXPECT_EQ(store.size(), 1U);
    ASSERT_TRUE(store.get("").has_value());
    EXPECT_EQ(*store.get(""), "");
    EXPECT_TRUE(store.exists(""));
}

TEST(KvStoreTest, GetMissingKeyDoesNotAddIt) {
    kv::kv_store store;

    EXPECT_FALSE(store.get("missing").has_value());
    EXPECT_EQ(store.size(), 0U);
}

TEST(KvStoreTest, ExistsReturnsStateForMissingAndExistingKeys) {
    kv::kv_store store;

    store.put("present", "value");

    EXPECT_TRUE(store.exists("present"));
    EXPECT_FALSE(store.exists("missing"));
}

TEST(KvStoreTest, DelRemovesExistingKey) {
    kv::kv_store store;

    store.put("remove-me", "value");

    EXPECT_TRUE(store.del("remove-me"));
    EXPECT_FALSE(store.exists("remove-me"));
    EXPECT_FALSE(store.get("remove-me").has_value());
    EXPECT_EQ(store.size(), 0U);
}

TEST(KvStoreTest, DelMissingKeyReturnsFalse) {
    kv::kv_store store;

    EXPECT_FALSE(store.del("missing"));
    EXPECT_EQ(store.size(), 0U);
}

TEST(KvStoreTest, ClearRemovesAllEntries) {
    kv::kv_store store;

    store.put("one", "1");
    store.put("two", "2");
    store.clear();

    EXPECT_EQ(store.size(), 0U);
    EXPECT_FALSE(store.exists("one"));
    EXPECT_FALSE(store.exists("two"));
}

TEST(KvStoreTest, ClearIsIdempotentAndStoreCanBeReused) {
    kv::kv_store store;

    store.clear();
    store.put("new-key", "new-value");
    store.clear();
    store.clear();

    EXPECT_EQ(store.size(), 0U);
    store.put("after-clear", "works");
    ASSERT_TRUE(store.get("after-clear").has_value());
    EXPECT_EQ(*store.get("after-clear"), "works");
}

TEST(KvStoreTest, StringViewLookupSupportsNonOwningKeys) {
    kv::kv_store store;
    const std::string key = "long-key";

    store.put(key, "value");
    const std::string_view key_view(key.data(), key.size());

    EXPECT_TRUE(store.exists(key_view));
    ASSERT_TRUE(store.get(key_view).has_value());
    EXPECT_EQ(*store.get(key_view), "value");
    EXPECT_TRUE(store.del(key_view));
}

TEST(KvStoreTest, ConstStoreSupportsReadOperations) {
    kv::kv_store store;
    store.put("read-only", "accessible");

    const kv::kv_store& read_only_store = store;

    EXPECT_EQ(read_only_store.size(), 1U);
    EXPECT_TRUE(read_only_store.exists("read-only"));
    ASSERT_TRUE(read_only_store.get("read-only").has_value());
    EXPECT_EQ(*read_only_store.get("read-only"), "accessible");
}

TEST(KvStoreTest, DeletingAnExistingKeyOnlyDeletesThatKey) {
    kv::kv_store store;
    store.put("one", "1");
    store.put("two", "2");

    EXPECT_TRUE(store.del("one"));
    EXPECT_FALSE(store.del("one"));
    EXPECT_FALSE(store.exists("one"));
    EXPECT_TRUE(store.exists("two"));
    EXPECT_EQ(store.size(), 1U);
}

TEST(KvStoreTest, LargeNumberOfKeys) {
    kv::kv_store store;

    for (int i = 0; i < 1000; ++i) {
        store.put("key" + std::to_string(i), "value" + std::to_string(i));
    }

    EXPECT_EQ(store.size(), 1000U);
    ASSERT_TRUE(store.get("key999").has_value());
    EXPECT_EQ(*store.get("key999"), "value999");
}

}  // namespace
