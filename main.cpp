#include <print>

#include "AutoCorrect.hpp"
#include "HashTable.hpp"

auto main() -> int {
  HashTable dictionary;

  for (const auto& word : {"3ayez", "3amel", "kteer", "gameel", "mesh", "mish",
                           "bokra", "bukra"}) {
    dictionary.insert(word);
  }
  AutoCorrect autocorrect{dictionary};

  for (const std::string word : {"3ayez", "3ayz", "gamil", "unknown"}) {
    const auto result = autocorrect.checkWord(word);

    switch (result.status) {
      case AutoCorrect::WordStatus::Correct:
        std::println("{}: Correct", word);
        break;

      case AutoCorrect::WordStatus::Variant:
        std::println("{}: Variant of {}", word, result.dictionaryWord->text);
        break;

      case AutoCorrect::WordStatus::Unknown:
        std::println("{}: Unknown", word);
        break;
    }
  }
  for (Word* word : autocorrect.suggest("bokra")) {
    std::println("{} (frequency: {})", word->text, word->frequency);
  }
  dictionary.insert("3ayez");
  dictionary.insert("3ayez");
  dictionary.insert("3ayez");

  dictionary.insert("3ayz");
  dictionary.insert("3ayz");

  dictionary.insert("3amel");
  dictionary.insert("3am");
  for (Word* word : autocorrect.autocomplete("3ay")) {
    std::println("{} (frequency: {})", word->text, word->frequency);
  }
}
/*
 * Supported Arabizi spelling variations:
 *
 * 1. remove short omission:
 *    3ayez -> 3ayz
 *    3amel -> 3aml
 *
 * 2. interchange long vowels (i.e. ee -> i, oo -> u):
 *    kteer -> ketir
 *    gameel -> gamil
 *    noor -> nur
 *
 * 3. interchange numbers with letters:
 *    5alas -> khalas
 *    3arabi -> arabi
 *
 * 4. interchange vowels (e.g. e <-> i, o <-> u):
 *    mesh -> mish
 *    bokra -> bukra
 *
 * 5. taa endding:
 *    7elwa -> 7elwah
 *    gamila -> gamilah
 */