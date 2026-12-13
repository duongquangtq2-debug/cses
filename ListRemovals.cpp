#include <bits/stdc++.h>
using namespace std;
int n;
vector<int> bit(2e5 + 5, 0);
vector<int> arr(2e5 + 5);

void build()
{
    for (int i = 1; i <= n; i++)
    {
        bit[i] += 1;
        int parent = i + ((-i) & i);
        if (parent <= n)
            bit[parent] += bit[i];
    }
}

void update(int node)
{
    for (int i = node; i <= n; i += i & (-i))
    {
        bit[i]--;
    }
}

int find_k(int k)
{
    int ans = 0;
    for (int i = 1 << 17; i > 0; i /= 2)
    {
        if (ans + i <= n && bit[ans + i] < k)
        {
            ans += i;
            k -= bit[ans];
        }
    }
    return ans + 1;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for (int i = 1; i <= n; i++)
    {
        cin >> arr[i];
    }
    build();
    for (int i = 1; i <= n; i++)
    {
        int x;
        cin >> x;
        int stt = find_k(x);
        update(stt);
        cout << arr[stt] << " ";
    }

    return 0;
}