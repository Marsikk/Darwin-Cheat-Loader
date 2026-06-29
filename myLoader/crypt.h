#pragma once

#include <string>
#include <vector>

extern const std::string alphabet;

// Caesar cipher with configurable shift. Positive shift = encrypt, negative = decrypt.
std::string caesarCipher(std::string input, int shift);

// Convenience wrappers preserving the original API.
std::string encrip(std::string input);
std::string decrip(std::string input);
