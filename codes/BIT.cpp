struct BIT 
{
    int n;
    vector<i64> tree;

    BIT(vector<int> const& v)
    {
        n = v.size() + 1;
        tree.assign(n, 0);

        for(int i = 1; i < n; ++i)
        {
            tree[i] += v[i-1];
            if(i + (i&-i) < n)
                tree[i + (i&-i)] += tree[i];
        }
    }

    void upd(int i, int v)
    {
        for(++i; i < n; i += i&-i)
            tree[i] += v;
    }

    i64 ask(int i) const
    {
        i64 ans = 0;
        for(; i > 0; i &= i-1)
            ans += tree[i];
        return ans;
    }

    i64 ask(int lo, int hi) const 
    {
        return ask(hi) - ask(lo);
    }
};