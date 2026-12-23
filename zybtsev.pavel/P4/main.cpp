#include <cctype>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <stdexcept>

// [SHR-SYM] Записывает в dst латинские буквы (в нижнем регистре),
// отсутствующие в src, в порядке возрастания ASCII-кодов.
// Регистр не различается. dst должен вмещать не менее 27 байт.
// Возвращает длину результата.
size_t shr_sym(const char* src, char* dst) noexcept {
    char present[26] = {0};
    for (size_t i = 0; src[i] != '\0'; ++i) {
        unsigned char c = static_cast<unsigned char>(src[i]);
        if (std::isalpha(c)) {
            present[std::tolower(c) - 'a'] = 1;
        }
    }
    size_t n = 0;
    for (int k = 0; k < 26; ++k) {
        if (!present[k]) {
            dst[n++] = static_cast<char>('a' + k);
        }
    }
    dst[n] = '\0';
    return n;
}

// [REP-DGT] Возвращает 1, если в src есть повторяющиеся цифры, иначе 0.
int rep_dgt(const char* src) noexcept {
    int seen[10] = {0};
    for (size_t i = 0; src[i] != '\0'; ++i) {
        unsigned char c = static_cast<unsigned char>(src[i]);
        if (std::isdigit(c)) {
            if (seen[c - '0']) {
                return 1;
            }
            seen[c - '0'] = 1;
        }
    }
    return 0;
}

int main() {
    char* in = nullptr;
    char* out = nullptr;

    try {
        size_t cap = 16, len = 0;
        in = static_cast<char*>(std::malloc(cap));
        if (!in) {
            throw std::runtime_error("cannot allocate memory");
        }

        int c;
        while ((c = std::getchar()) != '\n' && c != EOF) {
            if (len + 1 >= cap) {                 // место под символ и '\0'
                char* tmp = static_cast<char*>(std::realloc(in, cap * 2));
                if (!tmp) {                       // in остаётся валидным
                    throw std::runtime_error("cannot allocate memory");
                }
                in = tmp;
                cap *= 2;
            }
            in[len++] = static_cast<char>(c);
        }
        in[len] = '\0';

        out = static_cast<char*>(std::malloc(27));
        if (!out) {
            throw std::runtime_error("cannot allocate memory");
        }

        shr_sym(in, out);
        std::puts(out);                           // строка 1: SHR-SYM
        std::printf("%d\n", rep_dgt(in));         // строка 2: REP-DGT
    } catch (const std::exception& e) {
        std::fprintf(stderr, "Error: %s\n", e.what());
        std::free(out);
        std::free(in);
        return 1;
    }

    std::free(out);
    std::free(in);
    return 0;
}
