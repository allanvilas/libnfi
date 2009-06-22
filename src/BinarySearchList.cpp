#include <cassert>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
#include <vector>

#include "BinarySearchList.h"

#define CHUNK_SIZE 1024

#define MIN(a, b) ((a) < (b) ? (a) : (b))

using namespace std;

namespace libnfi {

BinarySearchList::BinarySearchList()
    : big_array_((char *)malloc(CHUNK_SIZE)),
      big_array_size_(0),
      big_array_alloc_size_(CHUNK_SIZE),
      indices_(new vector<index_node_t>)
{
    if (!big_array_)
        throw bad_alloc();
}

BinarySearchList::~BinarySearchList()
{
    if (big_array_)
        free(big_array_);

    delete indices_;
}

void BinarySearchList::add(const char *url, size_t url_size)
{
    if (url_size > big_array_alloc_size_ - big_array_size_) {
        size_t new_size = ((big_array_alloc_size_ + url_size)
                / CHUNK_SIZE + 1) * CHUNK_SIZE;
        char *mem = (char *)realloc(big_array_, new_size);
        if (!mem)
            throw bad_alloc();
        big_array_ = mem;
        big_array_alloc_size_ = new_size;
    }
    memcpy(big_array_ + big_array_size_, url, url_size);
    indices_->push_back(index_node_t(big_array_ + big_array_size_, url_size));
    big_array_size_ += url_size;
}

void BinarySearchList::reset()
{
    indices_->clear();
    big_array_size_ = 0;
}

bool BinarySearchList::find(const char *url, size_t url_size)
{
    register size_t high = indices_->size() - 1, low = 0;
    while (low <= high) {
        size_t mid = (low + high) / 2;
        int k = memcmp(url, (*indices_)[mid].str,
                MIN(url_size, (*indices_)[mid].size));
        if (k == 0)
            return url_size >= (*indices_)[mid].size;
        else if (k < 0)
            high = mid - 1;
        else
            low = mid + 1;
    }
    return false;
}

void BinarySearchList::eat(BinarySearchList &other)
{
    if (big_array_)
        free(big_array_);
    big_array_ = other.big_array_;
    other.big_array_ = NULL;
    big_array_size_ = other.big_array_size_;
    big_array_alloc_size_ = other.big_array_alloc_size_;

    delete indices_;
    indices_ = other.indices_;
    other.indices_ = NULL;

}

}
