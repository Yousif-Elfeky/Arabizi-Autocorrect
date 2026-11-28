#include <print>
#include <vector>

#include "HashTable.hpp"

auto main() -> int {
  HashTable h;
  std::vector<std::string> words{"11",  "w323", "sjdbf", "sdd",  "sjd",
                                 "sdn", "sid",  "oiwe",  "sdd",  "osid",
                                 "isd", "sidh", "sidj",  "soidn"};
  HashTable table;
  for (const auto& w : words) table.insert(w);
  for (const auto& w : words) table.insert(w);
  for (const auto& w : words) table.insert(w);
  for (const auto& w : words) table.insert(w);
  for (const auto& w : words) table.insert(w);
  for (const auto& w : words) table.insert(w);
  std::println("Table cap = {}, Table occupied = {}", table.capacity(),
               table.occupied());

  std::println("Table.find(10) = {}", table.find(words.at(10))->text);

  table.printStats();
  table.printTable();
  return 0;
}