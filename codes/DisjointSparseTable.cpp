struct DST
{
    int R, C;
    vector<vector<i64>> table;

    DST(vector<int> const& v)
    // size(v) >= 2
    {
        C = v.size();
        R = 32 - __builtin_clz(int(C)-1);
        table.assign(R, vector<i64>(all(v)));

        for(int i = 1; i < R; ++i)
        {
            for(int lo = 0, hi = min(C, 2<<i); lo < C; lo = hi, hi = min(C, hi + (2 << i)))
            {
                for(int j = min(C-2, lo + (1<<i) - 2); j >= lo; --j)
                    table[i][j] = min(table[i][j], table[i][j+1]);
                
                for(int j = lo + (1<<i) + 1; j < hi; ++j)
                    table[i][j] = min(table[i][j], table[i][j-1]);
            }
        }
    }

    i64 ask(int lo, int hi)
    // 0-based [lo, hi)
    {
        --hi;
        if(lo == hi)
            return table[0][lo];

        int r = 31 - __builtin_clz(lo ^ hi);
        return min(table[r][lo], table[r][hi]);
    }
};