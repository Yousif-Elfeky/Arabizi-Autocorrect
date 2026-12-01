#include "AutoCorrect.hpp"

#include <algorithm>
#include <print>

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
      // this line is why i cannot use the apply_replacements function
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
std::size_t AutoCorrect::edit_distance(std::string_view a,
                                       std::string_view b) const {
  // https://en.wikipedia.org/wiki/Edit_distance#Common_algorithm
  // I have no idea how this works, but it does
  if (b.size() > a.size()) std::swap(a, b);

  std::vector<std::size_t> previous(b.size() + 1);
  std::vector<std::size_t> current(b.size() + 1);

  for (std::size_t j = 0; j <= b.size(); ++j) previous[j] = j;

  for (std::size_t i = 1; i <= a.size(); ++i) {
    current[0] = i;
    for (std::size_t j = 1; j <= b.size(); ++j) {
      const std::size_t cost = (a[i - 1] == b[j - 1]) ? 0 : 1;
      current[j] = std::min({
          previous[j] + 1,        // Deletion
          current[j - 1] + 1,     // Insertion
          previous[j - 1] + cost  // Substitution
      });
    }
    previous.swap(current);
  }

  return previous.back();
}
std::vector<Word*> AutoCorrect::suggest(const std::string& input) {
  struct Candidate {
    Word* word;
    std::size_t distance;
  };

  if (input.empty()) return {};

  // the maximum edit distance we will consider for suggestions.
  // these are arbitrary values that I chose
  const std::size_t maxDistance = input.size() <= 4   ? 1
                                  : input.size() <= 8 ? 2
                                                      : 3;

  std::vector<Candidate> candidates;

  for (auto word : m_dictionary.getWords()) {
    const std::size_t distance = edit_distance(input, word->text);

    if (distance <= maxDistance) candidates.push_back({word, distance});
  }

  // Rank by distance first, then frequency.
  std::sort(candidates.begin(), candidates.end(),
            [](const Candidate& a, const Candidate& b) {
              if (a.distance != b.distance) return a.distance < b.distance;

              if (a.word->frequency != b.word->frequency)
                return a.word->frequency > b.word->frequency;

              return a.word->text < b.word->text;
            });

  std::vector<Word*> result;

  // return the top 3 candidates, or less if there are not enough candidates.
  for (std::size_t i = 0; i < std::min<std::size_t>(3, candidates.size());
       ++i) {
    result.push_back(candidates[i].word);
  }

  return result;
}
std::vector<Word*> AutoCorrect::autocomplete(const std::string& prefix) {
  // Autocomplete requires at least two characters.
  if (prefix.size() < 2) return {};

  std::vector<Word*> matches;

  for (Word* word : m_dictionary.getWords()) {
    if (word->text.starts_with(prefix)) matches.push_back(word);
  }

  // most frequent words first.
  std::sort(matches.begin(), matches.end(), [](const Word* a, const Word* b) {
    if (a->frequency != b->frequency) return a->frequency > b->frequency;
    return a->text < b->text;
  });

  // at most five suggestions.
  if (matches.size() > 5) matches.resize(5);

  return matches;
}
void AutoCorrect::checkSentence(const std::string& sentence) {
  std::string word;

  auto processWord = [&]() -> void {
    if (word.empty()) return;

    std::string original = word;
    word.clear();

    auto result = checkWord(original);

    // increase frequency of the word in the dictionary if it is correct or a
    // variant.
    if (result.dictionaryWord) m_dictionary.insert(result.dictionaryWord->text);

    switch (result.status) {
      case WordStatus::Correct:
        std::println("{}: Correct", original);
        break;

      case WordStatus::Variant:
        std::println("{} -> {}", original, result.dictionaryWord->text);
        break;

      case WordStatus::Unknown: {
        std::println("{}: Unknown", original);

        auto suggestions = suggest(original);

        if (suggestions.empty()) {
          std::println(
              "  No suggestions. Please add the word to the dictionary if it "
              "is correct.");
        } else {
          for (const auto* suggestion : suggestions)
            std::println("  {}", suggestion->text);
        }
        break;
      }
    }
  };

  // build the word character by character, and when we hit a non-alphanumeric
  for (unsigned char c : sentence) {
    if (std::isalnum(c))
      word += static_cast<char>(c);
    else
      processWord();
  }

  // process the last word if there is one.
  processWord();
}