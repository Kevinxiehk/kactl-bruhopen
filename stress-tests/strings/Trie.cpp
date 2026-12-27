#include "../utilities/template.h"
#include "../../content/strings/Trie.h"

template<class T>
void stress(T& t, string alphabet) {
	map<string, int> freq;
	string path;
	auto pick = [&]() { return alphabet[rand() % sz(alphabet)]; };
	rep(it,0,25000) {
		string s(rand() % 5, ' ');
		for (char& c : s) c = pick();
		int op = rand() % 5, cur = t.cur, nodes = sz(t.v);
		if (op == 0) {
			t.insert(s);
			++freq[s];
		} else if (op == 1) {
			bool ok = t.erase(s);
			assert(ok == (freq[s] > 0));
			if (ok) --freq[s];
			assert(sz(t.v) == nodes);
		} else if (op == 2 && sz(path) < 12) {
			path += pick();
			t.append(path.back());
		} else if (op == 3) {
			bool ok = t.backspace();
			assert(ok == !path.empty());
			if (ok) path.pop_back();
		}
		if (op < 2) assert(t.cur == cur);
		cur = t.cur;
		nodes = sz(t.v);
		const T& q = t;
		int pref = 0, prefixes = 0;
		for (auto& [w, n] : freq) {
			if (w.compare(0, s.size(), s) == 0) pref += n;
			if (s.compare(0, w.size(), w) == 0) prefixes += n;
		}
		assert(q.count(s) == freq[s]);
		assert(q.countPrefix(s) == pref);
		assert(q.countPrefixes(s) == prefixes);
		assert(q.find(path) == cur && cur != 0);
		assert(t.cur == cur && sz(t.v) == nodes);
	}
}

int main() {
	Trie t;
	t.insert("a");
	t.insert("ab");
	assert(t.countPrefix("a") == 2);
	assert(t.countPrefixes("abc") == 2);
	int nodes = sz(t.v);
	assert(!t.erase("abc") && t.count("abc") == 0);
	assert(t.countPrefix("abc") == 0 && sz(t.v) == nodes);
	assert(t.erase("a") && !t.erase("a"));
	assert(t.countPrefix("a") == 1 && t.count("ab") == 1);
	assert(t.erase("ab"));
	stress(t, "abcz");
	Trie<94, '!'> ascii;
	stress(ascii, "!0a~");
	cout << "Tests passed!" << endl;
}
