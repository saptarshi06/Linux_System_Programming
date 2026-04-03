#include <StringUtil.h>
#include <sstream>
#include <cctype>

using namespace std;

namespace StringUtil {

string trim(const string& s) {
    size_t start = 0;
    while (start < s.size() && isspace((unsigned char)s[start])) start++;

    size_t end = s.size();
    while (end > start && isspace((unsigned char)s[end - 1])) end--;

    return s.substr(start, end - start);
}

set<string> split(const string& s, char delim) {
    set<string> parts;
    string item;
    stringstream ss(s);

    while (getline(ss, item, delim)) {
        item = trim(item);
        if (!item.empty()) parts.insert(item);
    }
    return parts;
}

string join(const set<string>& v, char delim) {
    string out;
    for (auto elm : v){
        out += elm;
    }
    out += delim;
    // for (size_t i = 0; i < v.size(); i++) {
    //     out += v[i];
    //     if (i + 1 < v.size()) out += delim;
    // }
    return out;
}

}