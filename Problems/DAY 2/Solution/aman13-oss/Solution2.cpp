#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

/*
Approach:
Sort the friends' positions and binary search the maximum
minimum distance d.

For each friend, the forbidden range is:
[a[i] - d + 1, a[i] + d - 1].

Merge the forbidden ranges and count valid positions.
If at least k valid positions exist, d is possible.

After binary search, print any k valid positions.

Time Complexity: O(n log n + n log(x + 1) + k)
Space Complexity: O(n)
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, k;
        long long x;
        cin >> n >> k >> x;

        vector<long long> a(n);

        for (int i = 0; i < n; i++) {
            cin >> a[i];
        }

        sort(a.begin(), a.end());

        auto possible = [&](long long d) {
            long long pos = 0;
            long long count = 0;

            for (int i = 0; i < n; i++) {
                long long L = max(0LL, a[i] - d + 1);
                long long R = min(x, a[i] + d - 1);

                if (L > pos) {
                    count += L - pos;
                }

                pos = max(pos, R + 1);

                if (pos > x || count >= k) {
                    return count >= k;
                }
            }

            count += max(0LL, x - pos + 1);

            return count >= k;
        };

        long long low = 0, high = x;

        while (low < high) {
            long long mid = low + (high - low + 1) / 2;

            if (possible(mid)) {
                low = mid;
            } else {
                high = mid - 1;
            }
        }

        long long d = low;
        long long pos = 0;
        int remaining = k;

        for (int i = 0; i < n && remaining > 0; i++) {
            long long L = max(0LL, a[i] - d + 1);
            long long R = min(x, a[i] + d - 1);

            while (pos < L && remaining > 0) {
                cout << pos << " ";
                pos++;
                remaining--;
            }

            pos = max(pos, R + 1);
        }

        while (pos <= x && remaining > 0) {
            cout << pos << " ";
            pos++;
            remaining--;
        }

        cout << "\n";
    }

    return 0;
}
