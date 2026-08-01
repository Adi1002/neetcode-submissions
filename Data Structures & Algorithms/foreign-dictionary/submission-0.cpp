class Solution {
public:
    string foreignDictionary(vector<string>& words) {
        vector<bool> present(26, false);
        for(string &str: words){
            for(char c: str){
                present[c - 'a'] = true;
            }
        }
        vector<unordered_set<int>> graph(26);
        vector<int> indegree(26);
        for(int i=0; i<words.size()-1; i++){
            string &a = words[i];
            string &b = words[i+1];
            int len = min(a.length(), b.length());
            bool found = false;
            for(int j=0; j<len; j++){
                if(a[j] != b[j]){
                    int u = a[j] - 'a';
                    int v = b[j] - 'a';
                    if(graph[u].insert(v).second){
                        indegree[v]++;
                    }
                    found = true;
                    break;
                }
            }
            if(!found && a.length()>b.length()) return "";
        }
        queue<int> q;
        for(int i=0; i<26; i++){
            if(present[i] && indegree[i]==0) q.push(i);
        }
        string result;
        while(!q.empty()){
            int node = q.front();
            q.pop();
            result += (node + 'a');
            for(int adj: graph[node]){
                indegree[adj]--;
                if(indegree[adj] == 0) q.push(adj);
            }
        }
        int total = 0;
        for(bool exist: present){
            if(exist) total++;
        }
        if(result.length() == total) return result;

        return "";
    }
};
