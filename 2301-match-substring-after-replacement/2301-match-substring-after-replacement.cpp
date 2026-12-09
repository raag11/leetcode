 class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool canMap[128][128] = {false};
        for (int c = 0; c < 128; ++c) {
            canMap[c][c] = true;
        }
        for (const auto& m : mappings) {
            canMap[static_cast<unsigned char>(m[0])][static_cast<unsigned char>(m[1])] = true;
        }

        int n = static_cast<int>(s.size());
        int m = static_cast<int>(sub.size());

        for (int i = 0; i <= n - m; ++i) {
            bool ok = true;
            for (int j = 0; j < m; ++j) {
                if (!canMap[static_cast<unsigned char>(sub[j])][static_cast<unsigned char>(s[i + j])]) {
                    ok = false;
                    break;
                }
            }
            if (ok) return true;
        }

        return false;
    }
};