class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        
        if (find(wordList.begin(), wordList.end(), endWord) == wordList.end()) return 0;
        
        unordered_map<string, vector<string>> hashmap;

        for (const string& s: wordList) {
            for (int i=0; i<s.length(); i++) {
                string tmp = s;
                tmp[i] = '*';
                hashmap[tmp].push_back(s);
            }
        }


        unordered_set<string> visited;
        queue<pair<int,string>> bfs_queue;
        bfs_queue.push({1, beginWord});
        visited.insert(beginWord);

        int final_cost = INT_MAX;
        while (!bfs_queue.empty()) {
            auto [ cost, curr ] = bfs_queue.front();
            bfs_queue.pop();
            if (curr == endWord) {
                final_cost = cost;
                break;
            }
            for (int i=0; i<curr.length(); i++) {
                string tmp = curr;
                tmp[i] = '*';
                for (const string& s: hashmap[tmp]) {
                    if (!visited.contains(s)) {
                        bfs_queue.push({cost+1, s});
                        visited.insert(s);
                    }
                }
                hashmap[tmp] = {};
            }
        }

        return final_cost != INT_MAX ? final_cost : 0;
    }
};
