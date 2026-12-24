/**
 * Author: snowysecret, rewritten by OpenAI Codex
 * Date: 2025-11-27, revised 2026-12-25
 * Source: Lower-bound circulation reduction, KACTL Dinic
 * Description: Directed edges with bounds $0 \le l \le r$.
 *  calcMin and calcMax return the minimum and maximum nonnegative
 *  $s$-$t$ flow ($s \ne t$), or $-1$ if infeasible. Each call
 *  starts fresh. addEdge returns an ID for flow(id) after success.
 *  After calcMax, leftOfMinCut(v) tests whether $v$ lies on
 *  the source side of a minimum cut. Omit $l$ for zero.
 *  Capacity sums must fit in ll.
 * Usage: FlowWithDemands f(2); int i = f.addEdge(0, 1, 2, 5);
 *  f.calcMin(0, 1); // 2, f.flow(i) == 2
 *  f.calcMax(0, 1); // 5, f.flow(i) == 5
 * Time: At most two Dinic runs per query
 * Status: stress-tested against exhaustive flow enumeration
 */
#pragma once

#include "Dinic.h"

struct FlowWithDemands : Dinic {
	struct Arc { int u, v; ll lo, hi; int idx; };
	vector<Arc> ed;
	vector<ll> bal;
	int n;
	FlowWithDemands(int n) : Dinic(n+2), bal(n), n(n) {}
	int addEdge(int u, int v, ll lo, ll hi) {
		assert(0 <= lo && lo <= hi);
		bal[u] -= lo; bal[v] += lo;
		ed.push_back({u, v, lo, hi, 0});
		return sz(ed)-1;
	}
	int addEdge(int u, int v, ll c) {
		return addEdge(u, v, 0, c);
	}
	ll flow(int i) { return adj[ed[i].u][ed[i].idx].flow(); }
	void reset() {
		for (auto& a : adj) a.clear();
		for (auto& [u,v,lo,hi,i] : ed) {
			i = sz(adj[u]);
			Dinic::addEdge(u, v, hi-lo);
			adj[u][i].oc = hi; // flow() includes the lower bound
			if (u == v) adj[u][i].rev++;
		}
	}
	ll solve(int s, int t, bool minimize) {
		assert(s != t);
		reset();
		ll need = 0;
		rep(i,0,n) {
			if (bal[i] > 0) Dinic::addEdge(n, i, bal[i]);
			if (bal[i] < 0) Dinic::addEdge(i, n+1, -bal[i]);
			need += max(0LL, bal[i]);
		}
		Dinic::addEdge(t, s, need);
		if (calc(n, n+1) != need) return -1;
		ll f = adj[t].back().flow();
		adj[t].pop_back(); adj[s].pop_back();
		if (!minimize) return f + calc(s, t);
		// All arcs out of n are saturated. Cancel at most f.
		Dinic::addEdge(n, t, f);
		return f - calc(n, s);
	}
	ll calcMax(int s, int t) { return solve(s, t, false); }
	ll calcMin(int s, int t) { return solve(s, t, true); }
};
