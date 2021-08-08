#include <bits/stdc++.h>

#define ff	first
#define ss	second

typedef unsigned int u32;
typedef unsigned long long u64;

namespace std {
	template < typename... Args >
	size_t get_hash(const Args&... args) {
		return hash<tuple<Args...>>()(std::make_tuple(args...));
	}

	template < typename Arg >
	size_t get_hash(const Arg& arg) {
		return hash<Arg>()(arg);
	}

	size_t hash_pair(size_t lhs, size_t rhs) {
		return (lhs + 123456789) ^ rhs;
	}

	template < typename Arg1 , typename Arg2 >
	struct hash < pair < Arg1 , Arg2 > > : public __hash_base < size_t , pair < Arg1 , Arg2 > > {
		size_t operator()(const pair<Arg1, Arg2>& arg) {
			return hash_pair(get_hash(arg.first), get_hash(arg.second));
		}
	};

	template < typename Tuple , size_t N >
	struct hash_tuple {
		size_t operator()(const Tuple& arg) const noexcept {
			return hash_pair(hash_tuple<Tuple, N - 1>()(arg), get_hash(get<N - 1>(arg)));
		}
	};

	template < typename Tuple >
	struct hash_tuple < Tuple , 1 > {
		size_t operator()(const Tuple& arg) const noexcept {
			return get_hash(get<0>(arg));
		}
	};

	template < typename... Args >
	struct hash < tuple < Args... > > : public __hash_base < size_t , tuple < Args... > > {
		size_t operator()(const tuple<Args...>& arg) const noexcept {
			return hash_tuple<tuple<Args...>, sizeof... (Args)>()(arg);
		}
	};
}

namespace hashlife {
	struct node_t {
		typedef std::shared_ptr<node_t> node_p;
		node_p l, r;
		u64 n;
		u32 k;
		node_t() = default;
	};

	typedef node_t::node_p node_p;

	bool operator==(const node_p& lhs, const node_p& rhs) {
		return lhs->n == rhs-> n && lhs->l.get() == rhs->l.get() && lhs->r.get() == rhs->r.get();
	}

	node_p white;
	node_p black;

	std::unordered_set<node_p> universe;

	std::unordered_map<std::tuple<node_p, node_p>, node_p> _merge;
	node_p merge(node_p l, node_p r) {
		auto arg = std::make_tuple(l, r);
		auto it = _merge.find(arg);
		if (it != _merge.end()) {
			return it->ss;
		}
		node_p u = std::make_shared<node_t>();
		u->k = l->k + 1;
		u->n = l->n + r->n;
		u->l = l;
		u->r = r;
		u = *universe.insert(u).ff;
		_merge[arg] = u;
		return u;
	}

	std::unordered_map<u32, node_p> _zero;
	node_p zero(u32 k) {
		auto it = _zero.find(k);
		if (it != _zero.end()) {
			return it->ss;
		}
		node_p u;
		if (k) {
			u = merge(zero(k - 1), zero(k - 1));
		}
		else {
			u = white;
		}
		u = *universe.insert(u).ff;
		_zero[k] = u;
		return u;
	}

	std::unordered_map<std::tuple<node_p, u32>, node_p> _grow;
	node_p grow(node_p u, u32 k = -1u) {
		k = std::min(k, u->k - 2u);
		auto arg = std::make_tuple(u, k);
		auto it = _grow.find(arg);
		if (it != _grow.end()) {
			return it->ss;
		}
		if (u->n) {
			if (u->k == 2u) {
				node_p x = black;
				node_p y = black;
				if (u->l->r == u->r->l && u->l->l->n >= u->l->r->n) {
					x = white;
				}
				if (u->r->l == u->r->r && u->l->r->n >= u->r->l->n) {
					y = white;
				}
				u = merge(x, y);
			}
			else {
				node_p x = grow(u->l, k);
				node_p y = grow(merge(u->l->r, u->r->l), k);
				node_p z = grow(u->r, k);
				if (k + 2u != u->k) {
					u = merge(merge(x->r, y->l), merge(y->r, z->l));
				}
				else {
					u = merge(grow(merge(x, y), k), grow(merge(y, z), k));
				}
			}
		}
		else {
			u = u->l;
		}
		u = *universe.insert(u).ff;
		_grow[arg] = u;
		return u;
	}

	node_p expand(node_p u) {
		if (!u->k) {
			return expand(merge(white, u));
		}
		node_p v = zero(u->k - 1);
		return merge(merge(v, u->l), merge(u->r, v));
	}

	bool minimal(node_p u) {
		return u->l->l->n | u->r->r->n;
	}

	node_p center(node_p u) {
		return merge(u->l->r, u->r->l);
	}

	node_p shrink(node_p u) {
		if (u->k < 2u || minimal(u)) {
			return u;
		}
		return shrink(center(u));
	}

	node_p advance(node_p u, u64 n) {
		u = shrink(u);
		for (u32 i = 0; i != 62u; ++i) {
			if (n >> i & 1) {
				for (; u->k <= i; u = expand(u));
				u = shrink(grow(expand(expand(u)), i));
			}
		}
		return u;
	}

	node_p build(const std::string& s) {
		u32 n = 1;
		for (; n < s.size(); n *= 2);
		if (n != s.size()) {
			return build(s + std::string(n - s.size(), '0'));
		}
		if (n == 1u) {
			if (s[0] == '0') {
				return white;
			}
			return black;
		}
		return merge(build(s.substr(0, n / 2)), build(s.substr(n / 2)));
	}

	void init(size_t k, size_t n) {
		white = std::make_shared<node_t>();
		black = std::make_shared<node_t>();
		black->n = 1;
		universe.insert(white);
		universe.insert(black);
		_merge = decltype(_merge)(n);
		_zero = decltype(_zero)(k);
		_grow = decltype(_grow)(n);
	}
}

int main() {
	hashlife::init(64, 1 << 18);
	std::string s;
	u64 n;
	std::cin >> s >> n;
	std::cout << hashlife::advance(hashlife::build(s), n)->n << std::endl;
    fprintf(stderr, "clock=%d\n", clock());
	return 0;
}
