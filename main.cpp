#include "tinyexpr.h"
#include <iostream>
#include <iterator>
#include <map>
#include <string>
#include <vector>

using std::cin;
using std::cout;
using std::map;
using std::string;
using std::vector;

void nextline();

int main() {
  vector<double> previousResults;
  map<int, string> previousExpressions;
  bool running = true;

  while (running) {
    bool printresult = true;
    string current;
    cout << previousResults.size() << " | » ";

    if (!std::getline(cin, current)) {
      break;
    } else {
      cout << "\033[A\r";
    }

    if (current.empty()) {
      continue;
    }

    if (current == "exit") {
      break;
    }

    int err = 0;
    int cmderr = 0;

    if (current[0] == 'g') {
      nextline();
      printresult = false;
      string amountback;
      if (previousResults.size() == 0) {
        cout << "≥ No history\n";
        continue;
      }
      if (current.length() > 1 && current[1] == ' ') {
        amountback = current.substr(2);
      } else {
        amountback = current.substr(1);
      }
      if (amountback.empty()) {
        cout << "≥ Not enough arguments\n";
        continue;
      }

      try {
        int amountback_i = std::stoi(amountback);
        if (amountback_i >= 0 &&
            amountback_i < static_cast<int>(previousResults.size())) {
          double val = previousResults[amountback_i];
          string expr = previousExpressions[amountback_i];
          cout << expr << " = " << val << "\n";
        } else {
          cout << "≥ Invalid index (history size: "
               << previousResults.size() - 1 << ")\n";
        }
      } catch (const std::exception &) {
        cout << "≥ Invalid number\n";
      }
      continue;
    }
    if (current == "ch") {
      nextline();
      printresult = false;
      previousResults.clear();
      continue;
    }

    if (current == "vh") {
      printresult = false;
      cout << "|Nr|------Expression------|----Result----|\n";
      for (int i = 0; i < previousResults.size(); i++) {
        cout << "[" << i << "] " << previousExpressions[i] << "  |  " << previousResults[i]
             << "\n";
      }
      cout << "|----------------------|--------------|" << "\n";

      continue;
    }

    double result = te_interp(current.c_str(), &err);
    if (err != 0) {
      nextline();
      cout << "≥ Unknown command or Invalid Expression\n";
      continue;
    }
    if (printresult) {
      cout << previousResults.size() << " | " << current << " = " << result
           << "\n";
      previousResults.push_back(result);
      previousExpressions[previousResults.size() - 1] = current;
    }
  }

  return 0;
}

void nextline() { cout << "\n"; }
