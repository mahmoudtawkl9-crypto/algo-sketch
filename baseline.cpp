#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "usage: baseline <file>\n";
        return 1;
    }
    std::ifstream in(argv[1]);
    if (!in) {
        std::cerr << "cannot open " << argv[1] << "\n";
        return 1;
    }

    std::unordered_map<std::string, long long> counts;
    counts.reserve(2000000);

    std::string line, proj, page;
    long long views = 0, bytes = 0, lines = 0;

    while (std::getline(in, line)) {
        std::istringstream ss(line);
        if (!(ss >> proj >> page >> views >> bytes)) continue;
        counts[proj + "/" + page] += views;
        ++lines;
    }

    std::vector<std::pair<std::string, long long> > v(counts.begin(), counts.end());
    std::partial_sort(v.begin(), v.begin() + 10, v.end(),
        [](const std::pair<std::string, long long>& a,
           const std::pair<std::string, long long>& b) {
            return a.second > b.second;
        });

    std::cout << "lines: " << lines
              << "  distinct pages: " << counts.size() << "\n";
    for (int i = 0; i < 10 && i < (int)v.size(); ++i) {
        std::cout << i + 1 << ". " << v[i].first << "  " << v[i].second << "\n";
    }
    return 0;
}