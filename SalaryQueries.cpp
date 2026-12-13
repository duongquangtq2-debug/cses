#include <bits/stdc++.h>
using namespace std;

vector<int> salary;
vector<int> ax;
vector<int> bit(400005, 0);
vector<tuple<bool, int, int>> querie;

void update(int k, int value)
{
    for (int i = k; i < 400005; i += i & (-i))
    {
        bit[i] += value;
    }
}

int sum(int r)
{
    int sum = 0;
    for (int i = r; i > 0; i -= i & (-i))
    {
        sum += bit[i];
    }
    return sum;
}

int query(int l, int r)
{
    return sum(r) - sum(l - 1);
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        salary.push_back(x);
        ax.push_back(salary[i]);
    }

    for (int i = 0; i < q; i++)
    {
        char x;
        int a, b;
        cin >> x >> a >> b;
        if (x == '?')
        {
            querie.push_back({1, a, b});
        }
        else
        {
            querie.push_back({0, a, b});
            ax.push_back(b);
        }
    }

    sort(ax.begin(), ax.end());
    ax.erase(unique(ax.begin(), ax.end()), ax.end());
    for (int i = 0; i < n; i++)
    {
        int it = lower_bound(ax.begin(), ax.end(), salary[i]) - ax.begin() + 1;
        update(it, 1);
    }

    for (int i = 0; i < q; i++)
    {
        auto [x, a, b] = querie[i];
        if (x == 0)
        {
            a--;
            int it = lower_bound(ax.begin(), ax.end(), salary[a]) - ax.begin() + 1;
            update(it, -1);

            salary[a] = b;
            it = lower_bound(ax.begin(), ax.end(), salary[a]) - ax.begin() + 1;
            update(it, 1);
        }
        else
        {
            auto it1 = lower_bound(ax.begin(), ax.end(), a) - ax.begin() + 1;
            auto it2 = upper_bound(ax.begin(), ax.end(), b) - ax.begin();
            cout << query(it1, it2) << " ";
        }
    }

    return 0;
}