#pragma once

#include <initializer_list>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "HashTable.hpp"

class AutoCorrect {
  // alias to make my life easier :)
  using vstr = std::vector<std::string>;
  using StringPair = std::pair<std::string, std::string>;
  using StringPairs = std::vector<StringPair>;
  using Replacement = std::pair<std::string_view, std::string_view>;

 public:
  /// @brief a constructor that takes @param dictionary
  AutoCorrect(HashTable& dictionary);
  /// @brief @returns the correct spilling of @param input.
  Word* correct(const std::string& input);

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

 private:
  HashTable& m_dictionary;
};