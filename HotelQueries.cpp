#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
vector<int> tree(2 * N, 0);

void update(int node, int value)
{
    node += N;
    tree[node] += value;
    for (; node > 0; node /= 2)
    {
        tree[node / 2] = max(tree[node], tree[node ^ 1]);
    }
}

int query(int l, int r)
{
    int res = -1e9;
    l += N;
    r += N;
    while (l <= r)
    {
        if (l % 2 == 1)
        {
            res = max(res, tree[l]);
            l++;
        }
        if (r % 2 == 0)
        {
            res = max(res, tree[r]);
            r--;
        }
        l /= 2;
        r /= 2;
    }
    return res;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        update(i, x);
    }

    for (int i = 0; i < m; i++)
    {
        int x;
        cin >> x;
        int ans = n - 1;
        if (query(0, n - 1) < x)
        {
            cout << 0 << " ";
            continue;
        }
        for (int i = 1 << 17; i > 0; i /= 2)
        {
            if (ans - i < 0)
                continue;
            if (query(0, ans - i) >= x)
            {
                ans -= i;
            }
        }
        update(ans, -x);
        cout << ans + 1 << " ";
    }

    return 0;
}