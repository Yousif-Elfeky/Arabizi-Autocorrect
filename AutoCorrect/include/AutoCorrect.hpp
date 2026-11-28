#pragma once

#include <string>
#include <vector>

#include "HashTable.hpp"

// alias to make my life easier :)
typedef std::vector<std::string> vstr;

class AutoCorrect {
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

 private:
  HashTable& m_dictionary;
};