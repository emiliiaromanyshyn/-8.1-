#include "pch.h"
#include "CppUnitTest.h"
#include <cstring>
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

bool HasNoOrOn(const char* s, int i = 0) {
    if (s[i] == '\0' || s[i + 1] == '\0')
        return false;
    if ((s[i] == 'n' && s[i + 1] == 'o') || (s[i] == 'o' && s[i + 1] == 'n'))
        return true;
    return HasNoOrOn(s, i + 1);
}

void ReplaceNoWithStars(const char* src, char* dest, int i = 0, int j = 0) {
    if (src[i] == '\0') {
        dest[j] = '\0';
        return;
    }
    if (src[i] == 'n' && src[i + 1] == 'o') {
        dest[j] = '*';
        dest[j + 1] = '*';
        dest[j + 2] = '*';
        ReplaceNoWithStars(src, dest, i + 2, j + 3);
    }
    else {
        dest[j] = src[i];
        ReplaceNoWithStars(src, dest, i + 1, j + 1);
    }
}

namespace StringTests {
    TEST_CLASS(NoOnTests) {
public:
    TEST_METHOD(TestHasNoOrOn) {
        Assert::IsTrue(HasNoOrOn("hello no world"));
        Assert::IsTrue(HasNoOrOn("on the move"));
        Assert::IsTrue(HasNoOrOn("nonstop"));
        Assert::IsFalse(HasNoOrOn("apple"));
        Assert::IsFalse(HasNoOrOn(""));
    }

    TEST_METHOD(TestReplaceNoWithStars) {
        char result[100];

        ReplaceNoWithStars("hello no world", result);
        Assert::AreEqual("hello *** world", result);

        ReplaceNoWithStars("on no on", result);
        Assert::AreEqual("on *** on", result);

        ReplaceNoWithStars("nothing", result);
        Assert::AreEqual("***thing", result);

        ReplaceNoWithStars("nonono", result);
        Assert::AreEqual("*********", result);

        ReplaceNoWithStars("banana", result);
        Assert::AreEqual("banana", result);
    }
    };
}

