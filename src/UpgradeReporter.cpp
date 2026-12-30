#include "UpgradeReporter.h"

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

void UpgradeReporter::generateReport(LogParser &parser,
                                     std::istream &input,
                                     const std::string &date) {
  
  transactions.clear();
  latestDate.clear();

  while (auto transaction = parser.parseNext(input)) {

    const std::string &transactionDate = transaction->getDate();

    // User specified a date
    if (!date.empty()) {
      if (transactionDate == date) {
        transactions.push_back(std::move(*transaction));
      }
    }

    // Find all transactions on the most recent date
    else {
      if (transactionDate > latestDate) {
        latestDate = transactionDate;
        transactions.clear();
      }

      if (transactionDate == latestDate) {
        transactions.push_back(std::move(*transaction));
      }
    }
  }
}

void UpgradeReporter::display() const {

  if (transactions.empty()) {
    std::cout << "No upgrades found.\n";
    return;
  }

  for (const auto &transaction : transactions) {

    std::cout << "Date: " << transaction.getDate() << '\n'
              << "Time: " << transaction.getTime() << '\n';

    for (const auto &upgrade : transaction.getUpgrades()) {
      std::cout << "  " << upgrade.getPackageName() << "  "
                << upgrade.getOldVersion() << " -> "
                << upgrade.getNewVersion() << '\n';
    }

    std::cout << '\n';
  }
}

std::ifstream UpgradeReporter::openHistoryLog(const std::string &osId) const {
  for (const auto &candidate : candidates) {
    if (candidate.osName == osId) {
      std::ifstream historyLog(candidate.path);

      if (historyLog.is_open()) {
        return historyLog;
      } else {
        throw(std::runtime_error("Could not open history log"));
      }
    }
  }
  throw(std::runtime_error("Could not find matching history log"));
}

const std::string UpgradeReporter::readOsId() const {
  std::ifstream osRelease("/etc/os-release");

   if (!osRelease.is_open()) {
        throw std::runtime_error("Could not open /etc/os-release");
    }

    std::string line;
    while (std::getline(osRelease, line)) {
        if (line.find("ID=") != 0) {
            continue;
        }

        std::string id = line.substr(3);

        return id;
    }

    throw std::runtime_error("ID field not found in /etc/os-release");
}
