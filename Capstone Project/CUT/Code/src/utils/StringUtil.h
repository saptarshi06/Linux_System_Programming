#ifndef STRINGUTIL_H
#define STRINGUTIL_H

#include <string>
#include <set>

namespace StringUtil {
    std::string trim(const std::string& s);
    std::set<std::string> split(const std::string& s, char delim);
    std::string join(const std::set<std::string>& v, char delim);
}

#endif