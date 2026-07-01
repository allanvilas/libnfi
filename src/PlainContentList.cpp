#include <fstream>
#include <stdexcept>
#include <string>

#include "PlainContentList.h"
#include "StringUtils.h"

using namespace std;

namespace libnfi {

void PlainContentList::read(const char *filename)
{
    ifstream f;
    f.open(filename);
    if (f.fail()) {
        string err("Unable to open \"");
        err += filename;
        err += "\" for reading";
        throw runtime_error(err);
    }

    reset();

    string line;
    while (std::getline(f, line)) {
        line = StringUtils::trim(line);
        if (line.empty() || line[0] == '#')
            continue;
        add(line.c_str(), line.size());
    }
    f.close();

    sort();
}

}
