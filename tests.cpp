#include "monitor.hpp"
#include <cassert>
#include <iostream>

int main() {
  { room::Monitor m; auto r = m.push(2200);
    assert(r && r->average_centi == 2200 && !r->alarm); }
  { room::Monitor m; for (int i : {1000, 2000, 3000, 4000}) m.push(i);
    assert(m.push(5000)->average_centi == 3500); }
  { room::Monitor m; assert(m.push(3000)->alarm);
    for (int i = 0; i < 4; ++i) assert(m.push(2800)->alarm);
    assert(!m.push(2799)->alarm); }
  { room::Monitor m; m.push(2200); assert(!m.push(12501));
    assert(!m.push(-4001)); assert(m.push(2400)->average_centi == 2300); }
  { room::Monitor m; assert(m.push(-4000)); assert(m.push(12500)); }
  std::cout << "5 monitor test cases passed\n";
}
