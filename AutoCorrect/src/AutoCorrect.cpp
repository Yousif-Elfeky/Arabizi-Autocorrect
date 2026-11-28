#include "AutoCorrect.hpp"

#include <string_view>

AutoCorrect::AutoCorrect(HashTable& dictionary) : m_dictionary(dictionary) {}

void AutoCorrect::apply_short_voles(const std::string& word,
                                    vstr& variants) const {
  // for some fucking reason has to be string_view and not string?
  constexpr std::string_view vowels{"aeiou"};
  for (std::size_t i = 0; i < word.size(); ++i) {
    if (vowels.find(word[i]) != std::string_view::npos) {
      // if there are two vowles next to each other, do not remove them
      if (i + 1 < word.size() && word[i] == word[i + 1]) continue;

      std::string variant = word;
      // remove the short vowel
      variant.erase(i, 1);
      variants.push_back(variant);
    }
  }
}