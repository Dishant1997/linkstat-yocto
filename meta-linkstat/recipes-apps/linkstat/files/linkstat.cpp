// linkstat: print per-interface RX/TX byte counters from /proc/net/dev
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main() {
    std::ifstream f("/proc/net/dev");
    if (!f) {
        std::cerr << "linkstat: cannot open /proc/net/dev\n";
        return 1;
    }

    std::string line;
    std::getline(f, line);   // skip 2 header lines
    std::getline(f, line);

    std::cout << "IFACE            RX_BYTES        TX_BYTES\n";
    while (std::getline(f, line)) {
        auto colon = line.find(':');
        if (colon == std::string::npos) continue;

        std::string iface = line.substr(0, colon);
        // trim leading spaces
        iface.erase(0, iface.find_first_not_of(" \t"));

        std::istringstream vals(line.substr(colon + 1));
        std::vector<unsigned long long> f_;
        unsigned long long v;
        while (vals >> v) f_.push_back(v);

        // field 0 = rx bytes, field 8 = tx bytes (per /proc/net/dev layout)
        if (f_.size() >= 9) {
            std::cout << iface;
            for (size_t i = iface.size(); i < 16; ++i) std::cout << ' ';
            std::cout << f_[0] << "\t" << f_[8] << "\n";
        }
    }
    return 0;
}
