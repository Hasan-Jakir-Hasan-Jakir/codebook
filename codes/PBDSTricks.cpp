// PBDS order-statistic set/multiset & 64b bits.
// PBDS O(log n), bits O(1); GCC only, 0-idx k.
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
// order_of_key(x): #<x; find_by_order(k): kth.
using oset = tree<ll, null_type, less<ll>, rb_tree_tag,
  tree_order_statistics_node_update>;
using pmset = tree<pll, null_type, less<pll>, rb_tree_tag,
  tree_order_statistics_node_update>;
struct OrdMset {
  pmset os;
  ll uid = 0;

  void insert(ll x) {os.insert({x, uid++});}

  bool erase(ll x) {
    auto it = os.lower_bound({x, - 1});
    if (it == os.end() || it->first != x)return 0;
    os.erase(it);
    return 1;}

  int ord(ll x)const {return os.order_of_key({x, - 1});}

  ll kth(int k)const {return os.find_by_order(k)->first;}

  int count(ll x)const {
    return os.order_of_key({x, uid}) - os.order_of_key({x,
      - 1});}

  int size()const {return sz(os);}

  bool empty()const {return os.empty();}};

int popcnt(ull x) {return __builtin_popcountll(x);}

int clz(ull x) {return x?__builtin_clzll(x):64;}

int ctz(ull x) {return x?__builtin_ctzll(x):64;}
// Highest set bit [0..63], -1 if 0.

int msb(ull x) {return x?63 - __builtin_clzll(x): - 1;}

ull lsb(ull x) {return x & - x;}
// Smallest 2^k >= x (1 if x<=1).

ull nextPow2(ull x) {
  return x <= 1?1:1ULL<<(64 - __builtin_clzll(x - 1));}
