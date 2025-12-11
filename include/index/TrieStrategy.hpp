#ifndef TRIESTRATEGY_HPP
#define TRIESTRATEGY_HPP

#include "IndexStrategy.hpp"
#include "TrieNode.hpp"

class TrieStrategy : public IndexStrategy {
private:
    TrieNode* root;
    size_t vocabSize;
    long long memoryTracker;

public:
    TrieStrategy();
    ~TrieStrategy();
    void insert(const std::string& term, int docId) override;
    InvertedList* getPostings(const std::string& term) override;
    size_t getVocabularySize() const override;
    void clear() override;
    long long getMemoryUsage() const override;
};

#endif
