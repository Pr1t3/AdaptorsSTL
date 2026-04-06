#include <lib/adaptors.h>
#include <gtest/gtest.h>
#include <vector>
#include <string>
#include <map>

TEST(AdaptorsTestSuite, TransformIntPipeTest) {
    using namespace Adaptors;
    std::vector<int> v = {1, 2, 3, 4, 5};
    auto result = v | transform([](int x) { return x*2; });
    std::vector<int> answer = {2, 4, 6, 8, 10};
    ASSERT_EQ(result, answer);
}

TEST(AdaptorsTestSuite, TransformStringCompositionTest) {
    using namespace Adaptors;
    std::string v = "12345";
    auto result = transform(v, [](char x) { return x+1; });
    std::string answer = "23456";
    ASSERT_EQ(result, answer);
}

TEST(AdaptorsTestSuite, FilterIntPipeTest) {
    using namespace Adaptors;
    std::vector<int> v = {1, 2, 3, 4, 5};
    auto result = v | filter([](int x) { return x % 2==0; });
    std::vector<int> answer = {2, 4};
    ASSERT_EQ(result, answer);
}

TEST(AdaptorsTestSuite, FilterStringCompositionTest) {
    using namespace Adaptors;
    std::string v = "123451111";
    auto result = filter(v, [](char x) { return x=='1'; });
    std::string answer = "11111";
    ASSERT_EQ(result, answer);
}

TEST(AdaptorsTestSuite, TakeIntPipeTest) {
    using namespace Adaptors;
    std::vector<int> v = {1, 2, 3, 4, 5};
    auto result = v | take(3);
    std::vector<int> answer = {1, 2, 3};
    ASSERT_EQ(result, answer);
}

TEST(AdaptorsTestSuite, TakeStringCompositionTest) {
    using namespace Adaptors;
    std::string v = "12345";
    auto result = take(v, 3);
    std::string answer = "123";
    ASSERT_EQ(result, answer);
}

TEST(AdaptorsTestSuite, DropIntPipeTest) {
    using namespace Adaptors;
    std::vector<int> v = {1, 2, 3, 4, 5};
    auto result = v | drop(3);
    std::vector<int> answer = {4, 5};
    ASSERT_EQ(result, answer);
}

TEST(AdaptorsTestSuite, DropStringCompositionTest) {
    using namespace Adaptors;
    std::string v = "12345";
    auto result = drop(v, 3);
    std::string answer = "45";
    ASSERT_EQ(result, answer);
}

TEST(AdaptorsTestSuite, ReverseIntPipeTest) {
    using namespace Adaptors;
    std::vector<int> v = {1, 2, 3, 4, 5};
    auto result = v | reversed;
    std::vector<int> answer = {5, 4, 3, 2, 1};
    ASSERT_EQ(result, answer);
}

TEST(AdaptorsTestSuite, ReverseStringCompositionTest) {
    using namespace Adaptors;
    std::string v = "12345";
    auto result = reversed(v);
    std::string answer = "54321";
    ASSERT_EQ(result, answer);
}

TEST(AdaptorsTestSuite, KeysIntPipeTest) {
    using namespace Adaptors;
    std::map<int, int> v = {{1, 10}, {2, 20}, {3, 30}, {4, 40}, {5, 50}};
    auto result = v | keys;
    std::vector<int> answer = {1, 2, 3, 4, 5};
    ASSERT_EQ(result, answer);
}

TEST(AdaptorsTestSuite, KeysStringCompositionTest) {
    using namespace Adaptors;
    std::map<std::string, std::string> v = {{"1", "10"}, {"2", "20"}, {"3", "30"}, {"4", "40"}, {"5", "50"}};
    auto result = keys(v);
    std::vector<std::string> answer = {"1", "2", "3", "4", "5"};
    ASSERT_EQ(result, answer);
}

TEST(AdaptorsTestSuite, ValuesIntPipeTest) {
    using namespace Adaptors;
    std::map<int, int> v = {{1, 10}, {2, 20}, {3, 30}, {4, 40}, {5, 50}};
    auto result = v | values;
    std::vector<int> answer = {10, 20, 30, 40, 50};
    ASSERT_EQ(result, answer);
}

TEST(AdaptorsTestSuite, ValuesStringCompositionTest) {
    using namespace Adaptors;
    std::map<std::string, std::string> v = {{"1", "10"}, {"2", "20"}, {"3", "30"}, {"4", "40"}, {"5", "50"}};
    auto result = values(v);
    std::vector<std::string> answer = {"10", "20", "30", "40", "50"};
    ASSERT_EQ(result, answer);
}

TEST(AdaptorsTestSuite, PipeLineTest) {
    using namespace Adaptors;
    std::vector<int> v = {1, 2, 3, 4, 5};
    auto result = v | transform([](int x) {return x + 2;}) | reversed | take(2);
    std::vector<int> answer = {7, 6};
    ASSERT_EQ(result, answer);
}

TEST(AdaptorsTestSuite, CompositionTest) {
    using namespace Adaptors;
    std::vector<int> v = {1, 2, 3, 4, 5};
    auto result = take(reversed(transform(v, [](int x) {return x + 2;})), 2);
    std::vector<int> answer = {7, 6};
    ASSERT_EQ(result, answer);
}
