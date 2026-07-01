#ifndef _LIBNFI_BINARY_SEARCH_LIST_H
#define _LIBNFI_BINARY_SEARCH_LIST_H

#include <vector>

#include "ContentList.h"

namespace libnfi {

class BinarySearchList : public ContentList
{
    private:
        struct index_node_t
        {
            const char *str;
            size_t size;

            index_node_t(const char *str, size_t size)
                : str(str), size(size) {}
        };

        char *big_array_;
        size_t big_array_size_;
        size_t big_array_alloc_size_;

        std::vector<index_node_t> indices_;

        void realloc(size_t size);
        static bool less_than(const index_node_t &a, const index_node_t &b);

    protected:
        BinarySearchList();
        virtual ~BinarySearchList();

        void reserve(size_t size, size_t num_urls);
        void trim() { realloc(big_array_size_); }

        void add(const char *url, size_t url_size);
        void reset();
        void sort();

        size_t get_count() { return indices_.size(); }

    public:
        bool find(const char *url, size_t url_size);
};

}

#endif
