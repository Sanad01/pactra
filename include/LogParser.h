#pragma once

#include "UpgradeTransaction.h"

#include <istream>
#include <optional>
#include <string>
#include <vector>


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
