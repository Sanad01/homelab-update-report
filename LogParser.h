#pragma once

#include <istream>
#include <optional>
#include <string>
#include <vector>

/*
holds information about the one upgrade
*/
class PackageUpgrade {
public:
  PackageUpgrade(const std::string &packageName, const std::string &oldVersion,
                 const std::string &newVersion);

  const std::string &getPackageName() const;
  const std::string &getOldVersion() const;
  const std::string &getNewVersion() const;

private:
  std::string packageName;
  std::string oldVersion;
  std::string newVersion;
};

/*
  An upgrade transaction contains a vector of packageupgrades with the date
*/
class UpgradeTransaction {
public:
  UpgradeTransaction(const std::string &date, const std::string &time, std::vector<PackageUpgrade> &&upgrades); // Accept an rvalue reference to make ownership transfer explicit

  const std::string &getDate() const;
  const std::string &getTime() const;

  const std::vector<PackageUpgrade> &getUpgrades() const;

private:
  std::string date;
  std::string time;

  std::vector<PackageUpgrade> upgrades;
};

/*
  Abstract class that takes care of parsing the next transaction (one at a time)
  Doesn't always produce a transaction.
  Linux distros store upgrade logs differently, and so all classes that inherit
  from this will take care of parsing their specific linux upgrade manager. This
  is done through parsenext
*/
class LogParser {
public:
  LogParser() = default;

  virtual ~LogParser() = default;

  virtual std::optional<UpgradeTransaction> parseNext(std::istream &input) = 0;

protected:
  virtual void parseUpgrade(const std::string &upgrade, const int prefixSize,
                            std::vector<PackageUpgrade> &upgrades) = 0;
};
