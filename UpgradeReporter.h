#include <fstream>
#include <string>
#include <vector>
#include "LogParser.h"

class UpgradeReporter {
public:
    void generateReport(LogParser& parser,
                        std::istream& input,
                        const std::string& date = "");

    void display() const;

private:
    std::string latestDate;
    std::vector<UpgradeTransaction> transactions;
};  
