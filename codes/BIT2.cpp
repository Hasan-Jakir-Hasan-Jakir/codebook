struct BIT2
{
    int r, c;
    vector<vector<i64>> tree;

    BIT2(vector<vector<int>> const& grid)
    // grid[0][0] exists
    {
        r = grid.size() + 1;
        c = grid[0].size() + 1;
        tree.assign(r, vector<i64>(c, 0LL));

        for(int i = 1; i < r; ++i)
            for(int j = 1; j < c; ++j)
            {
                tree[i][j] += grid[i-1][j-1];
                if(j + (j&-j) < c)
                    tree[i][j + (j&-j)] += tree[i][j];
            }

        for(int i = 1; i < r; ++i)
            if(i + (i&-i) < r)
                for(int j = 1; j < c; ++j)
                    tree[i + (i&-i)][j] += tree[i][j];
    }

    void upd(int i, int j, int v)
    // 0-based
    {
        ++i, ++j;
        for(; i < r; i += i&-i)
            for(int k = j; k < c; k += k&-k)
                tree[i][k] += v;
    }

    i64 ask(int r, int c) const 
    // 1-based
    {
        i64 ans = 0;
        for(; r > 0; r &= r-1)
            for(int i = c; i > 0; i &= i-1)
                ans += tree[r][i];
        return ans;
    }

    i64 ask(int r1, int c1, int r2, int c2) const 
    // 0-based
    {
        ++r1, ++c1, ++r2, ++c2;
        return ask(r2, c2) - ask(r2, c1-1) - ask(r1-1, c2) + ask(r1-1, c1-1);
    }
};