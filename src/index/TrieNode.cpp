#include "../../include/index/TrieNode.hpp"

TrieNode::TrieNode(std::string txt) {
    text = txt;
    postings = nullptr;
    isEndOfWord = false;
}

TrieNode::~TrieNode() {
    for (auto const& pair : children) {
        delete pair.second;
    }
    if (postings) delete postings;
}