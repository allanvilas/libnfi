#include <fstream>
#include <list>
#include <stdexcept>
#include <string>

#include "WildcardContentList.h"

#include "StringUtils.h"

using namespace std;

namespace libnfi {

bool WildcardContentList::match(const char *pattern,
        const char *str, size_t str_size)
{
    register const char *p = pattern;
    register unsigned char c;
    register size_t n = 0;

    while ((c = *p++) != '\0') {
        switch (c) {
            case '?':
                if (n == str_size)
                    return false;
                break;

            case '\\':
                c = *p++;
                if (str[n] != c)
                    return false;
                break;

            case '*':
                for (c = *p++; c == '?' || c == '*'; c = *p++, ++n) {
                    if (c == '?' && n == str_size)
                        return false;
                }
                if (c == '\0')
                    return true;

                {
                    bool found = false;
                    char c1 = c == '\\' ? *p : c;
                    for (--p; !found && n != str_size; ++n) {
                        if (str[n] == c1)
                            found = true;
                    }
                    if (found && (c = *p++))
                        continue;
                    else
                        return false;
                }
                break;

            default:
                if (str[n] != c)
                    return false;
                break;
        }
        ++n;
    }
    return n == str_size;
}

void WildcardContentList::read(const char *filename)
{
    ifstream f;
    f.open(filename);
    if (f.fail()) {
        string err("Unable to open \"");
        err += filename;
        err += "\" for reading";
        throw runtime_error(err);
    }

    string line;
    while (std::getline(f, line)) {
        line = StringUtils::trim(line);
        if (line.empty() || line[0] == '#')
            continue;
        entries_->push_back(line);
    }
    f.close();
}

bool WildcardContentList::find(const char *url, size_t url_size)
{
    for (list<string>::const_iterator it = entries_->begin();
            it != entries_->end(); ++it) {
        if (match(it->c_str(), url, url_size))
            return true;
    }
    return false;
}

void WildcardContentList::eat(WildcardContentList &other)
{
    entries_.reset(other.entries_.release());
}

}
