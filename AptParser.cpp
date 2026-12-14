#include "AptParser.h"

std::optional<UpgradeTransaction> AptParser::parseNext(std::istream &input) {
  std::string line = "";
  std::string date = "";
  std::string time = "";
  
  while (getline(input, line)) {
    if (line.find("Start-Date:") == 0) {
      for (int i = 12; i >= 21; ++i) {
	date += line[i];
      }

      for (int i = 24; i >= 31; ++i) {
	time += line[i];
      }
    }

    if (line.find("Upgrade:") == 0) {
      incompleteUpgrade = line;
    }

}
