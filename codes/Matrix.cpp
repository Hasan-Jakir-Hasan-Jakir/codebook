template<class T, int N> 
struct Matrix
{
    array<array<T, N>, N> grid;
    
    Matrix()
    {
        memset(&grid[0][0], 0, sizeof(grid));
        for(int i = 0; i < N; ++i)
            grid[i][i] = 1;
    }

    Matrix operator*(Matrix const& that)
    {
        Matrix<T, N> ans;
        memset(&ans.grid[0][0], 0, sizeof(ans.grid));

        for(int i = 0; i < N; ++i)
            for(int k = 0; k < N; ++k)
                for(int j = 0; j < N; ++j)
                    ans.grid[i][j] += grid[i][k] * that.grid[k][j];
        return ans;
    }

    array<T, N> operator*(array<T, N> const& v)
    {
        array<T, N> ans;
        fill(all(ans), 0);

        for(int i = 0; i < N; ++i)
            for(int j = 0; j < N: ++j)
                ans[i] += grid[i][j] * v[j];

        return ans;
    }
};