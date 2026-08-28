#include <gtest/gtest.h>
#include "gitx/index.hpp"
#include <filesystem>

using namespace gitx;

class IndexTest : public ::testing::Test {
protected:
    std::filesystem::path test_dir;
    std::filesystem::path index_path;

    void SetUp() override {
        test_dir = std::filesystem::temp_directory_path() / "gitx_test_index";
        std::filesystem::create_directories(test_dir);
        index_path = test_dir / "index";
    }

    void TearDown() override {
        std::filesystem::remove_all(test_dir);
    }
};

TEST_F(IndexTest, EmptyByDefault) {
    Index idx;
    EXPECT_TRUE(idx.empty());
}

TEST_F(IndexTest, AddEntry) {
    Index idx;
    idx.add_entry("README.md", {"abc123", 100, 1000});
    EXPECT_FALSE(idx.empty());
    EXPECT_TRUE(idx.has_entry("README.md"));
    EXPECT_EQ(idx.get_entry("README.md").blob_id, "abc123");
}

TEST_F(IndexTest, UpdateEntry) {
    Index idx;
    idx.add_entry("file.txt", {"old_id", 50, 1000});
    idx.add_entry("file.txt", {"new_id", 100, 2000});
    EXPECT_EQ(idx.get_entry("file.txt").blob_id, "new_id");
}

TEST_F(IndexTest, RemoveEntry) {
    Index idx;
    idx.add_entry("file.txt", {"id", 50, 1000});
    idx.remove_entry("file.txt");
    EXPECT_FALSE(idx.has_entry("file.txt"));
}

TEST_F(IndexTest, SaveAndLoad) {
    Index idx;
    idx.add_entry("a.txt", {"aaa", 10, 100});
    idx.add_entry("b.txt", {"bbb", 20, 200});
    idx.save(index_path);

    Index loaded = Index::load(index_path);
    EXPECT_EQ(loaded.entries().size(), 2u);
    EXPECT_EQ(loaded.get_entry("a.txt").blob_id, "aaa");
    EXPECT_EQ(loaded.get_entry("b.txt").blob_id, "bbb");
}

TEST_F(IndexTest, SortedPaths) {
    Index idx;
    idx.add_entry("z.txt", {"1", 1, 1});
    idx.add_entry("a.txt", {"2", 2, 2});
    idx.add_entry("m.txt", {"3", 3, 3});

    auto sorted = idx.sorted_paths();
    EXPECT_EQ(sorted[0], "a.txt");
    EXPECT_EQ(sorted[1], "m.txt");
    EXPECT_EQ(sorted[2], "z.txt");
}

TEST_F(IndexTest, LoadNonexistentReturnsEmpty) {
    Index idx = Index::load(test_dir / "nonexistent");
    EXPECT_TRUE(idx.empty());
}

TEST_F(IndexTest, MultipleEntries) {
    Index idx;
    for (int i = 0; i < 100; ++i) {
        idx.add_entry("file_" + std::to_string(i) + ".txt",
                      {"id_" + std::to_string(i), static_cast<uint32_t>(10 * i),
                       static_cast<uint64_t>(1000 * i)});
    }
    EXPECT_EQ(idx.entries().size(), 100u);
}
