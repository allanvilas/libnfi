#include <fstream>
#include <stdexcept>
#include <sstream>
#include <string>

#include "EncryptedContentList.h"

#define XOR_SECRET "Hjl6mxOnihXPDTUX12s7M6rp9ktPnfGL6U1R6RD7Wq08FJ0jCFeC2\
Gqq0/qB7veo2c3OHCLIuxmTpqANQR1DBwU4DJPkIw9uWt7sQB/42hPVvRn2Ts+5TBUdlAhg1c\
zRN8pIPJx5s"

using namespace std;

namespace libnfi {

void EncryptedContentList::read(const char *filename)
{
    ifstream f;
    f.open(filename);
    if (f.fail()) {
        string err("Unable to open \"");
        err += filename;
        err += + "\" for reading";
        throw runtime_error(err);
    }

    // Read the number of lines
    string line;
    std::getline(f, line);
    size_t numlines = unscramble_linecnt(line);

    // Find the size of the entries
    std::streampos start = f.tellg();
    f.seekg(0, std::fstream::end);
    std::streampos end = f.tellg();
    f.seekg(start, std::fstream::beg);

    // Reserve the expected space required
    reserve((end - start) / 2, numlines);

    // Read the URLs
    while (std::getline(f, line)) {
        string unscrambled = unscramble_http(line);
        add(unscrambled.c_str(), unscrambled.size());
        if (get_count() == numlines)
            break;
    }
    f.close();

    // Make sure the header information matches
    if (get_count() != numlines)
        throw runtime_error("The number of lines in the list does \
not match the information in the header");
}

inline string EncryptedContentList::unscramble(const string &str)
{
    static const char *xor_string = XOR_SECRET;

    string::size_type res_len = str.size() / 2;
    string res;
    res.resize(res_len);

    unsigned char prev_data = 0;
    for (string::size_type i = 0; i < res_len; ++i) {
        char high = str[i * 2];
        char low = str[i * 2 + 1];

        if (high >= 'A')
            high -= 'A' - 10;
        else
            high -= '0';

        if (low >= 'A')
            low -= 'A' - 10;
        else
            low -= '0';

        unsigned char data = (high << 4) | low;
        res[i] = xor_string[i % sizeof(XOR_SECRET)] ^ data ^ prev_data;
        prev_data = data;
    }

    return res;
}

inline string EncryptedContentList::unscramble_http(const string &str)
{
    string res(unscramble(str));
    res[0] = 'H';
    res[1] = 'T';
    res[2] = 'T';
    res[3] = 'P';
    return res;
}

inline size_t EncryptedContentList::unscramble_linecnt(const string &str)
{
    string unscrambled(unscramble(str));

    // Clear the 7th bit
    for (string::size_type i = 0; i < unscrambled.size(); ++i)
        unscrambled[i] &= (1 << 7) - 1;

    // Find the first non-space character
    string::size_type first_number = unscrambled.find_first_not_of(" ");
    if (first_number == string::npos)
        throw runtime_error("Corrupted list header");

    // Convert to size_t
    istringstream iss(unscrambled.substr(first_number));
    size_t res;
    iss >> res;
    return res;
}

}
