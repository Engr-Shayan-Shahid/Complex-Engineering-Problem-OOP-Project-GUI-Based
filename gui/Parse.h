#ifndef GUI_PARSE_H
#define GUI_PARSE_H

#include <sstream>
#include <stdexcept>
#include <string>

class Parse {
public:
    static std::string trim(const std::string& s) {
        std::size_t a = 0;
        std::size_t b = s.size();
        while (a < b && (s[a] == ' ' || s[a] == '\t')) ++a;
        while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t')) --b;
        return s.substr(a, b - a);
    }

    static std::string name(const std::string& raw, const std::string& label) {
        std::string s = trim(raw);
        if (s.empty()) throw std::runtime_error(label + " cannot be empty.");
        for (std::size_t i = 0; i < s.size(); ++i) {
            if (s[i] == ',' || s[i] == '#') throw std::runtime_error(label + " cannot contain ',' or '#'.");
        }
        return s;
    }

    static int integer(const std::string& raw, const std::string& label, int lo, int hi) {
        std::string s = trim(raw);
        std::stringstream ss(s);
        int v = 0;
        char extra;
        if (s.empty() || !(ss >> v) || (ss >> extra)) throw std::runtime_error(label + " must be a whole number.");
        if (v < lo || v > hi) {
            throw std::runtime_error(label + " must be between " + std::to_string(lo) + " and " + std::to_string(hi) + ".");
        }
        return v;
    }

    static double real(const std::string& raw, const std::string& label, double lo, double hi) {
        std::string s = trim(raw);
        std::stringstream ss(s);
        double v = 0.0;
        char extra;
        if (s.empty() || !(ss >> v) || (ss >> extra)) throw std::runtime_error(label + " must be a number.");
        if (v < lo || v > hi) {
            std::ostringstream os;
            os << label << " must be between " << lo << " and " << hi << ".";
            throw std::runtime_error(os.str());
        }
        return v;
    }
};

#endif
