#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;

template <class T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag,
                         tree_order_statistics_node_update>;

template <class T>
struct OrderedMultiset {
  ordered_set<pair<T, int>> st;
  int uid = 0;

  void insert(const T& x) { st.insert({x, uid++}); }

  bool erase_one(const T& x) {
    auto it = st.lower_bound({x, -1});
    if (it == st.end() || it->first != x) return false;
    st.erase(it);
    return true;
  }

  int order_of_key(const T& x) const { return st.order_of_key({x, -1}); }

  const T& find_by_order(int k) const { return st.find_by_order(k)->first; }

  int count(const T& x) const {
    return st.order_of_key({x, uid}) - st.order_of_key({x, -1});
  }

  int size() const { return static_cast<int>(st.size()); }
  bool empty() const { return st.empty(); }
};

inline int popcnt(uint64_t x) { return __builtin_popcountll(x); }
inline int clz64(uint64_t x) { return x ? __builtin_clzll(x) : 64; }
inline int ctz64(uint64_t x) { return x ? __builtin_ctzll(x) : 64; }
inline int msb(uint64_t x) { return x ? 63 - __builtin_clzll(x) : -1; }
inline uint64_t lsb(uint64_t x) { return x & (~x + 1); }
inline uint64_t next_pow2(uint64_t x) {
  return x <= 1 ? 1 : uint64_t(1) << (64 - __builtin_clzll(x - 1));
}
