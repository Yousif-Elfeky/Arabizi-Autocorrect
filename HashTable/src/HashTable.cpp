#include "HashTable.hpp"

#include <optional>
#include <utility>

HashTable::HashTable() noexcept { m_table.resize(10, std::nullopt); }

HashTable::HashTable(std::size_t c) noexcept {
  m_table.resize(c, std::nullopt);
}

HashTable::~HashTable() {
  m_table.clear();
  m_table.resize(0);
}

double HashTable::getLF() const {
  return static_cast<double>(occupied() + 1) / capacity();
}

std::size_t HashTable::capacity() const { return m_table.size(); }

std::size_t HashTable::occupied() const { return m_occupied; }

std::size_t HashTable::hash(const std::string& key, std::size_t attempt) const {
  size_t h_key{0};
  // using polynomail rooling to make sure that the carachter order matters
  constexpr std::size_t p = 31;
  for (const char& c : key) {
    h_key = h_key * p + static_cast<unsigned char>(c);
  }
  return (h_key + attempt) % capacity();
}
void HashTable::insert(const std::string& s) {
  if (getLF() > MAX_LOAD_FACTOR) {
    rebuild(getPrimeCap(REBUILD_FACTOR));
  }
  std::size_t attempt{0};
  for (; attempt < capacity(); ++attempt) {
    std::size_t idx = hash(s, attempt);
    if (!m_table.at(idx).has_value()) {
      m_table.at(idx) = s;
      ++m_occupied;
      return;
    }
  }
  // always true if we reach here
  if (attempt == capacity()) {
    rebuild(getPrimeCap(REBUILD_FACTOR));
    insert(s);
  }
}
void HashTable::rebuild(std::size_t c) {
  auto tmp_table = std::move(m_table);
  m_occupied = 0;
  m_table.clear();
  m_table.resize(c, std::nullopt);
  for (std::size_t i{0}; i < tmp_table.size(); ++i) {
    if (tmp_table.at(i).has_value()) {
      auto s = *tmp_table.at(i);
      for (std::size_t attempt{0}; attempt < capacity(); ++attempt) {
        std::size_t idx = hash(s, attempt);
        if (!m_table.at(idx).has_value()) {
          m_table.at(idx) = s;
          ++m_occupied;
          break;
        }
      }
    }
  }
}
bool HashTable::isPrime(std::size_t n) const {
  // using the 6k ± 1 optimization
  if (n <= 1) return false;
  if (n <= 3) return true;
  // remove multiples of 2, 3
  if (n % 2 == 0 || n % 3 == 0) return false;

  // Check divisors up to the square root of n
  for (std::size_t i = 5; i <= n / i; i += 6) {
    if (n % i == 0 || n % (i + 2) == 0) {
      return false;
    }
  }

  return true;
}
std::size_t HashTable::nextPrime(std::size_t n) const {
  while (!isPrime(n)) {
    ++n;
  }
  return n;
}
std::size_t HashTable::getPrimeCap(double factor) const {
  return nextPrime(static_cast<std::size_t>(factor * capacity()));
}