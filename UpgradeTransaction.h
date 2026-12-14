#pragma once

#include "LogParser.h"

#include <string>
#include <vector>
/*
  UpgradeREporter is resposible for coordinating the LogParser
  and the filtering of parsed logs
*/
class UpgradeReporter {
public:
  UpgradeReporter() = default;
  ~UpgradeReporter() = default;
  
  void generateReport(LogParser &parser, std::istream &input,
                      const std::string &date = "");

  void display() const;

private:
  std::string latestDate;

  std::vector<UpgradeTransaction> transactions;
};
