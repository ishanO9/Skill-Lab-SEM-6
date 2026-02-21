#include <bits/stdc++.h>
using namespace std;

struct TrieNode {
    TrieNode* children[26];
    vector<pair<int, string>> top5; // (frequency, word)

    TrieNode() {
        memset(children, 0, sizeof(children));
    }
};

class Trie {
private:
    TrieNode* root;

    void updateTop5(vector<pair<int,string>>& v,
                    const pair<int,string>& entry) {

        bool found = false;

        // Update frequency if word already exists
        for (auto& p : v) {
            if (p.second == entry.second) {
                p.first = entry.first;
                found = true;
                break;
            }
        }

        // Insert new word if not found
        if (!found) {
            v.push_back(entry);
        }

        // Sort by frequency descending
        sort(v.begin(), v.end(),
             [](const auto& a, const auto& b) {
                 return a.first > b.first;
             });

        // Keep only top 5
        if (v.size() > 5)
            v.pop_back();
    }

public:
    Trie() {
        root = new TrieNode();
    }

    void insert(const string& word, int freq) {
        TrieNode* node = root;

        for (char c : word) {
            int idx = c - 'a';
            if (!node->children[idx])
                node->children[idx] = new TrieNode();

            node = node->children[idx];
            updateTop5(node->top5, {freq, word});
        }
    }

    vector<string> autocomplete(const string& prefix) {
        TrieNode* node = root;

        for (char c : prefix) {
            int idx = c - 'a';
            if (!node->children[idx])
                return {};
            node = node->children[idx];
        }

        vector<string> result;
        for (auto& p : node->top5)
            result.push_back(p.second);

        return result;
    }
};

/// -------- Synthetic Data Generation --------

string randomWord(int len) {
    string s;
    for (int i = 0; i < len; i++)
        s += char('a' + rand() % 26);
    return s;
}

int main() {
    srand(time(0));

    Trie trie;

    const int DATASET_SIZE = 100; // increase to 1,000,000 if needed
    unordered_map<string,int> frequency;

    // Generate synthetic data
    for (int i = 0; i < DATASET_SIZE; i++) {
        string word = randomWord(3 + rand() % 6);
        cout << word << endl;
        frequency[word]++;
    }

    // Insert into Trie
    for (auto& [word, freq] : frequency)
        trie.insert(word, freq);

    // Test
    vector<string> queries = {"ab", "ca", "de"};

    for (auto& q : queries) {
        auto res = trie.autocomplete(q);
        cout << "Prefix: " << q << " -> ";
        for (auto& w : res) cout << w << " ";
        cout << "\n";
    }

    return 0;
}