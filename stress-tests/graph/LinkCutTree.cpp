#include "../utilities/template.h"

#include "../../content/graph/LinkCutTree.h"

void dfs(const vector<vi>& adj, vi& sizes, int u, int parent) {
	sizes[u] = 1;
	for (int v : adj[u]) if (v != parent) {
		dfs(adj, sizes, v, u);
		sizes[u] += sizes[v];
	}
}

int main() {
	srand(2);
	LinkCut lczero(0);
	rep(it,0,10000) {
		int N = rand() % 20 + 1;
		LinkCut lc(N);
		vector<vi> adj(N);
		vi sizes(N);
		vector<pii> edges;
		rep(it2,0,1000) {
			int v = (rand() >> 4) & 3;
			if (v == 0 && !edges.empty()) { // remove
				int r = (rand() >> 4) % sz(edges);
				pii ed = edges[r];
				swap(edges[r], edges.back());
				edges.pop_back();
				if (rand() & 16)
					lc.cut(ed.first, ed.second);
				else
					lc.cut(ed.second, ed.first);
			} else {
				int a = (rand() >> 4) % N;
				int b = (rand() >> 4) % N;
				for (auto& neighbors : adj) neighbors.clear();
				for (auto [u, w] : edges) {
					adj[u].push_back(w);
					adj[w].push_back(u);
				}
				fill(all(sizes), 0);
				dfs(adj, sizes, a, -1);
				bool c = sizes[b] != 0;
				if (!c && v != 1) {
					lc.link(a, b);
					edges.emplace_back(a, b);
				} else {
					assert(lc.connected(a, b) == c);
					assert(lc.componentSize(a) == sizes[a]);
					if (c) {
						assert(lc.subtreeSize(a, b) == sizes[b]);
						assert(lc.componentSize(b) == sizes[a]);
					}
				}
			}
		}
	}
	cout<<"Tests passed!"<<endl;
}
