#include <fstream>
#include <string>
#include <vector>

using namespace std;

class UpgradeReporter {

public:
  UpgradeReporter();
  ~UpgradeReporter();

  const int readFile(const string &fName, const string& date, const bool dateFlag);
  void displayUpgrades() const;

private:
  /*
   *@desc: Reads a file to get the latest upgrad WITH AN END-DATE
   *@param: fName - the name of the file to be read
   *@return: returns the number of lines read
   */
  const int findUpgrade(ifstream &file, const string &date, const bool dateFlag);
  const int parseUpgrade(const string &upgrade, const int prefixSize);
  vector<string> upgrades;
};  
