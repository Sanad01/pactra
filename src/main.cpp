#include "UpgradeReporter.h"
#include "AptParser.h"

#include <stdexcept>
#include <fstream>
#include <iostream>
#include <regex>
#include <string>

using namespace std;

int main(int argc, char *argv[]) {
  string date;
    const regex datePattern("[0-9]{4}-[0-9]{2}-[0-9]{2}");

  for (int i = 1; i < argc; ++i) {
    const string option = argv[i];

    if (option.size() < 2 || option[0] != '-' ||
        (option[1] != '-' && option.size() != 2)) {
      cerr << "Unexpected argument: " << option << '\n';
      return 1;
    }

    switch (option[1]) {
    case 'h':
      cout << "Pactra - Linux package update tracking and reporting\n\n"
           << "Usage:\n"
           << "  " << argv[0] << " [options]\n\n"
           << "Options:\n"
           << "  -d YYYY-MM-DD    Show upgrades for the specified date.\n"
           << "                   Defaults to the most recent upgrade date.\n"
           << "  -v, --version    Display the current version.\n"
           << "  -h               Display this help message.\n\n"
           << "Examples:\n"
           << "  pactra\n"
           << "  pactra -d 2026-12-17\n"
           << "  pactra --version\n";

      return 0;

    case 'd':
      if (i + 1 >= argc || argv[i + 1][0] == '-' || !regex_match(argv[i+1], datePattern)) {
        cerr << "-d requires a date in YYYY-MM-DD format.\n";
        return 1;
      }

      date = argv[++i]; // have to increment i here to avoid cerr above

      break;

    case 'v':
      std::cout << "pactra " << PACTRA_VERSION << std::endl;
      return 0;

    case '-':
      if (option == "--version") {
        std::cout << "pactra " << PACTRA_VERSION << std::endl;
	return 0;
      } else {
        cerr << "Unknown option: " << option << std::endl;
	return 1;
      }

    default:
      cerr << "Unknown option: " << option << std::endl;
      return 1;
    }
  }

  UpgradeReporter reporter;
  const std::string osId = reporter.readOsId();
  std::ifstream historyLog = reporter.openHistoryLog(osId);

  if (osId == "ubuntu" || osId == "debian") {
    AptParser parser;
    reporter.generateReport(parser, historyLog, date);
  } else if (osId == "arch") {
    std::cout << "we are on arch and everything is working\n"; 
  } else {
    throw std::runtime_error("Unsupported OS: " + osId);
  }

  reporter.display();

  return 0;
}
