struct Seg
{
    int n;
    vector<i64> tree;

    Seg(vector<int> const& v)
    {
        n = v.size();
        tree.resize(2*n-1);
        build(0, 0, n, v);
    }

    #define L (i+1)
    #define R (i + ((r-l)&~1))
    #define M ((l+r)>>1)

    void build(int i, int l, int r, vector<int> const& v)
    {
        if(l+1 == r)
        {
            tree[i] = v[l];
            return;
        }

        build(L, l, M, v), build(R, M, r, v);
        tree[i] = tree[L] + tree[R];
    }

    void upd(int i, int l, int r, int j, int v)
    {
        if(l+1 == r)
        {
            tree[i] = v;
            return;
        }
        if(j < M)
            upd(L, l, M, j, v);
        else
            upd(R, M, r, j, v);

        tree[i] = tree[L] + tree[R];
    }

    i64 ask(int i, int l, int r, int lo, int hi) const 
    {
        if(hi <= l || r <= lo) return 0;
        if(lo <= l && r <= hi) return tree[i];
        return ask(L, l, M, lo, hi) + ask(R, M, r, lo, hi);
    }

    #undef L 
    #undef R 
    #undef M 

    void upd(int j, int v)
    {
        upd(0, 0, n, j, v);
    }

    i64 ask(int lo, int hi)
    {
        return ask(0, 0, n, lo, hi);
    }
};