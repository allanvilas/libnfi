#ifndef _LIBNFI_WILDCARD_CONTENT_LIST_H
#define _LIBNFI_WILDCARD_CONTENT_LIST_H

#include <list>
#include <memory>
#include <string>

namespace libnfi {

class WildcardContentList
{
    private:
        std::auto_ptr<std::list<std::string> > entries_;

        bool match(const char *pattern, const char *str, size_t str_len);

    public:
        WildcardContentList();

        void read(const char *filename);
        bool find(const char *url, size_t url_size);

        void eat(WildcardContentList &other);
};

inline WildcardContentList::WildcardContentList()
    : entries_(new std::list<std::string>)
{
}

}

#endif
