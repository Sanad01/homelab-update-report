// #include "UpgradeReporter.h"

// #include <cstddef>
// #include <fstream>
// #include <iostream>
// #include <stdexcept>

// using namespace std;

// UpgradeReporter::UpgradeReporter() {}

// UpgradeReporter::~UpgradeReporter() {}

// const int UpgradeReporter::readFile(const string &fName, const string& date, const bool dateFlag) {

//   ifstream file(fName);

//   if (!file.is_open()) {
//     throw runtime_error("Couldn't open file\n");
//   }

//   const int linesRead = findUpgrade(file, date, dateFlag);

//   file.close();

//   return linesRead;
// }

// const int UpgradeReporter::findUpgrade(ifstream &file, const string &date, const bool dateFlag) {
//   int linesRead = 0;
//   string line = "";
//   string incompleteUpgrade;
//   string completeUpgrade;
//   bool foundDate = false;

//   while (getline(file, line)) {
//     ++linesRead;

//     if (line.find("Start-Date:") == 0) {
//       incompleteUpgrade.clear();
//     }

//     if (line.find("Upgrade:") == 0) {
//       incompleteUpgrade = line;
//     }
    
//     // this branch will only run if the user enters an existing date    
//     if (dateFlag == true && line.find("End-Date: " + date) == 0) {
//       completeUpgrade = incompleteUpgrade;
//       foundDate = true; 
//     }

//     // this branch will run when the user doesn't use a date
//     if (dateFlag == false && line.find("End-Date: ") == 0) {
//        completeUpgrade = incompleteUpgrade;
//     }
//   }

//   // user picked a date that doesn't exist
//   if (!foundDate && completeUpgrade.empty()) {
//     cout << "Selected date doesn't exist\n";
//     return linesRead;
//   }

//   cout << "Upgrades parsed: " << parseUpgrade(completeUpgrade, 9) << endl; // 9 is the chars in "Upgrade: "
  
//   return linesRead;
// }

// const int UpgradeReporter::parseUpgrade(const string &upgrade,
//                                         const int prefixSize) {

//   int upgradesParsed = 0;
//   size_t nameStart = prefixSize;
//   size_t closeParen = 0;
//   while (closeParen == 0 or upgrade[closeParen + 1] == ',') {
//     if (upgradesParsed != 0) {
//       nameStart = closeParen + 3;
//     }
//     size_t nameEnd = upgrade.find(" (", nameStart);
//     size_t comma = upgrade.find(", ", nameEnd);
//     closeParen = upgrade.find(')', nameEnd);

//     // make sure log entries are malformed by checking the find return value
//     // npos means not found
//     if (nameEnd != string::npos && closeParen != string::npos &&
//         comma != string::npos && comma < closeParen) {
//       int oldVersionStart = nameEnd + 2; // Skip " ("
//       int newVersionStart = comma + 2;   // Skip ", "

//       string packageName = upgrade.substr(nameStart, nameEnd - nameStart);
//       string oldVersion =
//           upgrade.substr(oldVersionStart, comma - oldVersionStart);
//       string newVersion =
//           upgrade.substr(newVersionStart, closeParen - newVersionStart);

//       upgrades.push_back(packageName + "  " + oldVersion + " → " + newVersion);
//       ++upgradesParsed;
//     }
//   }
//   return upgradesParsed;
// }

// void UpgradeReporter::displayUpgrades() const {

//   for (const string &upgradeLine : upgrades) {
//     cout << upgradeLine << '\n';
//   }
// }

