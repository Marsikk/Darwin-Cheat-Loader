#include "doctest.h"
#include <string>
#include <vector>

// Portable re-implementation of the crypt module functions for testing.
// The original uses a global `alphabet` variable; we define it here.
static const std::string alphabet = "abcdefghijklmnopqrstuvwxyz";

static std::string encrip(std::string input) {
    std::vector<char> word(input.begin(), input.end());
    for (int i = 0; i < (int)input.length(); i++) {
        for (int j = 0; j < (int)alphabet.length(); j++) {
            if (word[i] == alphabet[j]) {
                word[i] = alphabet[(j + 3) % 26];
                break;
            }
        }
    }
    return std::string(word.begin(), word.end());
}

static std::string decrip(std::string input) {
    std::vector<char> word(input.begin(), input.end());
    for (int i = 0; i < (int)input.length(); i++) {
        for (int j = 0; j < (int)alphabet.length(); j++) {
            if (word[i] == alphabet[j]) {
                word[i] = alphabet[((j - 3) % 26 + 26) % 26];
                break;
            }
        }
    }
    return std::string(word.begin(), word.end());
}

TEST_SUITE("crypt module") {

    TEST_CASE("encrip shifts lowercase letters by +3 (Caesar cipher)") {
        CHECK(encrip("a") == "d");
        CHECK(encrip("b") == "e");
        CHECK(encrip("z") == "c");
        CHECK(encrip("abc") == "def");
    }

    TEST_CASE("encrip wraps around the alphabet") {
        CHECK(encrip("x") == "a");
        CHECK(encrip("y") == "b");
        CHECK(encrip("z") == "c");
        CHECK(encrip("xyz") == "abc");
    }

    TEST_CASE("encrip preserves non-alphabet characters") {
        CHECK(encrip("A") == "A");
        CHECK(encrip("1") == "1");
        CHECK(encrip("!") == "!");
        CHECK(encrip(" ") == " ");
        CHECK(encrip("hello world") == "khoor zruog");
    }

    TEST_CASE("encrip handles empty string") {
        CHECK(encrip("") == "");
    }

    TEST_CASE("decrip shifts lowercase letters by -3 (Caesar cipher)") {
        CHECK(decrip("d") == "a");
        CHECK(decrip("e") == "b");
        CHECK(decrip("c") == "z");
        CHECK(decrip("def") == "abc");
    }

    TEST_CASE("decrip wraps around the alphabet") {
        CHECK(decrip("a") == "x");
        CHECK(decrip("b") == "y");
        CHECK(decrip("c") == "z");
        CHECK(decrip("abc") == "xyz");
    }

    TEST_CASE("decrip preserves non-alphabet characters") {
        CHECK(decrip("A") == "A");
        CHECK(decrip("1") == "1");
        CHECK(decrip("!") == "!");
        CHECK(decrip(" ") == " ");
        CHECK(decrip("khoor zruog") == "hello world");
    }

    TEST_CASE("decrip handles empty string") {
        CHECK(decrip("") == "");
    }

    TEST_CASE("encrip and decrip are inverse operations") {
        std::string original = "helloworld";
        CHECK(decrip(encrip(original)) == original);

        std::string another = "thequickbrownfox";
        CHECK(decrip(encrip(another)) == another);
    }

    TEST_CASE("round-trip with mixed content") {
        // Non-alpha characters pass through both functions unchanged
        std::string mixed = "hello 123 world!";
        std::string encrypted = encrip(mixed);
        std::string decrypted = decrip(encrypted);
        CHECK(decrypted == mixed);
    }

    TEST_CASE("encrip full alphabet shift") {
        std::string full = "abcdefghijklmnopqrstuvwxyz";
        std::string expected = "defghijklmnopqrstuvwxyzabc";
        CHECK(encrip(full) == expected);
    }

    TEST_CASE("decrip full alphabet shift") {
        std::string full = "defghijklmnopqrstuvwxyzabc";
        std::string expected = "abcdefghijklmnopqrstuvwxyz";
        CHECK(decrip(full) == expected);
    }

}
