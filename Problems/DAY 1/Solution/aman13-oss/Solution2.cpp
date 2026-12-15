#include <iostream>
using namespace std;

/*
Approach:
Use mathematical construction to maximize distinct
Manhattan distances.

For n = 2 and n = 3, use special constructions.

For n >= 4:
Print (1,1),
then (1,3) to (1,n-1),
then (2,1),
and finally (n,n).

This construction achieves all distances from
0 to 2*n-2 for n >= 4.

Time Complexity: O(n)
Space Complexity: O(1)
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        if (n == 2) {
            cout << "1 1\n";
            cout << "1 2\n";
        }
        else if (n == 3) {
            cout << "2 1\n";
            cout << "2 3\n";
            cout << "3 1\n";
        }
        else {
            cout << "1 1\n";

            for (int i = 3; i < n; i++) {
                cout << "1 " << i << "\n";
            }

            cout << "2 1\n";
            cout << n << " " << n << "\n";
        }
    }

    return 0;
}
