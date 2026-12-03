class Solution {
public:
    vector<int> topo(vector<vector<int>>& adj, vector<int>& indegree) {
        queue<int> q;
        vector<int> ans;

        for(int i = 0; i < indegree.size(); i++) {
            if(indegree[i] == 0)
                q.push(i);
        }

        while(!q.empty()) {
            int u = q.front();
            q.pop();

            ans.push_back(u);

            for(int v : adj[u]) {
                indegree[v]--;

                if(indegree[v] == 0)
                    q.push(v);
            }
        }

        if(ans.size() != indegree.size())
            return {};

        return ans;
    }

    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        for(int i = 0; i < n; i++) {
            if(group[i] == -1)
                group[i] = m++;
        }

        vector<vector<int>> groupAdj(m), itemAdj(n);
        vector<int> groupIn(m, 0), itemIn(n, 0);

        for(int i = 0; i < n; i++) {
            for(int j : beforeItems[i]) {
                itemAdj[j].push_back(i);
                itemIn[i]++;

                if(group[j] != group[i]) {
                    groupAdj[group[j]].push_back(group[i]);
                    groupIn[group[i]]++;
                }
            }
        }

        vector<int> groupOrder = topo(groupAdj, groupIn);
        vector<int> itemOrder = topo(itemAdj, itemIn);

        if(groupOrder.empty() || itemOrder.empty())
            return {};

        vector<vector<int>> items(m);

        for(int i : itemOrder)
            items[group[i]].push_back(i);

        vector<int> ans;

        for(int g : groupOrder) {
            for(int x : items[g])
                ans.push_back(x);
        }

        return ans;
    }
};