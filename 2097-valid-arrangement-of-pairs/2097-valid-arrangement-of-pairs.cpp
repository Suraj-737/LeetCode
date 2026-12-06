class Solution {
public:
    unordered_map<int, vector<int>> adj;
    unordered_map<int, int> deg;
    vector<vector<int>> ans;

    void dfs(int u) {
        while(!adj[u].empty()) {
            int v = adj[u].back();
            adj[u].pop_back();

            dfs(v);
            ans.push_back({u, v});
        }
    }

    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        for(auto &p : pairs) {
            int u = p[0], v = p[1];

            adj[u].push_back(v);
            deg[u]++;
            deg[v]--;
        }

        int start = pairs[0][0];

        for(auto &it : deg) {
            if(it.second == 1) {
                start = it.first;
                break;
            }
        }

        dfs(start);

        reverse(ans.begin(), ans.end());

        return ans;
    }
};