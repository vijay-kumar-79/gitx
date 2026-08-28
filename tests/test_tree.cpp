#include <gtest/gtest.h>
#include "gitx/tree.hpp"
#include "gitx/hash.hpp"
#include "gitx/types.hpp"

using namespace gitx;

TEST(TreeTest, SingleFile) {
    std::vector<TreeEntry> entries = {
        {ObjectType::Blob, "README.md", "abc123"}
    };
    Tree tree(entries);
    EXPECT_EQ(tree.type(), ObjectType::Tree);
    EXPECT_EQ(tree.entries().size(), 1u);
    EXPECT_EQ(tree.entries()[0].name, "README.md");
}

TEST(TreeTest, DeterministicOrdering) {
    std::vector<TreeEntry> entries1 = {
        {ObjectType::Blob, "b.txt", "id1"},
        {ObjectType::Blob, "a.txt", "id2"}
    };
    std::vector<TreeEntry> entries2 = {
        {ObjectType::Blob, "a.txt", "id2"},
        {ObjectType::Blob, "b.txt", "id1"}
    };
    Tree t1(entries1);
    Tree t2(entries2);
    EXPECT_EQ(Hash::compute_id(ObjectType::Tree, t1.serialize()),
              Hash::compute_id(ObjectType::Tree, t2.serialize()));
}

TEST(TreeTest, SerializeContainsEntries) {
    std::vector<TreeEntry> entries = {
        {ObjectType::Blob, "file.txt", "abc123"}
    };
    Tree tree(entries);
    auto data = tree.serialize();
    std::string text = from_bytes(data);
    EXPECT_NE(text.find("100644"), std::string::npos);
    EXPECT_NE(text.find("blob"), std::string::npos);
    EXPECT_NE(text.find("file.txt"), std::string::npos);
    EXPECT_NE(text.find("abc123"), std::string::npos);
}

TEST(TreeTest, MultipleFiles) {
    std::vector<TreeEntry> entries = {
        {ObjectType::Blob, "a.cpp", "111"},
        {ObjectType::Blob, "b.hpp", "222"},
        {ObjectType::Tree, "src", "333"}
    };
    Tree tree(entries);
    EXPECT_EQ(tree.entries().size(), 3u);
}

TEST(TreeTest, EmptyTree) {
    Tree tree({});
    EXPECT_TRUE(tree.entries().empty());
    auto data = tree.serialize();
    EXPECT_TRUE(data.empty());
}
