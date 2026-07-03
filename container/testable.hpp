
#ifndef TESTABLE_HPP
#define TESTABLE_HPP
#include "container.hpp"

namespace lasd {

template <typename Data>

class TestableContainer : virtual public Container {

	private:

	protected:

	public:

	virtual ~TestableContainer() = default;

	TestableContainer& operator=(const TestableContainer&) = delete;

	TestableContainer& operator=(TestableContainer&&) = delete;

  	bool operator==(TestableContainer&) const noexcept = delete;

  	bool operator!=(TestableContainer&) const noexcept = delete;

  virtual bool Exists(const Data&) const noexcept = 0;

};
}
#endif

