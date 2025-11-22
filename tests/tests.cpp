#include "custom_memory_resource.h"
#include "pmr_vector.h"
#include <gtest/gtest.h>
#include <string>

class VectorTest : public ::testing::Test {
protected:
    lab::CustomMemoryResource* mr;
    std::pmr::polymorphic_allocator<int>* alloc;
    
    void SetUp() override {
        mr = new lab::CustomMemoryResource();
        alloc = new std::pmr::polymorphic_allocator<int>(mr);
    }
    
    void TearDown() override {
        delete alloc;
        delete mr;
    }
};

TEST_F(VectorTest, BasicOperations) {
    lab::Vector<int> vec(*alloc);
    
    EXPECT_TRUE(vec.empty());
    EXPECT_EQ(vec.size(), 0);
    
    vec.push_back(10);
    EXPECT_FALSE(vec.empty());
    EXPECT_EQ(vec.size(), 1);
    EXPECT_EQ(vec[0], 10);
    
    vec.push_back(20);
    vec.push_back(30);
    EXPECT_EQ(vec.size(), 3);
    EXPECT_EQ(vec[1], 20);
    
    vec.pop_back();
    EXPECT_EQ(vec.size(), 2);
}

TEST_F(VectorTest, ElementAccess) {
    lab::Vector<int> vec(*alloc);
    vec.push_back(100);
    vec.push_back(200);
    vec.push_back(300);
    
    EXPECT_EQ(vec[0], 100);
    EXPECT_EQ(vec.at(1), 200);
    EXPECT_EQ(vec.front(), 100);
    EXPECT_EQ(vec.back(), 300);
    
    vec[0] = 999;
    EXPECT_EQ(vec[0], 999);
}

TEST_F(VectorTest, Iterator) {
    lab::Vector<int> vec(*alloc);
    for (int i = 1; i <= 5; ++i) {
        vec.push_back(i);
    }
    
    int expected = 1;
    for (auto it = vec.begin(); it != vec.end(); ++it) {
        EXPECT_EQ(*it, expected);
        ++expected;
    }
    
    for (auto it = vec.begin(); it != vec.end(); ++it) {
        *it *= 2;
    }
    EXPECT_EQ(vec[0], 2);
    EXPECT_EQ(vec[1], 4);
}

TEST_F(VectorTest, RangeBasedFor) {
    lab::Vector<int> vec(*alloc);
    for (int i = 1; i <= 5; ++i) {
        vec.push_back(i * 10);
    }
    
    int sum = 0;
    for (const auto& val : vec) {
        sum += val;
    }
    EXPECT_EQ(sum, 150);
}

TEST_F(VectorTest, ReserveAndCapacity) {
    lab::Vector<int> vec(*alloc);
    
    vec.reserve(10);
    EXPECT_GE(vec.capacity(), 10);
    EXPECT_EQ(vec.size(), 0);
    
    for (int i = 0; i < 5; ++i) {
        vec.push_back(i);
    }
    EXPECT_EQ(vec.size(), 5);
}

TEST_F(VectorTest, ClearAndResize) {
    lab::Vector<int> vec(*alloc);
    for (int i = 0; i < 10; ++i) {
        vec.push_back(i);
    }
    
    vec.clear();
    EXPECT_TRUE(vec.empty());
    EXPECT_EQ(vec.size(), 0);
    
    vec.resize(5);
    EXPECT_EQ(vec.size(), 5);
}

TEST_F(VectorTest, CopyConstructor) {
    lab::Vector<int> vec1(*alloc);
    for (int i = 1; i <= 3; ++i) {
        vec1.push_back(i);
    }
    
    lab::Vector<int> vec2(vec1);
    EXPECT_EQ(vec2.size(), 3);
    for (size_t i = 0; i < vec2.size(); ++i) {
        EXPECT_EQ(vec2[i], vec1[i]);
    }
}

TEST_F(VectorTest, MoveConstructor) {
    lab::Vector<int> vec1(*alloc);
    for (int i = 1; i <= 3; ++i) {
        vec1.push_back(i);
    }
    
    lab::Vector<int> vec2(std::move(vec1));
    EXPECT_EQ(vec2.size(), 3);
    EXPECT_EQ(vec1.size(), 0);
}

TEST(VectorComplexTest, StructTest) {
    struct Data {
        int x;
        double y;
        Data() : x(0), y(0.0) {}
        Data(int a, double b) : x(a), y(b) {}
    };
    
    lab::CustomMemoryResource mr;
    std::pmr::polymorphic_allocator<Data> alloc(&mr);
    
    lab::Vector<Data> vec(alloc);
    vec.push_back(Data(1, 1.5));
    vec.push_back(Data(2, 2.5));
    
    EXPECT_EQ(vec.size(), 2);
    EXPECT_EQ(vec[0].x, 1);
    EXPECT_DOUBLE_EQ(vec[0].y, 1.5);
}

TEST(MemoryResourceTest, BasicAllocation) {
    lab::CustomMemoryResource mr;
    std::pmr::polymorphic_allocator<int> alloc(&mr);
    
    {
        lab::Vector<int> vec(alloc);
        for (int i = 0; i < 10; ++i) {
            vec.push_back(i);
        }
        EXPECT_GT(mr.get_total_allocated(), 0);
    }
    
    EXPECT_EQ(mr.get_active_blocks_count(), 0);
}

TEST(MemoryResourceTest, MemoryReuse) {
    lab::CustomMemoryResource mr;
    std::pmr::polymorphic_allocator<int> alloc(&mr);
    
    {
        lab::Vector<int> vec1(alloc);
        for (int i = 0; i < 5; ++i) {
            vec1.push_back(i);
        }
    }
    
    EXPECT_EQ(mr.get_active_blocks_count(), 0);
    
    {
        lab::Vector<int> vec2(alloc);
        for (int i = 0; i < 5; ++i) {
            vec2.push_back(i * 10);
        }
        EXPECT_GT(mr.get_total_allocated(), 0);
    }
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
