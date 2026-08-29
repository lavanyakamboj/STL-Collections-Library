#include<iostream>
#include<string>
using namespace std;

class trieNode {
public:
    char data;                    // data in each node: a, b, c...
    trieNode* children[26];       // each node can have 26 children
    bool isTerminal;              // true if a word ends here

    trieNode(char ch) {
        data = ch;

        for(int i = 0; i < 26; i++) {
            children[i] = nullptr;
        }

        isTerminal = false;
    }
};


class trie {
public:
    trieNode* root;

    trie() {
        root = new trieNode('\0');
    }


    // INSERT
    void insert(trieNode* root, string word) {

        // word finished
        if(word.length() == 0) {
            root->isTerminal = true;
            return;
        }

        // assigning index to character
        int index = word[0] - 'a';

        trieNode* child;

        // if child is already present
        if(root->children[index] != nullptr) {
            child = root->children[index];
        }

        // if child is not present, create it
        else {
            child = new trieNode(word[0]);
            root->children[index] = child;
        }

        // move to child and process remaining word
        insert(child, word.substr(1));
    }


    // SEARCH
    bool search(trieNode* root, string word) {

        // word finished
        if(word.length() == 0) {
            return root->isTerminal;
        }

        // get index of current character
        int index = word[0] - 'a';

        // character not present
        if(root->children[index] == nullptr) {
            return false;
        }

        // move to child
        return search(root->children[index], word.substr(1));
    }


    // STARTS WITH
    bool startsWith(trieNode* root, string prefix) {

        // prefix finished
        if(prefix.length() == 0) {
            return true;
        }

        // get index
        int index = prefix[0] - 'a';

        // character not present
        if(root->children[index] == nullptr) {
            return false;
        }

        // move to child
        return startsWith(root->children[index], prefix.substr(1));
    }
};


int main() {

    trie* t = new trie();

    t->insert(t->root, "cat");
    t->insert(t->root, "car");
    t->insert(t->root, "dog");

    cout << t->search(t->root, "cat") << endl;
    cout << t->search(t->root, "cap") << endl;

    cout << t->startsWith(t->root, "ca") << endl;
    cout << t->startsWith(t->root, "do") << endl;
    cout << t->startsWith(t->root, "xy") << endl;

    return 0;
}