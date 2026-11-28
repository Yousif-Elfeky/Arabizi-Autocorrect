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

 private:
  HashTable& m_dictionary;
};