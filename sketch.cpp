#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
#include <unordered_map>
#include <algorithm>
#include <chrono>
#include <cstdlib>

struct Item {
    std::string key;
    long long count;
};

struct Node {
    long long count;
    int idx;
};

struct NodeGreater {
    bool operator()(const Node& a, const Node& b) const {
        return a.count > b.count;
    }
};

int main(int argc, char** argv) {
    if (argc < 3) {
        std::cerr << "usage: sketch <file> <K>\n";
        return 1;
    }

    long long Kll = std::atoll(argv[2]);
    if (Kll < 1) Kll = 1;
    if (Kll > 2000000) Kll = 2000000;
    int K = (int)Kll;

    std::cout << "K = " << K << "\n";
    std::cout.flush();

    std::ifstream in(argv[1]);
    if (!in) {
        std::cerr << "cannot open " << argv[1] << "\n";
        return 1;
    }

    auto t0 = std::chrono::steady_clock::now();

    std::vector<Item> table;
    table.reserve(K);
    std::unordered_map<std::string, int> pos;
    pos.reserve(K * 2);
    std::priority_queue<Node, std::vector<Node>, NodeGreater> heap;

    std::string line, proj, page;
    long long views = 0, bytes = 0, lines = 0;

    while (std::getline(in, line)) {
        std::istringstream ss(line);
        if (!(ss >> proj >> page >> views >> bytes)) continue;
        ++lines;

        std::string key = proj + "/" + page;
        std::unordered_map<std::string, int>::iterator it = pos.find(key);

        if (it != pos.end()) {
            int i = it->second;
            table[i].count += views;
            Node nd;
            nd.count = table[i].count;
            nd.idx = i;
            heap.push(nd);
        } else if ((int)table.size() < K) {
            Item item;
            item.key = key;
            item.count = views;
            pos[key] = (int)table.size();
            table.push_back(item);
            Node nd;
            nd.count = views;
            nd.idx = (int)table.size() - 1;
            heap.push(nd);
        } else {
            while (!heap.empty() && heap.top().count != table[heap.top().idx].count)
                heap.pop();
            if (heap.empty()) {
                for (int i = 0; i < (int)table.size(); ++i) {
                    Node nd;
                    nd.count = table[i].count;
                    nd.idx = i;
                    heap.push(nd);
                }
                continue;
            }
            int minIdx = heap.top().idx;
            heap.pop();
            pos.erase(table[minIdx].key);
            table[minIdx].key = key;
            table[minIdx].count += views;
            pos[key] = minIdx;
            Node nd;
            nd.count = table[minIdx].count;
            nd.idx = minIdx;
            heap.push(nd);
        }

        if ((int)heap.size() > 4 * K + 1000) {
            std::priority_queue<Node, std::vector<Node>, NodeGreater> empty;
            heap.swap(empty);
            for (int i = 0; i < (int)table.size(); ++i) {
                Node nd;
                nd.count = table[i].count;
                nd.idx = i;
                heap.push(nd);
            }
        }

        if (lines % 1000000 == 0) {
            std::cout << "  " << (lines / 1000000) << "M lines\n";
            std::cout.flush();
        }
    }

    auto t1 = std::chrono::steady_clock::now();
    double secs = std::chrono::duration<double>(t1 - t0).count();

    std::sort(table.begin(), table.end(),
              [](const Item& a, const Item& b) { return a.count > b.count; });

    long long keyBytes = 0;
    for (int i = 0; i < (int)table.size(); ++i)
        keyBytes += (long long)table[i].key.size();

    std::cout << "----\n";
    std::cout << "K: " << K << "  lines: " << lines << "\n";
    std::cout << "memory approx: "
              << (table.size() * (sizeof(Item) + 4) + keyBytes) / 1024.0 << " KB\n";
    std::cout << "time: " << secs << " s\n";
    for (int i = 0; i < 10 && i < (int)table.size(); ++i)
        std::cout << i + 1 << ". " << table[i].key << "  " << table[i].count << "\n";
    return 0;
}