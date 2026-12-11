#ifndef GUI_FORMAT_H
#define GUI_FORMAT_H

#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>

class Format {
public:
    static std::string fixed(double value, int decimals) {
        std::ostringstream os;
        os << std::fixed << std::setprecision(decimals) << value;
        return os.str();
    }

    static std::string grouped(double value, int decimals) {
        std::string s = fixed(std::fabs(value), decimals);
        std::size_t dot = s.find('.');
        std::string whole = dot == std::string::npos ? s : s.substr(0, dot);
        std::string rest = dot == std::string::npos ? "" : s.substr(dot);
        std::string out;
        int count = 0;
        for (int i = static_cast<int>(whole.size()) - 1; i >= 0; --i) {
            out.insert(out.begin(), whole[static_cast<std::size_t>(i)]);
            if (++count % 3 == 0 && i > 0) out.insert(out.begin(), ',');
        }
        return (value < 0 ? "-" : "") + out + rest;
    }

    static std::string watts(double w) {
        if (std::fabs(w) >= 10000.0) return grouped(w / 1000.0, 2) + " kW";
        return grouped(w, 1) + " W";
    }

    static std::string celsius(double c) { return fixed(c, 1) + "°C"; }
};

#endif
