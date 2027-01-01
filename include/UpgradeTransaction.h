#pragma once

#include <string>
#include <vector>


// Represents an individual package upgrade and its version changes.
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

// Represents a collection of package upgrades performed
// during a single package manager transaction.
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



