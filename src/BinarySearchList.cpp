#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
#include <vector>
#include <unistd.h>

#include "BinarySearchList.h"

#define CHUNK_SIZE (100 * 1024)

using namespace std;

namespace libnfi {

BinarySearchList::BinarySearchList()
    : big_array_(NULL),
      big_array_size_(0),
      big_array_alloc_size_(0)
{
}

BinarySearchList::~BinarySearchList()
{
    if (big_array_)
        free(big_array_);
}

inline void BinarySearchList::realloc(size_t size)
{
    char *old_array = big_array_;
    char *mem = reinterpret_cast<char *>(::realloc(big_array_, size));
    if (!mem)
        throw bad_alloc();
    big_array_alloc_size_ = size;

    intptr_t diff = mem - old_array;
    big_array_ = mem;
    if (diff) {
        for (std::vector<index_node_t>::iterator it = indices_.begin();
                it < indices_.end(); ++it)
            it->str += diff;
    }
}

void BinarySearchList::reserve(size_t size, size_t num_urls)
{
    indices_.reserve(num_urls);
    if (big_array_alloc_size_ < size)
        realloc(size);
}

void BinarySearchList::add(const char *url, size_t url_size)
{
    if (url_size > big_array_alloc_size_ - big_array_size_) {
        size_t new_size = big_array_alloc_size_;
        new_size += ((url_size / CHUNK_SIZE) + 1) * CHUNK_SIZE;
        realloc(new_size);
    }

    memcpy(big_array_ + big_array_size_, url, url_size);
    indices_.push_back(index_node_t(big_array_ + big_array_size_, url_size));
    big_array_size_ += url_size;
}

void BinarySearchList::reset()
{
    indices_.clear();
    big_array_size_ = 0;
}

bool BinarySearchList::less_than(const index_node_t &a, const index_node_t &b)
{
    int k = memcmp(a.str, b.str, std::min(a.size, b.size));
    if (k != 0)
        return k < 0;
    return a.size < b.size;
}

void BinarySearchList::sort()
{
    std::sort(indices_.begin(), indices_.end(), less_than);
}

bool BinarySearchList::find(const char *url, size_t url_size)
{
    register int32_t low = 0, high = indices_.size() - 1;
    while (low <= high) {
        int32_t mid = (low + high) / 2;
        int k = memcmp(url, indices_[mid].str,
                std::min(url_size, indices_[mid].size));
        if (k == 0)
            return url_size >= indices_[mid].size;
        else if (k < 0)
            high = mid - 1;
        else
            low = mid + 1;
    }
    return false;
}

}
