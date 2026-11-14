struct Seg2
{
    int R, C;
    vector<vector<i64>> tree;

    Seg2(vector<vector<int>> const& grid)
    // grid[0][0] exists
    {
        R = grid.size(), C = grid[0].size();
        tree.assign(2*R - 1, vector<i64>(2*C - 1, 0LL));
        build2(0, 0, R, grid);
    }

    #define LC (i+1)
    #define RC (i + ((r-l)&~1))
    #define MD ((l+r)>>1)
    
    void build2(int i, int l, int r, vector<vector<int>> const& grid)
    {
        if(l+1 == r)
        {
            build(i, 0, 0, C, l, grid);
            return;
        }

        build2(LC, l, MD, grid);
        build2(RC, MD, r, grid);
        
        for(int j = 0; j < tree[i].size(); ++j)
            tree[i][j] = tree[LC][j] + tree[RC][j];
    }

    void build(int t, int i, int l, int r, int j, vector<vector<int>> const& grid)
    {
        if(l+1 == r)
        {
            tree[t][i] = grid[j][l];
            return;
        }

        build(t, LC, l, MD, j, grid);
        build(t, RC, MD, r, j, grid);
        tree[t][i] = tree[t][LC] + tree[t][RC];
    }

    void pull2(int t, int tl, int tr, int i, int l, int r, int j)
    {
        tree[t][i] = tree[tl][i] + tree[tr][i];
        if(l+1 == r) return;
        if(j < MD)
            pull2(t, tl, tr, LC, l, MD, j);
        else
            pull2(t, tl, tr, RC, MD, r, j);
    }

    void upd2(int i, int l, int r, int x, int y, int v)
    {
        if(l+1 == r)
        {
            upd(i, 0, 0, C, y, v);
            return;
        }

        if(x < MD)
            upd2(LC, l, MD, x, y, v);
        else
            upd2(RC, MD, r, x, y, v);

        pull2(i, LC, RC, 0, 0, C, y);
    }

    void upd(int t, int i, int l, int r, int y, int v)
    {
        if(l+1 == r)
        {
            tree[t][i] = v;
            return;
        }

        if(y < MD)
            upd(t, LC, l, MD, y, v);
        else
            upd(t, RC, MD, r, y, v);
        
        tree[t][i] = tree[t][LC] + tree[t][RC];
    }

    i64 ask2(int i, int l, int r, int r1, int c1, int r2, int c2) const
    {
        if(r2 <= l || r <= r1) return 0;
        if(r1 <= l && r <= r2) return ask(i, 0, 0, C, c1, c2);
        return ask2(LC, l, MD, r1, c1, r2, c2) + ask2(RC, MD, r, r1, c1, r2, c2);
    }

    i64 ask(int t, int i, int l, int r, int lo, int hi) const
    {
        if(hi <= l || r <= lo) return 0;
        if(lo <= l && r <= hi) return tree[t][i];
        return ask(t, LC, l, MD, lo, hi) + ask(t, RC, MD, r, lo, hi);
    }

    #undef LC
    #undef RC
    #undef MD

    void upd(int x, int y, int v)
    {
        upd2(0, 0, R, x, y, v);
    }

    i64 ask(int r1, int c1, int r2, int c2) const 
    {
        return ask2(0, 0, R, r1, c1, r2, c2);
    }
};