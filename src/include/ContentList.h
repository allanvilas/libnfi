#ifndef _LIBNFI_CONTENT_LIST_H
#define _LIBNFI_CONTENT_LIST_H

#include <cstddef>

namespace libnfi {

class ContentList
{
    private:
        ContentList(const ContentList &);
        const ContentList &operator =(const ContentList &);

    protected:
        ContentList() {}

    public:
        virtual ~ContentList() {}

        virtual void read(const char *filename) = 0;
        virtual bool find(const char *url, size_t size) = 0;
};

}

#endif
