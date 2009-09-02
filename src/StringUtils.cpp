#include <ctype.h>
#include <string>

#include "StringUtils.h"

using namespace std;

namespace libnfi {

string StringUtils::trim_left(const string &str, const char *delims)
{
    string res(str);
    string::size_type idx = res.find_first_not_of(delims);
    if (idx == string::npos)
        res.erase();
    else
        res.erase(0, idx);
    return res;
}

string StringUtils::trim_right(const string &str, const char *delims)
{
    string res(str);
    string::size_type idx = res.find_last_not_of(delims);
    if (idx != string::npos)
        res.erase(idx + 1);
    return res;
}

void StringUtils::uppercase(string &str)
{
    string::size_type size(str.size());
    for (string::size_type i = 0; i < size; ++i) {
        if (str[i] >= 'a' && str[i] <= 'z')
            str[i] -= 32;
    }
}

}
