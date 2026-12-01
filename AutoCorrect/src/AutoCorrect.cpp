#include "AutoCorrect.hpp"

#include <algorithm>
AutoCorrect::AutoCorrect(HashTable& dictionary) : m_dictionary(dictionary) {}

AutoCorrect::vstr AutoCorrect::generateVariants(const std::string& word) const {
  vstr variants;
  apply_short_voles(word, variants);
  apply_long_voles(word, variants);
  apply_numb_letter_interchange(word, variants);
  apply_vole_interchange(word, variants);
  apply_taa_ending(word, variants);
  return variants;
}

AutoCorrect::WordCheckResult AutoCorrect::checkWord(const std::string& input) {
  // check for an exact match.
  if (Word* match = m_dictionary.find(input)) {
    return {WordStatus::Correct, match};
  }

  // gen the variants of the input word
  const vstr variants = generateVariants(input);
  Word* bestMatch = nullptr;

  for (const auto& variant : variants) {
    Word* match = m_dictionary.find(variant);
    if (match && (!bestMatch || match->frequency > bestMatch->frequency)) {
      bestMatch = match;
    }
  }
  if (bestMatch) return {WordStatus::Variant, bestMatch};
  return {WordStatus::Unknown, nullptr};
}
void AutoCorrect::add_variant(vstr& variants, std::string variant) const {
  // this if statmented makes sure that we do not add duplicate candidates.
  if (std::find(variants.begin(), variants.end(), variant) == variants.end())
    variants.push_back(std::move(variant));
}
// this function applies the replacements to the word and adds the variants to
// the list of variants.
void AutoCorrect::apply_replacements(
    const std::string& word, vstr& variants,
    std::initializer_list<Replacement> replacements) const {
  for (const auto& [from, to] : replacements) {
    if (from.empty()) continue;
    for (std::size_t pos = word.find(from); pos != std::string::npos;
         pos = word.find(from, pos + from.size())) {
      std::string variant = word;
      if (to.empty())
        variant.erase(pos, from.size());
      else
        variant.replace(pos, from.size(), to);
      add_variant(variants, std::move(variant));
    }
  }
}

void AutoCorrect::apply_short_voles(const std::string& word,
                                    vstr& variants) const {
  // for some fucking reason has to be string_view and not string?
  constexpr std::string_view vowels{"aeiou"};
  for (std::size_t i = 0; i < word.size(); ++i) {
    if (vowels.find(word[i]) != std::string_view::npos) {
      // if there are two vowles next to each other, do not remove them
      if (i > 0 && vowels.find(word[i - 1]) != std::string_view::npos) continue;

      if (i + 1 < word.size() &&
          vowels.find(word[i + 1]) != std::string_view::npos)
        continue;
      std::string variant = word;
      // remove the short vowel
      variant.erase(i, 1);
      variants.push_back(variant);
    }
  }
}
void AutoCorrect::apply_long_voles(const std::string& word,
                                   vstr& variants) const {
  apply_replacements(word, variants,
                     {{"ee", "i"}, {"i", "ee"}, {"oo", "u"}, {"u", "oo"}});
}
void AutoCorrect::apply_numb_letter_interchange(const std::string& word,
                                                vstr& variants) const {
  apply_replacements(word, variants, {{"5", "kh"}, {"kh", "5"}, {"3", ""}});
}
void AutoCorrect::apply_vole_interchange(const std::string& word,
                                         vstr& variants) const {
  apply_replacements(word, variants,
                     {{"e", "i"}, {"i", "e"}, {"o", "u"}, {"u", "o"}});
}
void AutoCorrect::apply_taa_ending(const std::string& word,
                                   vstr& variants) const {
  if (word.ends_with('a')) add_variant(variants, word + "h");
  // check if the word ends with "ah" and remove the "h" to create a variant.
  if (word.ends_with("ah"))
    add_variant(variants, word.substr(0, word.size() - 1));
}