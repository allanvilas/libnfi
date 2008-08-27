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

}
