#include <gtest/gtest.h>
#include "storage/placeholder.hpp"

TEST(SanityTest, BannerIsNotEmpty) {
    EXPECT_EQ(kv::server_banner(), "mini-kv v0.1.0");
}