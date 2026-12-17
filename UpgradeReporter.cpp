#include "UpgradeReporter.h"

#include <iostream>
#include <utility>

void UpgradeReporter::generateReport(LogParser &parser,
                                     std::istream &input,
                                     const std::string &date) {

  transactions.clear();
  latestDate.clear();

  while (auto transaction = parser.parseNext(input)) {

    const std::string &transactionDate = transaction->getDate();

    // User specified a date
    if (!date.empty()) {
      if (transactionDate == date) {
        transactions.push_back(std::move(*transaction));
      }
    }

    // Find all transactions on the most recent date
    else {
      if (transactionDate > latestDate) {
        latestDate = transactionDate;
        transactions.clear();
      }

      if (transactionDate == latestDate) {
        transactions.push_back(std::move(*transaction));
      }
    }
  }
}

void UpgradeReporter::display() const {

  if (transactions.empty()) {
    std::cout << "No upgrades found.\n";
    return;
  }

  for (const auto &transaction : transactions) {

    std::cout << "Date: " << transaction.getDate() << '\n'
              << "Time: " << transaction.getTime() << '\n';

    for (const auto &upgrade : transaction.getUpgrades()) {
      std::cout << "  " << upgrade.getPackageName() << "  "
                << upgrade.getOldVersion() << " -> "
                << upgrade.getNewVersion() << '\n';
    }

    std::cout << '\n';
  }
}
