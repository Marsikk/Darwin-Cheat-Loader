#include "crypt.h"

const std::string alphabet = "abcdefghijklmnopqrstuvwxyz";

std::string caesarCipher(std::string input, int shift) {
    std::vector<char> word(input.begin(), input.end());

    for (int i = 0; i < (int)input.length(); i++) {
        for (int j = 0; j < (int)alphabet.length(); j++) {
            if (word[i] == alphabet[j]) {
                word[i] = alphabet[((j + shift) % 26 + 26) % 26];
                break;
            }
        }
    }
    return std::string(word.begin(), word.end());
}

std::string encrip(std::string input) {
    return caesarCipher(input, 3);
}

std::string decrip(std::string input) {
    return caesarCipher(input, -3);
}
