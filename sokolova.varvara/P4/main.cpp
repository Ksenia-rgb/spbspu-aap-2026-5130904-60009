#include <cctype>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <new>

char *cmnSym(char *dest, const char *s1, const char *s2) noexcept;

constexpr std::size_t LAT_TWO_BUF = 27;

char *latTwo(char *dest, const char *s1, const char *s2) noexcept;

namespace {
    constexpr std::size_t INITIAL_CAPACITY = 16;
    constexpr std::size_t DOUBLE_CAPACITY = 2;
    const char *const SECOND_CMN = "abc_ef";
    const char *const SECOND_LAT = "def_ghk";

    std::size_t stringLength(const char *s) noexcept {
        std::size_t len = 0;

        while (s[len] != '\0') {
            ++len;
        }

        return len;
    }

    bool containsChar(const char *s, char c) noexcept {
        for (const char *i = s; *i; ++i) {
            if (*i == c) {
                return true;
            }
        }

        return false;
    }

    char *readLine(std::istream &in) {
        std::size_t cap = INITIAL_CAPACITY;
        std::size_t len = 0;
        char *buf = nullptr;

        try {
            buf = new char[cap];
        } catch (const std::bad_alloc &) {
            return nullptr;
        }

        char c = '\0';

        while (in.get(c) && c != '\n') {
            if (len + 1 == cap) {
                if (cap > SIZE_MAX / DOUBLE_CAPACITY) {
                    delete[] buf;
                    return nullptr;
                }

                const std::size_t ncap = cap * DOUBLE_CAPACITY;
                char *nb = nullptr;

                try {
                    nb = new char[ncap];
                } catch (const std::bad_alloc &) {
                    delete[] buf;
                    return nullptr;
                }

                for (std::size_t i = 0; i < len; ++i) {
                    nb[i] = buf[i];
                }

                delete[] buf;
                buf = nb;
                cap = ncap;
            }

            buf[len++] = c;
        }

        if (len == 0 && in.eof()) {
            delete[] buf;
            return nullptr;
        }

        buf[len] = '\0';
        return buf;
    }
}

int main() {
    const char *const err = "error: not enough memory\n";

    char *const line = readLine(std::cin);

    if (!line) {
        std::cerr << err;
        return 1;
    }

    char *cmn = nullptr;
    char *lat = nullptr;

    try {
        cmn = new char[stringLength(line) + 1];
        lat = new char[LAT_TWO_BUF];
    } catch (const std::bad_alloc &) {
        delete[] cmn;
        delete[] lat;
        delete[] line;
        std::cerr << err;
        return 1;
    }

    cmnSym(cmn, line, SECOND_CMN);
    latTwo(lat, line, SECOND_LAT);

    std::cout << cmn << '\n';
    std::cout << lat << '\n';

    delete[] cmn;
    delete[] lat;
    delete[] line;

    return 0;
}

char *cmnSym(char *dest, const char *s1, const char *s2) noexcept {
    char *out = dest;

    for (const char *i = s1; *i; ++i) {
        if (containsChar(s2, *i)) {
            *out++ = *i;
        }
    }

    *out = '\0';
    return dest;
}

namespace {
    constexpr std::size_t LAT_COUNT = 26;

    void markLetters(unsigned char *seen, const char *s) noexcept {
        for (const char *i = s; *i; ++i) {
            const int c = static_cast<unsigned char>(*i);

            if (std::isalpha(c)) {
                const int low = std::tolower(c);

                if (low >= 'a' && low <= 'z') {
                    seen[low - 'a'] = 1;
                }
            }
        }
    }
}

char *latTwo(char *dest, const char *s1, const char *s2) noexcept {
    unsigned char seen[LAT_COUNT] = {};

    markLetters(seen, s1);
    markLetters(seen, s2);

    char *out = dest;

    for (std::size_t i = 0; i < LAT_COUNT; ++i) {
        if (seen[i]) {
            *out++ = static_cast<char>('a' + i);
        }
    }

    *out = '\0';
    return dest;
}
