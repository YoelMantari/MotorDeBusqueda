#ifndef INDEXSTRATEGY_HPP
#define INDEXSTRATEGY_HPP

#include <string>
#include "../core/InvertedList.hpp"

class IndexStrategy {
public:
    virtual ~IndexStrategy() = default;
    virtual void insert(const std::string& term, int docId) = 0;
    virtual InvertedList* getPostings(const std::string& term) = 0;
    virtual size_t getVocabularySize() const = 0;
    virtual void clear() = 0;
    virtual long long getMemoryUsage() const = 0;
};

#endif
