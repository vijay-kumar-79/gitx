#include <gtest/gtest.h>
#include "gitx/commit.hpp"
#include "gitx/hash.hpp"
#include "gitx/types.hpp"

using namespace gitx;

TEST(CommitTest, RootCommit) {
    Commit commit("tree123", std::nullopt, "Author <a@b.com>", "2024-01-01T00:00:00Z", "Initial");
    EXPECT_EQ(commit.type(), ObjectType::Commit);
    EXPECT_FALSE(commit.parent_id().has_value());
    EXPECT_EQ(commit.tree_id(), "tree123");
    EXPECT_EQ(commit.message(), "Initial");
}

TEST(CommitTest, ChildCommit) {
    Commit commit("tree456", "parent789", "Author <a@b.com>", "2024-01-01T00:00:00Z", "Second");
    EXPECT_TRUE(commit.parent_id().has_value());
    EXPECT_EQ(*commit.parent_id(), "parent789");
}

TEST(CommitTest, SerializeContainsTree) {
    Commit commit("abc", std::nullopt, "a", "t", "msg");
    auto data = commit.serialize();
    std::string text = from_bytes(data);
    EXPECT_NE(text.find("tree abc"), std::string::npos);
}

TEST(CommitTest, SerializeOmitsParentForRoot) {
    Commit commit("abc", std::nullopt, "a", "t", "msg");
    auto data = commit.serialize();
    std::string text = from_bytes(data);
    EXPECT_EQ(text.find("parent"), std::string::npos);
}

TEST(CommitTest, SerializeIncludesParentForChild) {
    Commit commit("abc", "def", "a", "t", "msg");
    auto data = commit.serialize();
    std::string text = from_bytes(data);
    EXPECT_NE(text.find("parent def"), std::string::npos);
}

TEST(CommitTest, DeterministicSerialization) {
    Commit c1("tree", std::nullopt, "author", "time", "msg");
    Commit c2("tree", std::nullopt, "author", "time", "msg");
    EXPECT_EQ(c1.serialize(), c2.serialize());
}

TEST(CommitTest, DifferentMessagesDifferentHash) {
    Commit c1("tree", std::nullopt, "a", "t", "msg1");
    Commit c2("tree", std::nullopt, "a", "t", "msg2");
    EXPECT_NE(Hash::compute_id(ObjectType::Commit, c1.serialize()),
              Hash::compute_id(ObjectType::Commit, c2.serialize()));
}
