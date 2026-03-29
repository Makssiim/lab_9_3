
#include "pch.h"
#include "CppUnitTest.h"

#include "../lab_9_3/lab_9_3.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab9_3
{
    TEST_CLASS(UnitTestLab9_3)
    {
    public:

        TEST_METHOD(Test1_AddManual)
        {
            int n = 1;
            Product* p = new Product[1]{
                {"apple", "ATB", 10, 100, "kg"}
            };

            Product newP = { "milk", "Silpo", 30, 50, "L" };

            addManual(p, n, newP);

            Assert::AreEqual(2, n);
            Assert::AreEqual(string("milk"), p[1].name);

            delete[] p;
        }

        TEST_METHOD(Test2_Remove)
        {
            int n = 2;
            Product* p = new Product[2]{
                {"apple", "ATB", 10, 100, "kg"},
                {"milk", "Silpo", 30, 50, "L"}
            };

            remove(p, n, 0);

            Assert::AreEqual(1, n);
            Assert::AreEqual(string("milk"), p[0].name);

            delete[] p;
        }

        TEST_METHOD(Test3_SortByPrice)
        {
            Product p[3] = {
                {"a", "X", 30, 1, "u"},
                {"b", "X", 10, 1, "u"},
                {"c", "X", 20, 1, "u"}
            };

            sortByPrice(p, 3);

            Assert::AreEqual(10.0, p[0].price);
            Assert::AreEqual(20.0, p[1].price);
            Assert::AreEqual(30.0, p[2].price);
        }

        TEST_METHOD(Test4_SortByShop)
        {
            Product p[3] = {
                {"a", "Z", 1, 1, "u"},
                {"b", "A", 1, 1, "u"},
                {"c", "M", 1, 1, "u"}
            };

            sortByShop(p, 3);

            Assert::AreEqual(string("A"), p[0].shop);
            Assert::AreEqual(string("M"), p[1].shop);
            Assert::AreEqual(string("Z"), p[2].shop);
        }

        TEST_METHOD(Test5_FindByShop)
        {
            Product p[3] = {
                {"apple", "ATB", 10, 1, "u"},
                {"milk", "Silpo", 20, 1, "u"},
                {"bread", "ATB", 15, 1, "u"}
            };

            int result = countByShop(p, 3, "ATB");

            Assert::AreEqual(2, result);
        }

        TEST_METHOD(Test6_FindByPrice)
        {
            Product p[3] = {
                {"a", "X", 10, 1, "u"},
                {"b", "X", 20, 1, "u"},
                {"c", "X", 30, 1, "u"}
            };

            int result = countByPrice(p, 3, 15, 25);

            Assert::AreEqual(1, result);
        }

        TEST_METHOD(Test7_Edit)
        {
            Product p[1] = {
                {"apple", "ATB", 10, 100, "kg"}
            };

            p[0].price = 50;

            Assert::AreEqual(50.0, p[0].price);
        }
    };
}