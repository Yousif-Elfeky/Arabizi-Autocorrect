/**
 * @Yousif-Elfeky
 * Team member names: Yousif Elfeky
 * AUC ID: 900232840
 */

#include <iostream>
#include <print>

#include "AutoCorrect.hpp"
#include "HashTable.hpp"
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
auto main() -> int {
  std::println("Welcome to the Arabizi Autocorrect program!");
  std::println("The following Arabizi spelling variations are supported:");
  std::println("1. Remove short omission (e.g. 3ayez -> 3ayz)");
  std::println("2. Interchange long vowels (e.g. ee -> i, oo -> u)");
  std::println("3. Interchange numbers with letters (e.g. 5 -> kh, 3 -> a)");
  std::println("4. Interchange vowels (e.g. e <-> i, o <-> u)");
  std::println("5. Taa ending (e.g. 7elwa -> 7elwah)");

  HashTable dictionary;

  dictionary.loadDictionary("wordlist.csv");

  AutoCorrect autocorrect{dictionary};
  std::println("\n================================");
  std::println("       Arabizi Autocorrect");
  std::println("================================");
  std::println("1. Check a sentence");
  std::println("2. Get spelling suggestions");
  std::println("3. Autocomplete");
  std::println("4. Add a dictionary word");
  std::println("5. Delete a dictionary word");
  std::println("6. Change preferred spelling");
  std::println("7. Save dictionary (WARNING: overwrites the existing file)");
  std::println("0. Exit");

  while (true) {
    // make it a single line to ask the user for input not to flood the console
    // with too many lines
    std::print("\nChoose an option: ");

    std::string choice;

    if (!std::getline(std::cin, choice)) break;

    if (choice == "0") {
      std::println("Goodbye!");
      break;
    }

    if (choice == "1") {
      std::print("Enter a sentence: ");
      std::string sentence;
      std::getline(std::cin, sentence);
      autocorrect.checkSentence(sentence);
    } else if (choice == "2") {
      std::print("Enter a word: ");

      std::string word;
      if (!std::getline(std::cin, word)) break;

      const auto suggestions = autocorrect.suggest(word);
      if (suggestions.empty()) {
        std::println("No reasonable suggestions found.");
      } else {
        std::println("Did you mean:");
        for (const auto* suggestion : suggestions) {
          std::println("  {} (frequency: {})", suggestion->text,
                       suggestion->frequency);
        }
      }
    } else if (choice == "3") {
      std::print("Enter a prefix (at least 2 characters): ");

      std::string prefix;
      if (!std::getline(std::cin, prefix)) break;

      const auto matches = autocorrect.autocomplete(prefix);
      if (matches.empty()) {
        std::println("No matching words found.");
      } else {
        for (const auto* match : matches) {
          std::println("  {} (frequency: {})", match->text, match->frequency);
        }
      }
    } else if (choice == "4") {
      std::print("Enter the new word: ");
      std::string word;
      std::getline(std::cin, word);
      if (dictionary.find(word)) {
        std::println("Word already exists.");
        continue;
      }
      dictionary.insert(word);
      std::println("Word added.");
    } else if (choice == "5") {
      std::print("Enter the word to delete: ");
      std::string word;
      std::getline(std::cin, word);
      if (dictionary.remove(word))
        std::println("Word deleted.");
      else
        std::println("Word not found.");

    } else if (choice == "6") {
      std::string oldWord, newWord;

      std::print("Current spelling: ");
      std::getline(std::cin, oldWord);

      std::print("New spelling: ");
      std::getline(std::cin, newWord);
      auto* oldEntry = dictionary.find(oldWord);

      if (!oldEntry) {
        std::println("Original word not found.");
        continue;
      }

      if (dictionary.find(newWord)) {
        std::println("New spelling already exists.");
        continue;
      }
      const std::size_t frequency = oldEntry->frequency;

      if (dictionary.remove(oldWord)) {
        dictionary.insert(newWord, frequency);
        std::println("Word renamed.");
      } else {
        std::println("Could not rename word.");
      }

    } else if (choice == "7") {
      if (dictionary.saveDictionary("wordlist.csv"))
        std::println("Dictionary saved.");
      else
        std::println("Could not save dictionary.");
    } else {
      std::println("Invalid option. Please choose 0-7.");
    }

    std::println("");
    std::print(
        "Options: 1) Check  2) Suggest  3) Complete  4) Add  5) Delete  "
        "6) Rename  7) Save  0) Exit\n");
  }
  return 0;
}
