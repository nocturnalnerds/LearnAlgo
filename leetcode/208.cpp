#include <cassert>
#include <iostream>

class Trie {
public:
    bool isEnd;
    Trie *nextWord[26];
    Trie() {
        isEnd = false;
        for(int i=0;i<26;i++) nextWord[i] = nullptr;
    }
    
    void insert(std::string word) {
        Trie *curr = this;
        for(const auto &w : word){
            int idx = w - 'a';
            if (!curr->nextWord[idx]) curr->nextWord[idx] = new Trie();
            curr = curr->nextWord[idx];
        }
        curr->isEnd = true;
    }
    
    bool search(std::string word) {
        Trie *curr = this;
        for(const auto &w : word){
            int idx = w - 'a';
            if(!curr->nextWord[idx]) return false;
            else curr = curr->nextWord[idx];
        }
        return curr->isEnd;
    }
    
    bool startsWith(std::string prefix) {
        Trie *curr = this;
        for(const auto &w : prefix){
            int idx = w - 'a';
            if(!curr->nextWord[idx]) return false;
            else curr = curr->nextWord[idx];
        }
        return true;
    }
};


int main() {
    Trie trie;

    trie.insert("apple");
    assert(trie.search("apple") == true);
    assert(trie.search("app") == false);

    assert(trie.startsWith("app") == true);
    assert(trie.startsWith("appl") == true);
    assert(trie.startsWith("apple") == true);
    assert(trie.startsWith("apples") == false);

    trie.insert("app");
    assert(trie.search("app") == true);

    assert(trie.search("banana") == false);
    assert(trie.startsWith("ban") == false);

    trie.insert("banana");
    assert(trie.search("banana") == true);
    assert(trie.startsWith("ban") == true);

    assert(trie.search("") == false);
    assert(trie.startsWith("") == true);

    std::cout << "All test cases passed!\n";
    return 0;
}