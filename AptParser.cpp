#include "AptParser.h"
#include "LogParser.h"
#include <cstddef>
#include <optional>
#include <vector>

std::optional<UpgradeTransaction> AptParser::parseNext(std::istream &input) {
  std::string line = "";
  std::string date = "";
  std::string time = "";
  std::vector<PackageUpgrade> upgrades;
  
  while (getline(input, line)) {
    if (line.find("Start-Date:") == 0) {
      upgrades.clear(); // empty vector to make sure transactions don't carry over. Transactions can carry over if an end date is missing
      date = line.substr(12, 10);
      time = line.substr(24, 8);      
    }

    if (line.find("Upgrade:") == 0) {
      parseUpgrade(line, 9, upgrades);
    }

    if (line.find("End-Date:") == 0  && !upgrades.empty()) {
      return UpgradeTransaction(date, time, std::move(upgrades));
    }
  }
  return std::nullopt;
}

void AptParser::parseUpgrade(const std::string &upgrade, const int prefixSize, std::vector<PackageUpgrade> &upgrades) {

  int upgradesParsed = 0;
  size_t nameStart = prefixSize;
  size_t closeParen = 0;
  while (closeParen == 0 or upgrade[closeParen + 1] == ',') {
    if (upgradesParsed != 0) {
      nameStart = closeParen + 3;
    }
    size_t nameEnd = upgrade.find(" (", nameStart);
    size_t comma = upgrade.find(", ", nameEnd);
    closeParen = upgrade.find(')', nameEnd);

    // make sure log entries are malformed by checking the find return value
    // npos means not found
    if (nameEnd != std::string::npos && closeParen != std::string::npos &&
        comma != std::string::npos && comma < closeParen) {
      const size_t oldVersionStart = nameEnd + 2; // Skip " ("
      const size_t newVersionStart = comma + 2;   // Skip ", "

      const std::string packageName = upgrade.substr(nameStart, nameEnd - nameStart);
      const std::string oldVersion =
          upgrade.substr(oldVersionStart, comma - oldVersionStart);
      const std::string newVersion =
          upgrade.substr(newVersionStart, closeParen - newVersionStart);

      upgrades.emplace_back(PackageUpgrade(packageName, oldVersion, newVersion));
      ++upgradesParsed;
    }
  }
}
