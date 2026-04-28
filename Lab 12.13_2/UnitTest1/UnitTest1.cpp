#include "pch.h"
#include "CppUnitTest.h"
#include <string>

#define main main_chain
#include "D:\education\Lab 12.13_2\Lab 12.13_2.cpp"
#undef main

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTests {
    TEST_CLASS(ChainTests) {
public:
    TEST_METHOD(TestInsertAndSearchChain) {
        int size = 10;
        vector<list<Product>> table(size);
        Product p = { "water", "Romashka", "L", 19.0, 2 };

        insert(table, p, size);
        int idx = getHash("water", size);

        Assert::IsFalse(table[idx].empty());
        Assert::AreEqual(string("Romashka"), table[idx].front().store);
    }
    };
}