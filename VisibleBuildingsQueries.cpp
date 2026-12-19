#include <iostream>
#include <vector>
#include <stack>
using namespace std;
const int maxn = 100005;
stack<pair<int, int>> st;
int Next[maxn];
int up[maxn][17];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    Next[n + 1] = n + 1;
    for (int i = 1; i <= n; i++)
    {
        int x;
        cin >> x;

        Next[i] = n + 1;
        while (!st.empty() && st.top().second < x)
        {
            Next[st.top().first] = i;
            st.pop();
        }
        st.push({i, x});
    }

    for (int i = 1; i <= n + 1; i++)
    {
        up[i][0] = Next[i];
    }

    for (int i = 1; i < 17; i++)
    {
        for (int j = 1; j <= n + 1; j++)
        {
            up[j][i] = up[up[j][i - 1]][i - 1];
        }
    }

    while (q--)
    {
        int a, b;
        cin >> a >> b;
        int ans = 0;
        for (int k = 16; k >= 0; k--)
        {
            if (up[a][k] <= b)
            {
                a = up[a][k];
                ans += (1 << k);
            }
        }
        cout << ans + 1 << "\n";
    }

    return 0;
}