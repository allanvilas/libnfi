#ifndef _LIBNFI_WILDCARD_CONTENT_LIST_H
#define _LIBNFI_WILDCARD_CONTENT_LIST_H

#include <list>
#include <string>

#include "ContentList.h"

namespace libnfi {

class WildcardContentList : public ContentList
{
    private:
        std::list<std::string> entries_;

        WildcardContentList(const WildcardContentList &);
        const WildcardContentList &operator =(const WildcardContentList &);

        bool match(const char *pattern, const char *str, size_t str_len);

    public:
        WildcardContentList() {}

        void read(const char *filename);
        bool find(const char *url, size_t url_size);
};

}

#endif
