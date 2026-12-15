#include <iostream>
#include <vector>
using namespace std;

/*
Approach:
Binary search on the answer.

For each mid, classify every pair:
2 = both values >= mid
1 = exactly one value >= mid
0 = both values < mid

Ignore state 1 and count:
cnt2 = number of state 2
cnt0 = number of consecutive zero groups

mid is possible if cnt2 > cnt0.

Time Complexity: O(n log n)
Space Complexity: O(n)
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        vector<int> a(n), b(n);

        for (int i = 0; i < n; i++) {
            cin >> a[i];
        }

        for (int i = 0; i < n; i++) {
            cin >> b[i];
        }

        auto check = [&](int mid) {
            int cnt2 = 0;
            int cnt0 = 0;
            bool inZero = false;

            for (int i = 0; i < n; i++) {
                int state = (a[i] >= mid) + (b[i] >= mid);

                if (state == 2) {
                    cnt2++;
                    inZero = false;
                }
                else if (state == 0) {
                    if (!inZero) {
                        cnt0++;
                    }
                    inZero = true;
                }
            }

            return cnt2 > cnt0;
        };

        int low = 1, high = 2 * n;
        int ans = 0;

        while (low <= high) {
            int mid = low + (high - low) / 2;

            if (check(mid)) {
                ans = mid;
                low = mid + 1;
            }
            else {
                high = mid - 1;
            }
        }

        cout << ans << '\n';
    }

    return 0;
}
