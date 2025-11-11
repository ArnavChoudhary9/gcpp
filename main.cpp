
#include <iostream>
#include <cassert>

#define __GCPP_DEBUG__
#include "gcpp/RCRef.hpp"

using namespace gcpp;

class TestObj : public RCObject {
public:
	explicit TestObj(int id) : id(id) {
		std::cout << "TestObj(" << id << ") constructed at " << this << std::endl;
	}

	~TestObj() override {
		std::cout << "TestObj(" << id << ") destructed at " << this << std::endl;
	}

	int GetId() const { return id; }

private:
	int id;
};

int main() {
	std::cout << "gcpp RCRef/RCObject test starting\n";

	// Basic ownership
	RCRef<TestObj> a(new TestObj(1));
	assert(a);
	std::cout << "After creation, refcount = " << a->GetRefCount() << " (expected 1)" << std::endl;
	assert(a->GetRefCount() == 1);

	// Copy increases refcount
	{
		RCRef<TestObj> b = a; // copy
		std::cout << "After copy b=a, refcount = " << a->GetRefCount() << " (expected 2)" << std::endl;
		assert(a->GetRefCount() == 2);

		// Assignment from another RCRef
		RCRef<TestObj> c;
		c = b;
		std::cout << "After c=b assignment, refcount = " << a->GetRefCount() << " (expected 3)" << std::endl;
		assert(a->GetRefCount() == 3);

		// Move
		RCRef<TestObj> d = std::move(c);
		std::cout << "After move d=move(c), d valid? " << static_cast<bool>(d)
				  << ", c valid? " << static_cast<bool>(c) << std::endl;
		assert(d && !c);
		std::cout << "Refcount after move = " << d->GetRefCount() << " (expected 3)" << std::endl;
		assert(d->GetRefCount() == 3);

		// leaving scope will release b, c (c is empty), d -> refcount decreases by 2
	}

	std::cout << "After inner scope, refcount = " << a->GetRefCount() << " (expected 1)" << std::endl;
	assert(a->GetRefCount() == 1);

	// Release last reference by assigning empty RCRef
	a = RCRef<TestObj>();
	std::cout << "After resetting a, a valid? " << static_cast<bool>(a) << " (expected false)" << std::endl;
	assert(!a);

	std::cout << "All tests passed.\n";
	return 0;
}
