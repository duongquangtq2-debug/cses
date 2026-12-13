#include <iostream>

using namespace std;

const int MAXN = 200005;

long long a[MAXN];
long long tree[4 * MAXN], lazy[4 * MAXN];

// Áp dụng lượng cộng 'val' lên nút 'id' quản lý đoạn [l, r]
void apply(int id, int l, int r, long long val)
{
    tree[id] += val * (r - l + 1);
    lazy[id] += val;
}

// Đẩy nợ từ nút 'id' xuống 2 con
void push(int id, int l, int r)
{
    if (lazy[id] == 0)
        return;
    int m = (l + r) / 2;
    apply(id * 2, l, m, lazy[id]);
    apply(id * 2 + 1, m + 1, r, lazy[id]);
    lazy[id] = 0;
}

void build(int id, int l, int r)
{
    if (l == r)
    {
        tree[id] = a[l];
        return;
    }
    int m = (l + r) / 2;
    build(id * 2, l, m);
    build(id * 2 + 1, m + 1, r);
    tree[id] = tree[id * 2] + tree[id * 2 + 1];
}

void update(int id, int l, int r, int u, int v, long long val)
{
    if (v < l || r < u)
        return;
    if (u <= l && r <= v)
    {
        apply(id, l, r, val);
        return;
    }
    push(id, l, r);
    int m = (l + r) / 2;
    update(id * 2, l, m, u, v, val);
    update(id * 2 + 1, m + 1, r, u, v, val);
    tree[id] = tree[id * 2] + tree[id * 2 + 1];
}

long long query(int id, int l, int r, int u, int v)
{
    if (v < l || r < u)
        return 0;
    if (u <= l && r <= v)
        return tree[id];
    push(id, l, r);
    int m = (l + r) / 2;
    return query(id * 2, l, m, u, v) + query(id * 2 + 1, m + 1, r, u, v);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; i++)
        cin >> a[i];

    build(1, 1, n);

    while (q--)
    {
        int type;
        cin >> type;
        if (type == 1)
        {
            int u, v;
            long long val;
            cin >> u >> v >> val;
            update(1, 1, n, u, v, val);
        }
        else
        {
            int u, v;
            cin >> u >> v;
            cout << query(1, 1, n, u, v) << "\n";
        }
    }
    return 0;
}