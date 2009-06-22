#ifndef _LIBNFI_ENCRYPTED_CONTENT_LIST_H
#define _LIBNFI_ENCRYPTED_CONTENT_LIST_H

#include <fstream>
#include <string>

#include "BinarySearchList.h"

namespace libnfi {

class EncryptedContentList : private std::ifstream, public BinarySearchList
{
    private:
        std::string unscramble(const std::string &str);
        std::string unscramble_http(const std::string &str);
        size_t unscramble_linecnt(const std::string &str);

    public:
        void read(const char *filename);

        void eat(EncryptedContentList &other) { BinarySearchList::eat(other); }
};

}

#endif
