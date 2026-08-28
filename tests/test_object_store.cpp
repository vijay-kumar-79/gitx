#include <gtest/gtest.h>
#include "gitx/object_store.hpp"
#include "gitx/types.hpp"
#include <filesystem>
#include <string>

using namespace gitx;

class ObjectStoreTest : public ::testing::Test {
protected:
    std::filesystem::path test_dir;

    void SetUp() override {
        test_dir = std::filesystem::temp_directory_path() / "gitx_test_store";
        std::filesystem::create_directories(test_dir);
        std::filesystem::create_directories(test_dir / ".gitx" / "objects");
    }

    void TearDown() override {
        std::filesystem::remove_all(test_dir);
    }
};

TEST_F(ObjectStoreTest, WriteAndRead) {
    ObjectStore store(test_dir / ".gitx");
    auto content = to_bytes("hello");
    auto id = store.write(ObjectType::Blob, content);

    EXPECT_TRUE(store.exists(id));
    auto [type, data] = store.read(id);
    EXPECT_EQ(type, ObjectType::Blob);
    EXPECT_EQ(data, content);
}

TEST_F(ObjectStoreTest, DuplicateWriteNoop) {
    ObjectStore store(test_dir / ".gitx");
    auto content = to_bytes("test");
    auto id1 = store.write(ObjectType::Blob, content);
    auto id2 = store.write(ObjectType::Blob, content);
    EXPECT_EQ(id1, id2);
}

TEST_F(ObjectStoreTest, MissingObject) {
    ObjectStore store(test_dir / ".gitx");
    EXPECT_FALSE(store.exists("0000000000000000000000000000000000000000000000000000000000000000"));
}

TEST_F(ObjectStoreTest, ShardedStorage) {
    ObjectStore store(test_dir / ".gitx");
    auto content = to_bytes("data");
    auto id = store.write(ObjectType::Blob, content);

    auto shard = test_dir / ".gitx" / "objects" / id.substr(0, 2);
    EXPECT_TRUE(std::filesystem::exists(shard));
}

TEST_F(ObjectStoreTest, ReadNonexistentThrows) {
    ObjectStore store(test_dir / ".gitx");
    EXPECT_THROW(store.read("0000000000000000000000000000000000000000000000000000000000000000"),
                 std::runtime_error);
}
