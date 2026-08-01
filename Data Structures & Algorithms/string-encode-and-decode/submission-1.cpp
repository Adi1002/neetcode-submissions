class Solution {
public:

    string encode(vector<string>& strs) {
        string ans;
        for(int i=0; i<strs.size(); i++){
            ans += to_string(strs[i].length());
            ans += '#';
            ans += strs[i];
        }
        return ans;
    }

    vector<string> decode(string s) {
        vector<string> ans;
        int i=0;
        while(i<s.length()){
            int pos = s.find('#', i);
            int len = stoi(s.substr(i, pos - i));
            i = pos + 1;
            string temp = s.substr(i, len);
            ans.push_back(temp);
            i += len;
        }
        return ans;
    }
};
