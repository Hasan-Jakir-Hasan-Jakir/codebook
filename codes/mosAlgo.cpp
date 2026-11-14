i64 add(i64 x, vector<int> & cnt)
{
    ++cnt[x];
    return (2*cnt[x] - 1) * x;
}

i64 remove(i64 x, vector<int> & cnt)
{
    --cnt[x];
    return -(2*cnt[x] + 1) * x;
}

vector<i64> mosAlgo(vector<array<int, 3>> & query, vector<int> const& v)
// query is {L, R+1, idx(0)} // max(v) < 1e7 // size(v) > 1
{
    const int B = sqrt(size(v));

    sort(all(query), [B](array<int, 3> x, array<int, 3> y)
    {
        x[0] /= B, y[0] /= B;
        if(x[0] != y[0]) return x[0] < y[0];
        if(x[0] & 1) return x[1] > y[1];
        return x[1] < y[1];
    });

    vector<int> cnt(*max_element(all(v)) + 1, 0);
    vector<i64> ans(query.size());
    int L = 0, R = 0;
    i64 ask = 0;

    for(auto [lo, hi, id] : query)
    {
        while(L > lo) ask += add(v[--L], cnt);
        while(R < hi) ask += add(v[R++], cnt);
        while(L < lo) ask += remove(v[L++], cnt);
        while(R > hi) ask += remove(v[--R], cnt);
        ans[id] = ask;
    }

    return ans;
}