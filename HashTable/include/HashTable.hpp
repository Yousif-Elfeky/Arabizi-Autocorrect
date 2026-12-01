#pragma once
#include <cstddef>
#include <optional>
#include <string>
#include <vector>

struct Word {
  std::string text;
  std::size_t frequency{1};
};
class HashTable {
  static constexpr double MAX_LOAD_FACTOR = 0.7;
  static constexpr double REBUILD_FACTOR = 1.5;

 public:
  /// @brief Default constuctor.
  HashTable() noexcept;
  /// @brief A constructor that allocates @param c
  HashTable(std::size_t c) noexcept;
  /// @brief Distructor.
  ~HashTable();
  /// @brief @return the current load factor of the table.
  double getLF() const;
  /// @brief insert @paramaram s to the table
  void insert(const std::string& s, std::size_t frequency = 1);
  Word* find(const std::string& s);
  bool remove(const std::string& s);
  /// @brief @return the table size.
  std::size_t capacity() const;
  /// @brief @return number of occupied elements in the table.
  std::size_t occupied() const;
  /// @brief takes @param factor and returns the prime new capacity.
  std::size_t getPrimeCap(double factor) const;
  /// @brief prints the table statistics.
  void printStats() const;
  /// @brief prints the table contents.
  void printTable() const;
  /// @brief @return a vector of pointers to the words in the table.
  std::vector<Word*> getWords();
  /// @brief loads the dictionary from a csv file.
  /// @param filename the name of the file to load.
  /// @return true if the dictionary was loaded successfully, false otherwise.
  bool loadDictionary(const std::string& filename);
  bool saveDictionary(const std::string& filename);

 private:
  /// @brief Takes the @param key and @param attempt @return computes the hash.
  std::size_t hash(const std::string& key, std::size_t attempt = 0) const;
  /// @brief rebuilds the table with a new @param c capacity.
  void rebuild(std::size_t c);
  /// @brief check if @param n is a prime number.
  bool isPrime(std::size_t n) const;
  /// @brief find the next prime after @param n.
  std::size_t nextPrime(std::size_t n) const;

 private:
  std::size_t m_occupied{0};
  std::size_t m_totalProbes{0};
  std::size_t m_maxProbes{0};
  std::size_t m_searches{0};
  std::size_t m_totalCollisions{0};
  std::vector<std::optional<Word>> m_table{};
};