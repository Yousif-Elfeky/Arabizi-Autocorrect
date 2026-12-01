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
  HashTable dictionary;

  dictionary.loadDictionary("wordlist.csv");

  AutoCorrect autocorrect{dictionary};

  while (true) {
    std::println("\n================================");
    std::println("       Arabizi Autocorrect");
    std::println("================================");
    std::println("1. Check a sentence");
    std::println("2. Get spelling suggestions");
    std::println("3. Autocomplete");
    std::println("4. Add a dictionary word");
    std::println("5. Delete a dictionary word");
    std::println("6. Change preferred spelling");
    std::println("7. Save dictionary");
    std::println("0. Exit");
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
        break;
      }
      dictionary.insert(word);
      std::println("Word added.");
      break;
    } else if (choice == "5") {
      std::print("Enter the word to delete: ");
      std::string word;
      std::getline(std::cin, word);
      if (dictionary.remove(word))
        std::println("Word deleted.");
      else
        std::println("Word not found.");

      break;
    } else if (choice == "6") {
      std::string oldWord, newWord;

      std::print("Current spelling: ");
      std::getline(std::cin, oldWord);

      std::print("New spelling: ");
      std::getline(std::cin, newWord);
      auto* oldEntry = dictionary.find(oldWord);

      if (!oldEntry) {
        std::println("Original word not found.");
        break;
      }

      if (dictionary.find(newWord)) {
        std::println("New spelling already exists.");
        break;
      }
      const std::size_t frequency = oldEntry->frequency;

      if (dictionary.remove(oldWord)) {
        dictionary.insert(newWord, frequency);
        std::println("Word renamed.");
      } else {
        std::println("Could not rename word.");
      }

      break;
    } else if (choice == "7") {
      if (dictionary.saveDictionary("wordlist1.csv"))
        std::println("Dictionary saved.");
      else
        std::println("Could not save dictionary.");
      break;
    } else {
      std::println("Invalid option. Please choose 0-7.");
    }
  }
  return 0;
}
