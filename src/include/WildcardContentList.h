#ifndef _LIBNFI_WILDCARD_CONTENT_LIST_H
#define _LIBNFI_WILDCARD_CONTENT_LIST_H

#include <fstream>
#include <list>
#include <string>

namespace libnfi {

class WildcardContentList : private std::ifstream
{
    private:
        std::list<std::string> entries_;

        bool match(const char *pattern, const char *str, size_t str_len);

    public:
        void read(const char *filename);
        bool find(const char *url, size_t url_size);
};

}

#endif
