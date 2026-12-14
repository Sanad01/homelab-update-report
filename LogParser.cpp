#include "LogParser.h"

PackageUpgrade::PackageUpgrade(const std::string &packageName,
                               const std::string &oldVersion,
                               const std::string &newVersion)
  : packageName(packageName), oldVersion(oldVersion), newVersion(newVersion) {}
      
const std::string &PackageUpgrade::getPackageName() const { return packageName; }
const std::string &PackageUpgrade::getOldVersion() const { return oldVersion; }
const std::string &PackageUpgrade::getNewVersion() const { return newVersion; }

//---------------------------------------------------------------------------------//
//---------------------------------------------------------------------------------//
//---------------------------------------------------------------------------------//

UpgradeTransaction::UpgradeTransaction(const std::string &date, const std::string &time)
  : date(date), time(time) {}

void UpgradeTransaction::addUpgrade(const PackageUpgrade &upgrade) {
    upgrades.push_back(upgrade);
}

const std::string &UpgradeTransaction::getDate() const {
    return date;
}

const std::string &UpgradeTransaction::getTime() const {
    return time;
}

const std::vector<PackageUpgrade> &UpgradeTransaction::getUpgrades() const {
    return upgrades;
}
