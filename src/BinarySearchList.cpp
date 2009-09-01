#include <cassert>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
#include <vector>

#include "BinarySearchList.h"

#define EXPECTED_LIST_SIZE 50000
#define CHUNK_SIZE (1024 * 50)

#define MIN(a, b) ((a) < (b) ? (a) : (b))

using namespace std;

namespace libnfi {

BinarySearchList::BinarySearchList()
    : big_array_((char *)malloc(CHUNK_SIZE)),
      big_array_size_(0),
      big_array_alloc_size_(CHUNK_SIZE)
{
    if (!big_array_)
        throw bad_alloc();
    indices_.reserve(EXPECTED_LIST_SIZE);
}

BinarySearchList::~BinarySearchList()
{
    assert(big_array_);
    free(big_array_);
}

void BinarySearchList::add(const char *url, size_t url_size)
{
    if (url_size > big_array_alloc_size_ - big_array_size_) {
        size_t new_size = ((big_array_alloc_size_ + url_size)
                / CHUNK_SIZE + 1) * CHUNK_SIZE;
        char *mem = (char *)realloc(big_array_, new_size);
        if (!mem)
            throw bad_alloc();
        size_t diff = (size_t)(mem - big_array_);
        for (std::vector<index_node_t>::iterator it = indices_.begin();
                it < indices_.end(); ++it)
            it->str = (const char *)((size_t)(it->str) + diff);
        big_array_ = mem;
        big_array_alloc_size_ = new_size;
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

bool BinarySearchList::find(const char *url, size_t url_size)
{
    register size_t low = 0, high = indices_.size() - 1;
    while (low <= high) {
        size_t mid = (low + high) / 2;
        int k = memcmp(url, indices_[mid].str,
                MIN(url_size, indices_[mid].size));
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
