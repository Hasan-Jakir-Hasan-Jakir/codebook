struct Lazy
{
    int n;
    vector<array<i64, 2>> tree;

    Lazy(vector<int> const& v)
    // v is non-empty
    {
        n = v.size();
        tree.assign(2*n-1, {0, 0});
        build(0, 0, n, v);
    }

    #define L (i+1)
    #define R (i + ((r-l)&~1))
    #define M ((l+r)>>1)

    void build(int i, int l, int r, vector<int> const& v)
    {
        if(l+1 == r)
        {
            tree[i] = {v[l], 0};
            return;
        }

        build(L, l, M, v), build(R, M, r, v);
        tree[i][0] = tree[L][0] + tree[R][0];
    }

    void push(int i, int l, int r)
    {
        tree[L][0] += (M-l)*tree[i][1];
        tree[R][0] += (r-M)*tree[i][1];
        
        tree[L][1] += tree[i][1];
        tree[R][1] += tree[i][1];

        tree[i][1] = 0;
    }

    void upd(int i, int l, int r, int lo, int hi, int v)
    {
        if(hi <= l || r <= lo) return;
        if(lo <= l && r <= hi)
        {
            tree[i][0] += i64(r-l)*v;
            tree[i][1] += v;
            return;
        }

        if(tree[i][1]) push(i, l, r);
        upd(L, l, M, lo, hi, v);
        upd(R, M, r, lo, hi, v);
        tree[i][0] = tree[L][0] + tree[R][0];
    }

    i64 ask(int i, int l, int r, int lo, int hi)
    {
        if(hi <= l || r <= lo) return 0;
        if(lo <= l && r <= hi) return tree[i][0];
        if(tree[i][1]) push(i, l, r);
        return ask(L, l, M, lo, hi) + ask(R, M, r, lo, hi);
    }

    #undef L 
    #undef R 
    #undef M 

    void upd(int lo, int hi, int v)
    {
        upd(0, 0, n, lo, hi, v);
    }

    i64 ask(int lo, int hi)
    {
        return ask(0, 0, n, lo, hi);
    }
};