#include "miss_3c.h"

#include <list>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "statistics.h"

/* Fully-associative LRU cache of fixed capacity. */
struct FaLruCache {
  uns capacity = 0;
  std::list<Addr> order;  /* front = MRU, back = LRU */
  std::unordered_map<Addr, std::list<Addr>::iterator> map;

  /* Returns TRUE if addr was already present (FA hit).
   * Always inserts/promotes to MRU. */
  bool access(Addr addr) {
    auto it = map.find(addr);
    if (it != map.end()) {
      order.erase(it->second);
      order.push_front(addr);
      it->second = order.begin();
      return true;
    }
    if (order.size() >= capacity) {
      map.erase(order.back());
      order.pop_back();
    }
    order.push_front(addr);
    map[addr] = order.begin();
    return false;
  }
};

struct Tracker3C {
  std::unordered_set<Addr> seen;  /* infinite-capacity set: detects compulsory */
  FaLruCache fa;                  /* same #lines as real cache, fully-associative */
};

static std::vector<Tracker3C> trackers;

extern "C" void miss_3c_init(uns8 proc_id, uns num_lines) {
  if (proc_id >= trackers.size())
    trackers.resize(proc_id + 1);
  trackers[proc_id].fa.capacity = num_lines;
}

/* Called on every on-path dcache HIT — keeps FA LRU state in sync. */
extern "C" void miss_3c_hit(uns8 proc_id, Addr line_addr) {
  Tracker3C& t = trackers[proc_id];
  t.seen.insert(line_addr);
  t.fa.access(line_addr);
}

/* Called only when DCACHE_MISS_ONPATH fires — classifies and counts. */
extern "C" void miss_3c_miss(uns8 proc_id, Addr line_addr) {
  Tracker3C& t = trackers[proc_id];

  bool is_new = t.seen.insert(line_addr).second;  /* true on first-ever access */
  bool fa_hit = t.fa.access(line_addr);           /* updates FA; true = FA hit  */

  if (is_new) {
    STAT_EVENT(proc_id, DCACHE_MISS_COMPULSORY);
  } else if (!fa_hit) {
    STAT_EVENT(proc_id, DCACHE_MISS_CAPACITY);
  } else {
    STAT_EVENT(proc_id, DCACHE_MISS_CONFLICT);
  }
}
