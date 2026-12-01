#pragma once
#include <cstddef>
#include <optional>
#include <string>
#include <vector>

/// @brief A struct representing a word and its frequency.
struct Word {
  std::string text;
  std::size_t frequency{1};
};
/**
 * @brief A hash table implementation for storing words and their frequencies.
 * The table is responsible for managing collisions using open addressing and
 * linear probing. It also provides methods for inserting, finding, and removing
 * words, as well as loading and saving the dictionary from/to a CSV file. The
 * table automatically resizes when the load factor exceeds a predefined
 * threshold.
 */
class HashTable {
  /// @brief The maximum load factor before resizing the table.
  static constexpr double MAX_LOAD_FACTOR = 0.7;
  /// @brief The factor by which to increase the table size when resizing.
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
  /// @brief saves the dictionary to a csv file.
  /// @param filename the name of the file to save.
  /// @return true if the dictionary was saved successfully, false otherwise.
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
  std::size_t m_occupied{0};  ///< number of occupied elements in the table.
  std::size_t m_totalProbes{
      0};  ///< total number of probes made during searches.
  std::size_t m_maxProbes{
      0};  ///< maximum number of probes made during a single search.
  std::size_t m_searches{0};  ///< total number of searches made.
  std::size_t m_totalCollisions{
      0};  ///< total number of collisions that occurred during insertions.
  std::vector<std::optional<Word>>
      m_table{};  ///< the hash table itself, storing optional Word objects.
};