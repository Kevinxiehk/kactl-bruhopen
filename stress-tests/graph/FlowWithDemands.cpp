#include "../utilities/template.h"
#include "../../content/graph/FlowWithDemands.h"

struct Arc { int u, v; ll lo, hi; };

void test(int n, const vector<Arc>& edges, int s, int t) {
	FlowWithDemands f(n);
	vi id;
	for (auto [u,v,lo,hi] : edges)
		id.push_back(lo ? f.addEdge(u, v, lo, hi) : f.addEdge(u, v, hi));

	// Enumerate all integral assignments, independent of the reduction.
	vector<ll> net(n);
	ll mn = LLONG_MAX, mx = -1;
	auto rec = [&](auto&& self, int i) -> void {
		if (i == sz(edges)) {
			rep(v,0,n) if (v != s && v != t && net[v]) return;
			if (net[s] < 0) return;
			mn = min(mn, net[s]);
			mx = max(mx, net[s]);
			return;
		}
		auto [u,v,lo,hi] = edges[i];
		for (ll x = lo; x <= hi; x++) {
			net[u] += x; net[v] -= x;
			self(self, i+1);
			net[u] -= x; net[v] += x;
		}
	};
	rec(rec, 0);
	if (mx == -1) mn = -1;

	auto check = [&](bool minimize) {
		ll ans = minimize ? f.calcMin(s, t) : f.calcMax(s, t);
		assert(ans == (minimize ? mn : mx));
		if (ans < 0) return;
		fill(all(net), 0);
		ll cut = 0;
		rep(i,0,sz(edges)) {
			auto [u,v,lo,hi] = edges[i];
			ll x = f.flow(id[i]);
			assert(lo <= x && x <= hi);
			net[u] += x; net[v] -= x;
			if (f.leftOfMinCut(u) && !f.leftOfMinCut(v)) cut += hi;
			if (!f.leftOfMinCut(u) && f.leftOfMinCut(v)) cut -= lo;
		}
		if (!minimize) assert(f.leftOfMinCut(s) && !f.leftOfMinCut(t) && cut == ans);
		assert(net[s] == ans && net[t] == -ans);
		rep(v,0,n) if (v != s && v != t) assert(!net[v]);
	};
	check(false);
	check(true);
	f.reset();
	check(false);
}

int main() {
	test(2, {{0,1,2,5}}, 0, 1);
	test(2, {{0,1,2,5}, {1,0,0,7}}, 0, 1);
	// The return path can cancel more than the initial flow.
	test(3, {{0,1,2,5}, {1,2,0,7}, {2,0,0,7}}, 0, 1);
	test(2, {{1,0,1,2}}, 0, 1);
	test(2, {{0,1,1000000000000001LL,1000000000000002LL}}, 0, 1);

	// Each of the six directed edges is absent or has one of three bounds.
	rep(mask,0,1<<12) {
		vector<Arc> edges;
		int m = mask;
		rep(u,0,3) rep(v,0,3) if (u != v) {
			int k = m % 4;
			m /= 4;
			if (k) edges.push_back({u, v, k >= 2, 1 + (k == 3)});
		}
		test(3, edges, 0, 2);
	}
	mt19937 rng(42);
	auto pick = [&](int k) { return (int)(rng()%k); };
	rep(it,0,5000) {
		int n = 2 + pick(5), m = pick(9), s = pick(n), t = pick(n-1);
		vector<Arc> edges;
		rep(i,0,m) {
			ll lo = pick(3);
			edges.push_back({pick(n), pick(n), lo, lo + pick(3)});
		}
		test(n, edges, s, t + (t >= s));
	}

	FlowWithDemands f(3);
	int i = f.addEdge(0, 1, 2, 5);
	assert(f.calcMax(0, 2) == -1);
	f.addEdge(1, 2, 4);
	assert(f.calcMax(0, 2) == 4 && f.flow(i) == 4);
	assert(f.calcMin(0, 1) == 2 && f.flow(i) == 2);
	assert(f.calcMax(2, 0) == -1);
	FlowWithDemands g(2);
	int j = g.addEdge(0, 1, LLONG_MAX, LLONG_MAX);
	assert(g.calcMin(0, 1) == LLONG_MAX && g.flow(j) == LLONG_MAX);
	assert(g.calcMax(0, 1) == LLONG_MAX && g.flow(j) == LLONG_MAX);
	cout << "Tests passed!" << endl;
}
