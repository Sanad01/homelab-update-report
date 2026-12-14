#pragma once

#include "LogParser.h"


class AptParser : public LogParser {
public:
  AptParser() = default;
  ~AptParser() = default;

  std::optional<UpgradeTransaction> parseNext(std::istream &input) override;  
};  
