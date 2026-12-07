#include "UpgradeReporter.h"

int main() {
  UpgradeReporter reporter;

  reporter.readFile("test.txt");

  reporter.displayUpgrades();
  return 0;
}  
