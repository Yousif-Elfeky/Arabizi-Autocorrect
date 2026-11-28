#include <cstddef>
#include <optional>
#include <string>
#include <vector>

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
  void insert(const std::string& s);
  /// @brief @return the table size.
  std::size_t capacity() const;
  /// @brief @return number of occupied elements in the table.
  std::size_t occupied() const;
  /// @brief takes @param factor and returns the prime new capacity.
  std::size_t getPrimeCap(double factor) const;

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
  std::size_t m_occupied;
  std::vector<std::optional<std::string>> m_table;
};