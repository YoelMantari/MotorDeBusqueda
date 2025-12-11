#include "../../include/index/HashStrategy.hpp"

void HashStrategy::insert(const std::string& term, int docId) {
    InvertedList& list = index[term];
    if (!list.empty() && list.back().docId == docId) {
        list.back().freq++;
    } else {
        list.push_back({docId, 1});
    }
}

InvertedList* HashStrategy::getPostings(const std::string& term) {
    if (index.find(term) != index.end()) {
        return &index[term];
    }
    return nullptr;
}

size_t HashStrategy::getVocabularySize() const {
    return index.size();
}

void HashStrategy::clear() {
    index.clear();
}

long long HashStrategy::getMemoryUsage() const {
    long long totalMemory = 0;
    totalMemory += index.bucket_count() * 8;
    for (const auto& pair : index) {
        totalMemory += sizeof(std::string) + pair.first.capacity();
        totalMemory += 16; 
    }
    return totalMemory;
}
