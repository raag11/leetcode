 class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        vector<vector<int>> itemAdj(n);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupAdj(m);
        vector<int> groupIndegree(m, 0);

        for (int curr = 0; curr < n; ++curr) {
            for (int prev : beforeItems[curr]) {
                itemAdj[prev].push_back(curr);
                itemIndegree[curr]++;

                if (group[prev] != group[curr]) {
                    groupAdj[group[prev]].push_back(group[curr]);
                    groupIndegree[group[curr]]++;
                }
            }
        }

        auto topoSort = [](const vector<vector<int>>& adj, vector<int> indegree, int totalNodes) -> vector<int> {
            queue<int> q;
            for (int i = 0; i < totalNodes; ++i) {
                if (indegree[i] == 0) {
                    q.push(i);
                }
            }

            vector<int> order;
            order.reserve(totalNodes);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                order.push_back(u);

                for (int v : adj[u]) {
                    if (--indegree[v] == 0) {
                        q.push(v);
                    }
                }
            }

            if ((int)order.size() != totalNodes) {
                return {};
            }
            return order;
        };

        vector<int> groupOrder = topoSort(groupAdj, groupIndegree, m);
        if (groupOrder.empty()) {
            return {};
        }

        vector<int> itemOrder = topoSort(itemAdj, itemIndegree, n);
        if (itemOrder.empty()) {
            return {};
        }

        vector<vector<int>> groupedItems(m);
        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        vector<int> ans;
        ans.reserve(n);
        for (int g : groupOrder) {
            for (int item : groupedItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};