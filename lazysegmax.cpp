#include <bits/stdc++.h>
using namespace std;

const int maxn = 200005;
long long a[maxn];
int arr[maxn];
long long tree[4 * maxn];
long long lazy[4 * maxn];

void apply(int id, int l, int r, long long val)
{
    tree[id] += val;
    lazy[id] += val;
}

void push(int id, int l, int r)
{
    if (lazy[id] == 0)
        return;
    int mid = (l + r) / 2;
    apply(2 * id, l, mid, lazy[id]);
    apply(2 * id + 1, mid + 1, r, lazy[id]);
    lazy[id] = 0;
}

void build(int id, int l, int r)
{
    if (l == r)
    {
        tree[id] = a[l];
        return;
    }
    int mid = (l + r) / 2;
    build(2 * id, l, mid);
    build(2 * id + 1, mid + 1, r);
    tree[id] = max(tree[2 * id], tree[2 * id + 1]);
}

void update(int id, int l, int r, int u, int v, long long val)
{
    if (r < u || v < l)
    {
        return;
    }
    if (u <= l && r <= v)
    {
        apply(id, l, r, val);
        return;
    }
    push(id, l, r);
    int mid = (l + r) / 2;
    update(2 * id, l, mid, u, v, val);
    update(2 * id + 1, mid + 1, r, u, v, val);
    tree[id] = max(tree[2 * id], tree[2 * id + 1]);
}

long long query(int id, int l, int r, int u, int v)
{
    if (u == 0 && v == 0)
    {
        return 0;
    }
    if (r < u || v < l)
        return LLONG_MIN;
    if (u <= l && r <= v)
        return tree[id];
    push(id, l, r);
    int mid = (l + r) / 2;
    return max(query(2 * id, l, mid, u, v), query(2 * id + 1, mid + 1, r, u, v));
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; i++)
    {
        cin >> arr[i];
        a[i] = arr[i] + a[i - 1];
    }
    build(1, 1, n);
    while (q--)
    {
        int x;
        cin >> x;
        if (x == 1)
        {
            int k, u;
            cin >> k >> u;
            update(1, 1, n, k, n, u - arr[k]);
            arr[k] = u;
        }
        else
        {
            int a, b;
            cin >> a >> b;
            cout << max((long long)0, query(1, 1, n, a, b) - query(1, 1, n, a - 1, a - 1)) << "\n";
        }
    }
    return 0;
}