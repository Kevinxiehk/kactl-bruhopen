/**
 * Author: Isaac Chan, rewritten by Codex
 * Date: 2026-12-28
 * License: CC0
 * Source: Isaac Chan's trie_basic (2025-10-17)
 * Description: Multiset of strings over $\alpha$ consecutive characters
 *  starting at first. countPrefix(s) counts words starting with $s$,
 *  countPrefixes(s) counts words that are prefixes of $s$.
 *  erase(s) removes one copy if present. append(c) and backspace()
 *  move a separate cursor, initially at the root.
 * Usage:
 *  Trie t; t.insert("a"); t.insert("ab");
 *  assert(t.countPrefix("a") == 2);
 *  assert(t.countPrefixes("abc") == 2);
 * Time: O(|s|) per word, O(1) per cursor move for fixed $\alpha$.
 * Memory: O(\alpha N) for $N$ nodes ever created.
 * Status: stress-tested
 */
#pragma once

template<int alpha = 26, int first = 'a'>
struct Trie {
	struct Node {
		int32_t next[alpha] = {};
		int parent = 0, pref = 0, words = 0;
	};
	deque<Node> v{2}; // 0 = missing, 1 = root
	int cur = 1;
	int id(unsigned char c) const {
		assert(first <= c && c < first + alpha);
		return c - first;
	}
	int extend(int u, char c) {
		auto& x = v[u].next[id(c)];
		if (!x) {
			x = (int32_t)sz(v);
			v.emplace_back();
			v[x].parent = u;
		}
		return x;
	}
	int find(string_view s) const {
		int u = 1;
		for (char c : s) u = v[u].next[id(c)];
		return u;
	}
	void update(int u, int d) {
		v[u].words += d;
		for (; u; u = v[u].parent) v[u].pref += d;
	}
	void insert(string_view s) {
		int u = 1;
		for (char c : s) u = extend(u, c);
		update(u, 1);
	}
	bool erase(string_view s) {
		int u = find(s);
		if (!v[u].words) return false;
		update(u, -1);
		return true;
	}
	int count(string_view s) const { return v[find(s)].words; }
	int countPrefix(string_view s) const {
		return v[find(s)].pref;
	}
	int countPrefixes(string_view s) const {
		int u = 1, ans = v[u].words;
		for (char c : s) {
			u = v[u].next[id(c)];
			ans += v[u].words;
		}
		return ans;
	}
	void append(char c) { cur = extend(cur, c); }
	bool backspace() {
		if (cur == 1) return false;
		cur = v[cur].parent;
		return true;
	}
};
