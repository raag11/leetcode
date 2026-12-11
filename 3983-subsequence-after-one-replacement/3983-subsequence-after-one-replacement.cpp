#include <string>
#include <vector>
using namespace std;
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        if (n > m)
            return false;
        vector<int> pref(n, m);
        int idx = 0;
        for (int i = 0; i < n; ++i) {
            pref[i] = idx;
            while (idx < m && t[idx] != s[i]) {
                ++idx;
            }
            if (idx == m) {
                for (int k = i + 1; k < n; ++k)
                    pref[k] = m;
                break;
            }
            ++idx;
        }
        if (idx <= m && pref[n - 1] < m)
            return true;
        vector<int> suff(n, -1);
        idx = m - 1;
        for (int i = n - 1; i >= 0; --i) {
            suff[i] = idx;
            while (idx >= 0 && t[idx] != s[i]) {
                --idx;
            }
            if (idx < 0) {
                for (int k = i - 1; k >= 0; --k)
                    suff[k] = -1;
                break;
            }
            --idx;
        }
        for (int i = 0; i < n; ++i) {
            int leftEnd = (i == 0) ? -1 : pref[i] - 1;
            int rightStart = (i == n - 1) ? m : suff[i] + 1;
            if (leftEnd < m && rightStart >= 0 && rightStart - leftEnd >= 2) {
                return true;
            }
        }
        return false;
    }
};