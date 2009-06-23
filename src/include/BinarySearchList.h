#ifndef _LIBNFI_BINARY_SEARCH_LIST_H
#define _LIBNFI_BINARY_SEARCH_LIST_H

#include <vector>

namespace libnfi {

class BinarySearchList
{
    private:
        struct index_node_t
        {
            const char *str;
            size_t size;

            index_node_t(const char *str, size_t size)
                : str(str), size(size) {}
        };

        BinarySearchList(const BinarySearchList &);
        const BinarySearchList &operator =(const BinarySearchList &);

        char *big_array_;
        size_t big_array_size_;
        size_t big_array_alloc_size_;

        std::vector<index_node_t> indices_;

    protected:
        BinarySearchList();
        virtual ~BinarySearchList();

        void add(const char *url, size_t url_size);
        void reset();

        size_t get_count() { return indices_.size(); }

    public:
        bool find(const char *url, size_t url_size);
};

}

#endif
