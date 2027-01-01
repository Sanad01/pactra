#pragma once

#include "LogParser.h"

#include <string_view>
#include <array>
#include <fstream>
#include <string>
#include <vector>

class UpgradeReporter {
public:
  class LogCandidate {
  public:
    const std::string path;
    const std::string_view osName;
  };

  const std::string readOsId() const;
  void generateReport(LogParser &parser, std::istream &input,
                      const std::string &date = "");
  void display() const;
  std::ifstream openHistoryLog(const std::string &osId) const;  

private:
  inline static const std::array<LogCandidate, 3> candidates{
      LogCandidate{"/var/log/apt/history.log", "ubuntu"},
      LogCandidate{"/var/log/pacman.log", "arch"},
      LogCandidate{"/var/log/apt/history.log", "debian"}};
  std::string latestDate;
  std::vector<UpgradeTransaction> transactions;
};
