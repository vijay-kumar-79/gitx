#include <gtest/gtest.h>
#include "gitx/hash.hpp"
#include "gitx/types.hpp"
#include <string>

using namespace gitx;

TEST(HashTest, EmptyInput) {
    std::vector<std::byte> empty;
    auto result = Hash::sha256(empty);
    EXPECT_EQ(result.size(), 64u);
    EXPECT_EQ(result, "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
}

TEST(HashTest, KnownVector) {
    auto data = to_bytes("abc");
    auto result = Hash::sha256(data);
    EXPECT_EQ(result, "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
}

TEST(HashTest, SameInputSameHash) {
    auto data1 = to_bytes("hello world");
    auto data2 = to_bytes("hello world");
    EXPECT_EQ(Hash::sha256(data1), Hash::sha256(data2));
}

TEST(HashTest, DifferentInputDifferentHash) {
    auto data1 = to_bytes("abc");
    auto data2 = to_bytes("abd");
    EXPECT_NE(Hash::sha256(data1), Hash::sha256(data2));
}

TEST(HashTest, BinaryData) {
    std::vector<std::byte> data = {std::byte{0}, std::byte{255}, std::byte{128}, std::byte{1}};
    auto result = Hash::sha256(data);
    EXPECT_EQ(result.size(), 64u);
}

TEST(HashTest, ComputeId) {
    auto content = to_bytes("hello");
    auto id1 = Hash::compute_id(ObjectType::Blob, content);
    auto id2 = Hash::compute_id(ObjectType::Blob, content);
    EXPECT_EQ(id1, id2);
    EXPECT_EQ(id1.size(), 64u);
}

TEST(HashTest, DifferentTypesDifferentId) {
    auto content = to_bytes("hello");
    auto id_blob = Hash::compute_id(ObjectType::Blob, content);
    auto id_tree = Hash::compute_id(ObjectType::Tree, content);
    EXPECT_NE(id_blob, id_tree);
}
