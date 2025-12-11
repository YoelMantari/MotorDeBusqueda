#ifndef HASHSTRATEGY_HPP
#define HASHSTRATEGY_HPP

#include "IndexStrategy.hpp"
#include <unordered_map>

class HashStrategy : public IndexStrategy {
private:
    std::unordered_map<std::string, InvertedList> index;

public:
    void insert(const std::string& term, int docId) override;
    InvertedList* getPostings(const std::string& term) override;
    size_t getVocabularySize() const override;
    void clear() override;
    long long getMemoryUsage() const override;
};

#endif