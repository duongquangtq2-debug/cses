#include <bits/stdc++.h>
using namespace std;

#define maxn 200005
int bit[maxn] = {0};
int a[maxn];
vector<int> nen;
vector<pair<int, int>> truyvan_ab[maxn];
vector<pair<int, int>> khoang_cd(maxn);
int ans[maxn] = {0};

void update(int k)
{
    for (int i = k; i < maxn; i += i & (-i))
    {
        bit[i]++;
    }
}

int query(int k)
{
    int total = 0;
    for (int i = k; i > 0; i -= i & (-i))
    {
        total += bit[i];
    }
    return total;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (fopen("input.inp", "r"))
    {
        freopen("input.inp", "r", stdin);
        freopen("output.out", "w", stdout);
    }

    int n, q;
    cin >> n >> q;
    nen.resize(n + 1);
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
        nen[i] = a[i];
    }
    sort(nen.begin() + 1, nen.end());
    nen.erase(unique(nen.begin() + 1, nen.end()), nen.end());

    for (int i = 1; i <= q; i++)
    {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        truyvan_ab[a - 1].push_back({i, -1});
        truyvan_ab[b].push_back({i, 1});
        khoang_cd[i] = {c, d};
    }
    for (int i = 1; i <= n; i++)
    {
        int xi = lower_bound(nen.begin() + 1, nen.end(), a[i]) - nen.begin();
        update(xi);
        for (auto [id, k] : truyvan_ab[i])
        {
            auto [c, d] = khoang_cd[id];
            int ci = lower_bound(nen.begin() + 1, nen.end(), c) - nen.begin() - 1;
            int di = upper_bound(nen.begin() + 1, nen.end(), d) - nen.begin() - 1;
            ans[id] += k * (query(di) - query(ci));
        }
    }

    for (int i = 1; i <= q; i++)
    {
        cout << ans[i] << "\n";
    }

    return 0;
}