#pragma once

#include <initializer_list>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "HashTable.hpp"

/**
 * @brief A class that provides autocorrect functionality for Arabizi words.
 * It uses a hash table to store a dictionary of words and their frequencies.
 * The class provides methods to check the correctness of words and sentences,
 * suggest similar words, and autocomplete words based on a given prefix. It
 * also generates variants of words based on specific rules and computes the
 * edit distance between words to determine their similarity.
 */
class AutoCorrect {
  // alias to make my life easier :) because c++ is c++
  using vstr = std::vector<std::string>;
  using StringPair = std::pair<std::string, std::string>;
  using StringPairs = std::vector<StringPair>;
  using Replacement = std::pair<std::string_view, std::string_view>;

 public:
  /// @brief an enum that represents the status of a word.
  enum class WordStatus { Correct, Variant, Unknown };
  /// @brief a struct that holds the result of a word check.
  struct WordCheckResult {
    WordStatus status;
    Word* dictionaryWord;
  };

 public:
  /// @brief a constructor that takes @param dictionary
  AutoCorrect(HashTable& dictionary);
  /// @brief checks if the word is correct, a variant or unknown.
  /// @param input the word to check.
  /// @return a WordCheckResult that holds the status of the word and a pointer
  /// to the word in the dictionary if it is correct or a variant.
  WordCheckResult checkWord(const std::string& input);
  /// @brief checks if the sentence is correct, a variant or unknown.
  /// @param sentence the sentence to check.
  void checkSentence(const std::string& sentence);
  /// @brief suggests a list of words that are similar to the input word.
  /// @param input the word to suggest similar words for.
  /// @return a vector of pointers to the words in the dictionary that are
  /// similar to the input word.
  std::vector<Word*> suggest(const std::string& input);

  /// @brief suggests a list of words that start with the input prefix.
  /// @param prefix the prefix to suggest words for.
  /// @return a vector of pointers to the words in the dictionary that start
  /// with the input prefix.
  std::vector<Word*> autocomplete(const std::string& prefix);

 private:
  /// @brief generates all the varians of a given @param word according to the 5
  /// rules we decided on, could expaind to more rules in the future.
  vstr generateVariants(const std::string& word) const;
  // the five rules
  void apply_short_voles(const std::string& word, vstr& variants) const;
  void apply_long_voles(const std::string& word, vstr& variants) const;
  void apply_numb_letter_interchange(const std::string& word,
                                     vstr& variants) const;
  void apply_vole_interchange(const std::string& word, vstr& variants) const;
  void apply_taa_ending(const std::string& word, vstr& variants) const;

  // helper functions
  void add_variant(vstr& variants, std::string variant) const;
  void apply_replacements(
      const std::string& word, vstr& variants,
      std::initializer_list<Replacement> replacements) const;

  /// @brief computes the edit distance between two words.
  /// @param a the first word.
  /// @param b the second word.
  /// @return the edit distance between the two words.
  std::size_t edit_distance(std::string_view a, std::string_view b) const;

 private:
  HashTable& m_dictionary;
};