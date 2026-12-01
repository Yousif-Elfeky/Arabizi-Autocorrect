#include "HashTable.hpp"

#include <fstream>
#include <optional>
#include <print>
#include <sstream>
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
  return static_cast<double>(occupied()) / capacity();
}

std::size_t HashTable::capacity() const { return m_table.size(); }

std::size_t HashTable::occupied() const { return m_occupied; }

std::size_t HashTable::hash(const std::string& key, std::size_t attempt) const {
  size_t h_key{0};
  // using polynomail rooling to make sure that the carachter order matters
  // https://www.geeksforgeeks.org/dsa/string-hashing-using-polynomial-rolling-hash-function/
  constexpr std::size_t p = 31;
  for (const char& c : key) {
    h_key = h_key * p + static_cast<unsigned char>(c);
  }
  return (h_key + attempt) % capacity();
}
void HashTable::insert(const std::string& s, std::size_t frequency) {
  for (std::size_t attempt{0}; attempt < capacity(); ++attempt) {
    std::size_t idx = hash(s, attempt);
    if (m_table.at(idx).has_value()) {
      if (m_table.at(idx)->text == s) {
        m_table.at(idx)->frequency += frequency;
        return;
      }
      ++m_totalCollisions;
      continue;
    }
    // resize if needed
    if (static_cast<double>(m_occupied + 1) / capacity() > MAX_LOAD_FACTOR) {
      rebuild(getPrimeCap(REBUILD_FACTOR));
      insert(s, frequency);
      return;
    }
    m_table.at(idx).emplace(Word{s, frequency});
    ++m_occupied;
    return;
  }
  // no empty slots? resize and insert again.
  rebuild(getPrimeCap(REBUILD_FACTOR));
  insert(s, frequency);
}
Word* HashTable::find(const std::string& s) {
  std::size_t probes{0};
  for (std::size_t attempt{0}; attempt < capacity(); ++attempt) {
    ++probes;
    std::size_t idx = hash(s, attempt);
    if (!m_table.at(idx).has_value()) {
      break;
    }
    if ((*m_table.at(idx)).text == s) {
      m_totalProbes += probes;
      m_maxProbes = std::max(m_maxProbes, probes);
      ++m_searches;
      return &m_table.at(idx).value();
    }
  }
  m_totalProbes += probes;
  m_maxProbes = std::max(m_maxProbes, probes);
  ++m_searches;
  return nullptr;
}
bool HashTable::remove(const std::string& s) {
  for (std::size_t attempt{0}; attempt < capacity(); ++attempt) {
    std::size_t idx = hash(s, attempt);
    if (!m_table.at(idx).has_value()) {
      return false;
    }
    if (m_table.at(idx)->text == s) {
      m_table.at(idx).reset();
      --m_occupied;

      rebuild(capacity());
      return true;
    }
  }
  return false;
}
void HashTable::rebuild(std::size_t c) {
  auto tmp_table = std::move(m_table);
  m_table.clear();
  m_table.resize(c);
  m_occupied = 0;
  for (auto& entry : tmp_table) {
    if (!entry.has_value()) continue;
    for (std::size_t attempt{0}; attempt < capacity(); ++attempt) {
      std::size_t idx = hash(entry->text, attempt);
      if (!m_table.at(idx).has_value()) {
        m_table.at(idx) = std::move(entry);
        ++m_occupied;
        break;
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
void HashTable::printStats() const {
  double avgProbes =
      m_searches ? static_cast<double>(m_totalProbes) / m_searches : 0.0;

  std::println("\n========== HASH TABLE STATISTICS ==========");
  std::println(" Number of words : {}", m_occupied);
  std::println(" Table capacity  : {}", capacity());
  std::println(" Load factor     : {:.2f}% ", getLF() * 100);
  std::println(" Total collisions: {}", m_totalCollisions);
  std::println(" Total searches  : {}", m_searches);
  std::println(" Average probes  : {:.2f}", avgProbes);
  std::println(" Maximum probes  : {}", m_maxProbes);
  std::println("============================================\n");
}
void HashTable::printTable() const {
  constexpr int indexWidth = 8;
  constexpr int wordWidth = 25;
  constexpr int freqWidth = 12;

  const std::string separator = "+" + std::string(indexWidth, '-') + "+" +
                                std::string(wordWidth, '-') + "+" +
                                std::string(freqWidth, '-') + "+";

  std::println("\n{}", separator);
  std::println("|{:^{}}|{:^{}}|{:^{}}|", "INDEX", indexWidth, "WORD", wordWidth,
               "FREQUENCY", freqWidth);
  std::println("{}", separator);

  for (std::size_t i = 0; i < capacity(); ++i) {
    if (m_table[i].has_value()) {
      // allign words to the left
      std::println("|{:^{}}|{:<{}}|{:^{}}|", i, indexWidth, m_table[i]->text,
                   wordWidth, m_table[i]->frequency, freqWidth);
    } else {
      // allign [EMPTY] to the center
      std::println("|{:^{}}|{:^{}}|{:^{}}|", i, indexWidth, "[EMPTY]",
                   wordWidth, "-", freqWidth);
    }
  }
  std::println("{}", separator);
  std::println(" Occupied: {} / {}", m_occupied, capacity());
  std::println("");
}
std::vector<Word*> HashTable::getWords() {
  std::vector<Word*> words;
  for (auto& entry : m_table) {
    if (entry.has_value()) {
      words.push_back(&entry.value());
    }
  }
  return words;
}
bool HashTable::loadDictionary(const std::string& filename) {
  std::ifstream file(filename);
  if (!file) return false;

  std::string line;
  std::getline(file, line);  // skip header

  while (std::getline(file, line)) {
    std::stringstream ss(line);

    std::string word, meaning, frequency;

    std::getline(ss, word, ',');
    std::getline(ss, meaning, ',');  // ignore meaning
    std::getline(ss, frequency);

    if (word.empty() || frequency.empty()) continue;
    std::size_t freq = std::stoul(frequency);
    insert(word, freq);
  }

  return true;
}
bool HashTable::saveDictionary(const std::string& filename) {
  std::ofstream file(filename);

  if (!file) return false;

  file << "word,meaning,frequency\n";

  for (const auto* word : getWords()) {
    file << word->text << ",," << word->frequency << '\n';
  }

  return file.good();
}