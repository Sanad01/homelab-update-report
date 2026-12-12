#include "UpgradeReporter.h"

#include <iostream>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <ostream>
#include <regex>
#include <sstream>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
  UpgradeReporter reporter;

  string date;
  const regex datePattern("[0-9]{4}-[0-9]{2}-[0-9]{2}");
  bool dateFlag = false;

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
                << "                 Defaults to today's date.\n";
      return 0;

    case 'd':
      if (i + 1 >= argc || argv[i + 1][0] == '-') {
        cerr << "-d requires a date in YYYY-MM-DD format.\n";
        return 1;
      }

      ++i;
      date = argv[i];
      dateFlag = true;

      if (!regex_match(date, datePattern)) {
        cerr << "Date must be in YYYY-MM-DD format.\n";
        return 1;
      }
      break;

    default:
      cerr << "Unknown option: " << option << '\n';
      return 1;
    }
  }

  // if (date.empty()) {
  //   const time_t now = time(nullptr);
  //   const tm *localDate = localtime(&now);

  //   if (localDate == nullptr) {
  //     cerr << "Could not determine today's date.\n";
  //     return 1;
  //   }

  //   ostringstream formattedDate;
  //   formattedDate << put_time(localDate, "%Y-%m-%d");
  //   date = formattedDate.str();
  // }

  const int linesRead = reporter.readFile("test.txt", date, dateFlag);

  cout << "Lines read: " << linesRead << endl;

  reporter.displayUpgrades();
  
  return 0;
}
