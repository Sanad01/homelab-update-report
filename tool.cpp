#include "UpgradeReporter.h"

#include <cstddef>
#include <fstream>
#include <iostream>
#include <stdexcept>

using namespace std;

UpgradeReporter::UpgradeReporter() {}

UpgradeReporter::~UpgradeReporter() {}

const int UpgradeReporter::readFile(const string &fName) {

  ifstream file(fName);

  if (!file.is_open()) {
    throw runtime_error("Couldn't open file\n");
  }

  const int linesRead = findUpgrade(file, "2026-11-23");

  file.close();

  return linesRead;
}

const int UpgradeReporter::findUpgrade(ifstream &file, const string &date) {
  int linesRead = 0;
  string line = "";
  string incompleteUpgrade;
  string completeUpgrade;

  while (getline(file, line)) {
    ++linesRead;

    if (line.find("Start-Date:") == 0) {
      incompleteUpgrade.clear();
    }

    if (line.find("Upgrade:") == 0) {
      incompleteUpgrade = line;
    }

    if (line.find("End-Date: " + date) == 0) {
      completeUpgrade = incompleteUpgrade;
      parseUpgrade(completeUpgrade, 9); // 9 is the chars in "Upgrade: "
    }
  }

  return linesRead;
}

const int UpgradeReporter::parseUpgrade(const string &upgrade,
                                        const int prefixSize) {

  int upgradesParsed = 0;
  size_t nameStart = prefixSize;
  size_t closeParen = 0;
  while (closeParen == 0 or upgrade[closeParen + 1] == ',') {
    if (upgradesParsed != 0) {
      nameStart = closeParen + 2;
    }
    size_t nameEnd = upgrade.find(" (", nameStart);
    size_t comma = upgrade.find(", ", nameEnd);
    closeParen = upgrade.find(')', nameEnd);

    if (nameEnd != string::npos && closeParen != string::npos &&
        comma < closeParen) {
      int oldVersionStart = nameEnd + 2; // Skip " ("
      int newVersionStart = comma + 2;   // Skip ", "

      string packageName = upgrade.substr(nameStart, nameEnd - nameStart);
      string oldVersion =
          upgrade.substr(oldVersionStart, comma - oldVersionStart);
      string newVersion =
          upgrade.substr(newVersionStart, closeParen - newVersionStart);

      upgrades.push_back(packageName + "  " + oldVersion + " → " + newVersion);
      ++upgradesParsed;
    }
  }
  return upgradesParsed;
}

void UpgradeReporter::displayUpgrades() const {

  for (const string &upgradeLine : upgrades) {
    cout << upgradeLine << '\n';
  }
}
