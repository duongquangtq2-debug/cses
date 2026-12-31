#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int maxn = 1 << 18;

int n, m;
int a[maxn];
typedef struct
{
    ll sum;
    ll lmax;
    ll rmax;
    ll ans;
} SegmentData;
SegmentData tree[2 * maxn];

void build()
{
    for (int i = 0; i < n; i++)
    {
        tree[maxn + i].sum = (ll)a[i];
        tree[maxn + i].lmax = (ll)max(0, a[i]);
        tree[maxn + i].rmax = (ll)max(0, a[i]);
        tree[maxn + i].ans = (ll)max(0, a[i]);
    }
    for (int i = maxn - 1; i > 0; i--)
    {
        tree[i].sum = tree[2 * i].sum + tree[2 * i + 1].sum;
        tree[i].lmax = max(tree[2 * i].lmax, tree[2 * i].sum + tree[2 * i + 1].lmax);
        tree[i].rmax = max(tree[2 * i + 1].rmax, tree[2 * i + 1].sum + tree[2 * i].rmax);
        tree[i].ans = max(max(tree[2 * i].ans, tree[2 * i + 1].ans), tree[2 * i].rmax + tree[2 * i + 1].lmax);
    }
}
void update(int k, int u)
{
    a[k] = u;
    tree[k + maxn].sum = (ll)a[k];
    tree[k + maxn].lmax = (ll)max(0, a[k]);
    tree[k + maxn].rmax = (ll)max(0, a[k]);
    tree[k + maxn].ans = (ll)max(0, a[k]);

    for (int i = (k + maxn) / 2; i > 0; i /= 2)
    {
        tree[i].sum = tree[2 * i].sum + tree[2 * i + 1].sum;
        tree[i].lmax = max(tree[2 * i].lmax, tree[2 * i].sum + tree[2 * i + 1].lmax);
        tree[i].rmax = max(tree[2 * i + 1].rmax, tree[2 * i + 1].sum + tree[2 * i].rmax);
        tree[i].ans = max(max(tree[2 * i].ans, tree[2 * i + 1].ans), tree[2 * i].rmax + tree[2 * i + 1].lmax);
    }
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

    cin >> n >> m;
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }
    build();
    for (int i = 0; i < m; i++)
    {
        int k, u;
        cin >> k >> u;
        update(k - 1, u);
        cout << tree[1].ans << "\n";
    }

    return 0;
}