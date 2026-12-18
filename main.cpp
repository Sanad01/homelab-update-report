#include "UpgradeReporter.h"
#include "AptParser.h"

#include <fstream>
#include <iostream>
#include <regex>
#include <string>

using namespace std;

int main(int argc, char *argv[]) {
  UpgradeReporter reporter;
  AptParser parser;

  string date;

  const regex datePattern("[0-9]{4}-[0-9]{2}-[0-9]{2}");

  for (int i = 1; i < argc; ++i) {
    const string option = argv[i];

    if (option.size() != 2 || option[0] != '-') {
      cerr << "Unexpected argument: " << option << '\n';
      return 1;
    }

    switch (option[1]) {
    case 'h':
      cout << "Show package upgrades for a given date.\n\n"
           << "Usage\n"
           << "  " << argv[0] << " [-d YYYY-MM-DD]\n\n"
           << "Options\n"
           << "  -d YYYY-MM-DD  Show upgrades for the specified date.\n"
           << "                 Defaults to the most recent upgrade date.\n"
           << "  -h             Display this help message.\n";

      return 0;

    case 'd':
      if (i + 1 >= argc || argv[i + 1][0] == '-' || !regex_match(argv[i+1], datePattern)) {
        cerr << "-d requires a date in YYYY-MM-DD format.\n";
        return 1;
      }

      date = argv[++i]; // have to increment i here to avoid cerr above
      
      break;

    default:
      cerr << "Unknown option: " << option << '\n';
      return 1;
    }
  }

  ifstream file("test.txt");

  if (!file.is_open()) {
    cerr << "Couldn't open file.\n";
    return 1;
  }

  reporter.generateReport(parser, file, date);

  reporter.display();

  return 0;
}
