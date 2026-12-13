#include <climits>
#include <iostream>
#include <queue>
#include <unordered_set>
#include <vector>
using namespace std;

/**
 * https://leetcode.com/problems/word-ladder/
 * TC = O(wordLength * 26 * Words)
 * SC = O(Words)
 */
class Solution {
   public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        int n = wordList.size();

        unordered_set<string> words(wordList.begin(),
                                    wordList.end());  // for optimzed retrieval of word

        queue<pair<string, int>> q;  // pair < word, cost>

        q.push({beginWord, 1});
        words.erase(beginWord);  // as beginWord can present in Dictionary also

        while (q.size()) {  // starting BFS, choosing next word, having only one different char

            string node = q.front().first;
            int cost = q.front().second;
            q.pop();

            if (node == endWord) {  // if current node is the target node
                return cost;
            }

            int len = node.size();
            string helper = node;

            for (int i = 0; i < len; i++) {
                helper = node;
                for (char ch = 'a'; ch <= 'z';
                     ch++) {  // change the ith char of word to (j = 0 => 'a') char

                    helper[i] = ch;

                    if (words.count(helper)) {  // if tranformed word is in Dictionary remove it and
                                                // insert in queue with cost
                        q.push({helper, cost + 1});
                        words.erase(helper);
                    }
                }
            }
        }

        return 0;  // if target in not found or unreachable
    }
};
class Solution {
   public:
    void addEdge(vector<vector<int>>& graph, int src, int dest) {  // adding edge in graph
        graph[src].push_back(dest);

        graph[dest].push_back(src);
    }

    bool oneDiff(string& a, string& b) {
        int i = 0;

        int n = a.size();
        int count = 0;

        while (i < n) {  // checking if diff in strings is only of one char
            if (a[i] != b[i]) {
                count++;
                if (count == 2) {
                    return 0;
                }
            }
            i++;
        }

        return true;
    }
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        int n = wordList.size();

        int nodes = n + 1;

        vector<vector<int>> graph(nodes);

        for (int i = 0; i < n; i++) {
            if (oneDiff(beginWord, wordList[i])) {
                addEdge(graph, 0, i + 1);
            }
        }

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (oneDiff(wordList[i], wordList[j])) {
                    addEdge(graph, i + 1, j + 1);
                }
            }
        }

        queue<int> q;
        q.push(0);
        vector<bool> visited(nodes, 0);
        visited[0] = 1;
        vector<int> minCost(nodes, INT_MAX);

        minCost[0] = 1;

        while (q.size()) {  // Finding the min cost using the BFS
            int node = q.front();
            q.pop();

            for (auto adj : graph[node]) {
                if (!visited[adj]) {
                    visited[adj] = 1;
                    q.push(adj);
                    minCost[adj] = 1 + minCost[node];
                }
            }
        }

        int index = -1;

        for (int i = 0; i < n; i++) {
            if (wordList[i] == endWord) {
                index = i;
                break;
            }
        }

        return (index == -1 || minCost[index + 1] == INT_MAX) ? 0 : minCost[index + 1];
    }
};