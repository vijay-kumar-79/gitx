#include <gtest/gtest.h>
#include "gitx/blob.hpp"
#include "gitx/hash.hpp"
#include "gitx/types.hpp"

using namespace gitx;

TEST(BlobTest, TypeIsBlob) {
    Blob blob(to_bytes("ab"));
    EXPECT_EQ(blob.type(), ObjectType::Blob);
}

TEST(BlobTest, SerializeReturnsContent) {
    auto content = to_bytes("hi");
    Blob blob(content);
    EXPECT_EQ(blob.serialize(), content);
}

TEST(BlobTest, IdenticalContentSameId) {
    auto content = to_bytes("xyz");
    Blob b1(content);
    Blob b2(content);
    EXPECT_EQ(Hash::compute_id(ObjectType::Blob, b1.serialize()),
              Hash::compute_id(ObjectType::Blob, b2.serialize()));
}

TEST(BlobTest, DifferentContentDifferentId) {
    Blob b1(to_bytes("a"));
    Blob b2(to_bytes("b"));
    EXPECT_NE(Hash::compute_id(ObjectType::Blob, b1.serialize()),
              Hash::compute_id(ObjectType::Blob, b2.serialize()));
}

TEST(BlobTest, EmptyContent) {
    Blob blob({});
    EXPECT_TRUE(blob.content().empty());
    EXPECT_EQ(blob.serialize().size(), 0u);
}

TEST(BlobTest, BinaryContent) {
    std::vector<std::byte> content = {std::byte{0}, std::byte{255}, std::byte{128}};
    Blob blob(content);
    EXPECT_EQ(blob.content(), content);
}
