#pragma once

#include "LogParser.h"


class AptParser : public LogParser {
public:
  AptParser() = default;
  ~AptParser() = default;

  std::optional<UpgradeTransaction> parseNext(std::istream &input) override;

private:
  void parseUpgrade(const std::string &upgrade, const int prefixSize,
                          std::vector<PackageUpgrade> &upgrades) override;
};  
