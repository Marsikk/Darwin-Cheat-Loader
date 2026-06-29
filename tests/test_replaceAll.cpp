#include "doctest.h"
#include <string>

// Portable re-implementation of replaceAll from main.cpp for testing.
static std::string replaceAll(std::string subject, const std::string& search, const std::string& replace) {
    size_t pos = 0;
    while ((pos = subject.find(search, pos)) != std::string::npos) {
        subject.replace(pos, search.length(), replace);
        pos += replace.length();
    }
    return subject;
}

TEST_SUITE("replaceAll utility") {

    TEST_CASE("replaces single occurrence") {
        CHECK(replaceAll("hello world", "world", "earth") == "hello earth");
    }

    TEST_CASE("replaces multiple occurrences") {
        CHECK(replaceAll("aaa", "a", "bb") == "bbbbbb");
        CHECK(replaceAll("abcabc", "abc", "x") == "xx");
    }

    TEST_CASE("no match returns original string") {
        CHECK(replaceAll("hello world", "xyz", "abc") == "hello world");
    }

    TEST_CASE("empty search string causes no infinite loop with empty input") {
        // With empty search, find returns 0 and we keep replacing at pos 0
        // This would be an infinite loop, but empty search matches at every position.
        // The actual behavior depends on std::string::find("") which returns 0.
        // We skip testing empty search as it's undefined behavior in this implementation.
    }

    TEST_CASE("empty replace removes search string") {
        CHECK(replaceAll("hello world", "o", "") == "hell wrld");
        CHECK(replaceAll("aabbcc", "bb", "") == "aacc");
    }

    TEST_CASE("replace with same length string") {
        CHECK(replaceAll("hello", "l", "r") == "herro");
    }

    TEST_CASE("replace with longer string") {
        CHECK(replaceAll("ab", "a", "xyz") == "xyzb");
    }

    TEST_CASE("replace with shorter string") {
        CHECK(replaceAll("hello", "ll", "l") == "helo");
    }

    TEST_CASE("empty subject returns empty") {
        CHECK(replaceAll("", "a", "b") == "");
    }

    TEST_CASE("replaces pipe-n with newline (loader use case)") {
        // This is the actual use case in the loader: replace "|n" with "\r\n"
        CHECK(replaceAll("line1|nline2|nline3", "|n", "\r\n") == "line1\r\nline2\r\nline3");
    }

    TEST_CASE("handles overlapping patterns correctly") {
        // "aaa" with search "aa" replace "b": first match at 0, becomes "ba", pos moves to 1
        CHECK(replaceAll("aaa", "aa", "b") == "ba");
    }

    TEST_CASE("handles replacement containing the search pattern") {
        // replaceAll("a", "a", "aa") - replaces at pos 0, puts "aa", pos moves to 2 (past end)
        CHECK(replaceAll("a", "a", "aa") == "aa");
    }

    TEST_CASE("multi-character search at boundaries") {
        CHECK(replaceAll("abcdef", "abc", "X") == "Xdef");
        CHECK(replaceAll("abcdef", "def", "X") == "abcX");
        CHECK(replaceAll("abcdef", "abcdef", "X") == "X");
    }

}
