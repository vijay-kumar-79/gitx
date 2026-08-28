#include <gtest/gtest.h>
#include "gitx/repository.hpp"
#include "gitx/hash.hpp"
#include "gitx/blob.hpp"
#include "gitx/tree.hpp"
#include "gitx/commit.hpp"
#include "gitx/utils/file_utils.hpp"
#include <filesystem>

using namespace gitx;

class IntegrationTest : public ::testing::Test {
protected:
    std::filesystem::path test_dir;

    void SetUp() override {
        test_dir = std::filesystem::temp_directory_path() / "gitx_test_integration";
        std::filesystem::create_directories(test_dir);
    }

    void TearDown() override {
        std::filesystem::remove_all(test_dir);
    }
};

TEST_F(IntegrationTest, InitCreatesDirectory) {
    auto repo = Repository::init(test_dir);
    EXPECT_TRUE(std::filesystem::exists(test_dir / ".gitx"));
    EXPECT_TRUE(std::filesystem::exists(test_dir / ".gitx" / "objects"));
    EXPECT_TRUE(std::filesystem::exists(test_dir / ".gitx" / "refs" / "heads"));
    EXPECT_TRUE(std::filesystem::exists(test_dir / ".gitx" / "HEAD"));
}

TEST_F(IntegrationTest, InitTwiceThrows) {
    Repository::init(test_dir);
    EXPECT_THROW(Repository::init(test_dir), std::runtime_error);
}

TEST_F(IntegrationTest, AddAndWriteTree) {
    auto repo = Repository::init(test_dir);

    write_file_text(test_dir / "hello.txt", "Hello World");

    repo.load_index();

    auto content = read_file_bytes(test_dir / "hello.txt");
    Blob blob(std::move(content));
    auto id = repo.object_store().write(ObjectType::Blob, blob.serialize());
    repo.index().add_entry("hello.txt", {id, 12, 0});
    repo.save_index();

    std::vector<TreeEntry> entries = {{ObjectType::Blob, "hello.txt", id}};
    Tree tree(std::move(entries));
    auto tree_id = repo.object_store().write(ObjectType::Tree, tree.serialize());

    EXPECT_EQ(tree_id.size(), 64u);
    EXPECT_TRUE(repo.object_store().exists(tree_id));
}

TEST_F(IntegrationTest, TwoCommitsParentLinkage) {
    auto repo = Repository::init(test_dir);

    // First commit
    write_file_text(test_dir / "file1.txt", "content1");
    repo.load_index();
    auto c1 = read_file_bytes(test_dir / "file1.txt");
    Blob b1(std::move(c1));
    auto id1 = repo.object_store().write(ObjectType::Blob, b1.serialize());
    repo.index().add_entry("file1.txt", {id1, 8, 0});

    std::vector<TreeEntry> te1 = {{ObjectType::Blob, "file1.txt", id1}};
    Tree t1(std::move(te1));
    auto tid1 = repo.object_store().write(ObjectType::Tree, t1.serialize());

    Commit c1_obj(tid1, std::nullopt, "Author <a@b.com>", "2024-01-01T00:00:00Z", "First");
    auto cid1 = repo.object_store().write(ObjectType::Commit, c1_obj.serialize());
    repo.write_head(cid1);

    // Second commit
    write_file_text(test_dir / "file2.txt", "content2");
    repo.load_index();
    auto c2 = read_file_bytes(test_dir / "file2.txt");
    Blob b2(std::move(c2));
    auto id2 = repo.object_store().write(ObjectType::Blob, b2.serialize());
    repo.index().add_entry("file2.txt", {id2, 8, 0});

    std::vector<TreeEntry> te2 = {
        {ObjectType::Blob, "file1.txt", id1},
        {ObjectType::Blob, "file2.txt", id2}
    };
    Tree t2(std::move(te2));
    auto tid2 = repo.object_store().write(ObjectType::Tree, t2.serialize());

    Commit c2_obj(tid2, cid1, "Author <a@b.com>", "2024-01-01T00:00:00Z", "Second");
    auto cid2 = repo.object_store().write(ObjectType::Commit, c2_obj.serialize());
    repo.write_head(cid2);

    // Verify parent linkage
    auto result = repo.object_store().read(cid2);
    std::string text = from_bytes(result.second);
    EXPECT_NE(text.find("parent " + cid1), std::string::npos);
}

TEST_F(IntegrationTest, DeterministicHashing) {
    auto content1 = to_bytes("hello");
    auto content2 = to_bytes("hello");
    Blob b1(content1);
    Blob b2(content2);
    EXPECT_EQ(Hash::compute_id(ObjectType::Blob, b1.serialize()),
              Hash::compute_id(ObjectType::Blob, b2.serialize()));
}

TEST_F(IntegrationTest, TreeDeterministicOrdering) {
    std::vector<TreeEntry> e1 = {
        {ObjectType::Blob, "b.txt", "id1"},
        {ObjectType::Blob, "a.txt", "id2"}
    };
    std::vector<TreeEntry> e2 = {
        {ObjectType::Blob, "a.txt", "id2"},
        {ObjectType::Blob, "b.txt", "id1"}
    };
    Tree t1(e1);
    Tree t2(e2);
    EXPECT_EQ(Hash::compute_id(ObjectType::Tree, t1.serialize()),
              Hash::compute_id(ObjectType::Tree, t2.serialize()));
}
