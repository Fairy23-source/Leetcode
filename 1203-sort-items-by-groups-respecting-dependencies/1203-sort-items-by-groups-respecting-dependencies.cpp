class Solution {
public:
    vector<int> topo(vector<vector<int>>& adj, vector<int>& indegree, vector<int> nodes) {
        queue<int> q;

        for (int x : nodes) {
            if (indegree[x] == 0)
                q.push(x);
        }

        vector<int> ans;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            ans.push_back(u);

            for (int v : adj[u]) {
                if (--indegree[v] == 0)
                    q.push(v);
            }
        }

        if (ans.size() != nodes.size())
            return {};

        return ans;
    }

    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = m++;
        }

        vector<vector<int>> groupAdj(m), itemAdj(n);
        vector<int> groupIndegree(m, 0), itemIndegree(n, 0);

        vector<vector<int>> groups(m);

        for (int i = 0; i < n; i++)
            groups[group[i]].push_back(i);

        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {
                if (group[prev] == group[i]) {
                    itemAdj[prev].push_back(i);
                    itemIndegree[i]++;
                } else {
                    groupAdj[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        vector<int> allGroups(m);
        iota(allGroups.begin(), allGroups.end(), 0);

        vector<int> sortedGroups = topo(groupAdj, groupIndegree, allGroups);

        if (sortedGroups.empty())
            return {};

        vector<int> ans;

        for (int g : sortedGroups) {
            vector<int> sortedItems = topo(itemAdj, itemIndegree, groups[g]);

            if (sortedItems.size() != groups[g].size())
                return {};

            for (int x : sortedItems)
                ans.push_back(x);
        }

        return ans;
    }
};