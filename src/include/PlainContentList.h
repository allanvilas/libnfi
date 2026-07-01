#ifndef _LIBNFI_PLAIN_CONTENT_LIST_H
#define _LIBNFI_PLAIN_CONTENT_LIST_H

#include "BinarySearchList.h"

namespace libnfi {

class PlainContentList : public BinarySearchList
{
    public:
        void read(const char *filename);
};

}

#endif
