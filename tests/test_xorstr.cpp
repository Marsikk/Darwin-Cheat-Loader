#include "doctest.h"
#include <string>
#include <array>
#include <utility>
#include <cstdarg>

// Portable re-implementation of xorstr from dchar.h for testing.
// This tests the XOR-based compile-time string encryption/decryption.
namespace xorstr_impl {

#define XORSTR_INLINE inline

    constexpr auto time = __TIME__;
    constexpr auto seed = static_cast<int>(time[7]) +
        static_cast<int>(time[6]) * 10 +
        static_cast<int>(time[4]) * 60 +
        static_cast<int>(time[3]) * 600 +
        static_cast<int>(time[1]) * 3600 +
        static_cast<int>(time[0]) * 36000;

    template <int N>
    struct random_generator {
    private:
        static constexpr unsigned a = 16807;
        static constexpr unsigned m = 2147483647;
        static constexpr unsigned s = random_generator<N - 1>::value;
        static constexpr unsigned lo = a * (s & 0xFFFF);
        static constexpr unsigned hi = a * (s >> 16);
        static constexpr unsigned lo2 = lo + ((hi & 0x7FFF) << 16);
        static constexpr unsigned hi2 = hi >> 15;
        static constexpr unsigned lo3 = lo2 + hi;

    public:
        static constexpr unsigned max = m;
        static constexpr unsigned value = lo3 > m ? lo3 - m : lo3;
    };

    template <>
    struct random_generator<0> {
        static constexpr unsigned value = seed;
    };

    template <int N, int M>
    struct random_int {
        static constexpr auto value = random_generator<N + 1>::value % M;
    };

    template <int N>
    struct random_char {
        static const char value = static_cast<char>(1 + random_int<N, 0x7F - 1>::value);
    };

    template <size_t N, int K>
    struct string {
    private:
        const char key_;
        std::array<char, N + 1> encrypted_;

        constexpr char enc(char c) const {
            return c ^ key_;
        }

        char dec(char c) const {
            return c ^ key_;
        }

    public:
        template <size_t... Is>
        constexpr XORSTR_INLINE string(const char* str, std::index_sequence<Is...>) :
            key_(random_char<K>::value), encrypted_{ { enc(str[Is])... } } {}

        XORSTR_INLINE decltype(auto) decrypt() {
            for (size_t i = 0; i < N; ++i) {
                encrypted_[i] = dec(encrypted_[i]);
            }
            encrypted_[N] = '\0';
            return encrypted_.data();
        }
    };

#undef XORSTR_INLINE

}  // namespace xorstr_impl

// Helper macro that produces a std::string directly, avoiding dangling pointer
// from the temporary xorstr_impl::string object.
#define dchar_str(s) std::string(xorstr_impl::string<sizeof(s) - 1, \
  __COUNTER__>(s, std::make_index_sequence<sizeof(s) - 1>()).decrypt())

TEST_SUITE("xorstr / dchar obfuscation") {

    TEST_CASE("dchar decrypts to original string") {
        CHECK(dchar_str("hello") == "hello");
    }

    TEST_CASE("dchar handles empty string") {
        CHECK(dchar_str("") == "");
    }

    TEST_CASE("dchar handles single character") {
        CHECK(dchar_str("A") == "A");
    }

    TEST_CASE("dchar handles special characters") {
        CHECK(dchar_str("hello world!") == "hello world!");
    }

    TEST_CASE("dchar handles path-like strings") {
        CHECK(dchar_str("C:\\Windows\\System32") == "C:\\Windows\\System32");
    }

    TEST_CASE("dchar handles DLL names") {
        CHECK(dchar_str("ntdll.dll") == "ntdll.dll");
    }

    TEST_CASE("dchar handles API function names") {
        CHECK(dchar_str("NtCreateThreadEx") == "NtCreateThreadEx");
    }

    TEST_CASE("dchar handles numeric strings") {
        CHECK(dchar_str("12345") == "12345");
    }

    TEST_CASE("dchar handles mixed case") {
        CHECK(dchar_str("HeLLo WoRLd") == "HeLLo WoRLd");
    }

    TEST_CASE("dchar handles URL-like strings") {
        CHECK(dchar_str("https://example.com/path") == "https://example.com/path");
    }

    TEST_CASE("random_generator produces deterministic values") {
        constexpr unsigned val1 = xorstr_impl::random_generator<1>::value;
        constexpr unsigned val2 = xorstr_impl::random_generator<2>::value;
        CHECK(val1 != val2);
        CHECK(val1 <= xorstr_impl::random_generator<1>::max);
        CHECK(val2 <= xorstr_impl::random_generator<2>::max);
    }

    TEST_CASE("random_char generates non-zero characters") {
        char c1 = xorstr_impl::random_char<0>::value;
        char c2 = xorstr_impl::random_char<1>::value;
        char c3 = xorstr_impl::random_char<2>::value;
        CHECK(c1 != 0);
        CHECK(c2 != 0);
        CHECK(c3 != 0);
    }

    TEST_CASE("XOR encryption is symmetric") {
        char key = 42;
        char original = 'A';
        char encrypted = original ^ key;
        char decrypted = encrypted ^ key;
        CHECK(decrypted == original);
    }

    TEST_CASE("different dchar invocations produce correct results independently") {
        CHECK(dchar_str("first") == "first");
        CHECK(dchar_str("second") == "second");
        CHECK(dchar_str("third") == "third");
    }

}
