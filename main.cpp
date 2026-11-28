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