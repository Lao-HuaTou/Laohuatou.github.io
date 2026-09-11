#include <bits/stdc++.h>
using namespace std;
struct point {
	int x, y;
};

class shape {
   public:
	virtual ~shape() {
	}
	virtual bool isPicked(const point&) const = 0;
};

class rect : public shape {
   public:
	bool isPicked(const point& x) const override {
		return true;
	}
};

class triangle : public shape {
   public:
	bool isPicked(const point& x) const override {
		return true;
	}
};

class editor {
   private:
	vector<shape*> cells;

   public:
	void add(shape* other) {
		cells.push_back(other);
	}
	void curClicking(point& x) {
		for (auto s : cells) {
			if (s->isPicked(x)) {
				break;
			}
		}
	}
};