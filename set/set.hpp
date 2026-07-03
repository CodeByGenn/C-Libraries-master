
#ifndef SET_HPP
#define SET_HPP
#include "../container/dictionary.hpp"
#include "../container/traversable.hpp"

namespace lasd {

template <typename Data>

class Set : virtual public OrderedDictionaryContainer<Data>, virtual public LinearContainer<Data>, virtual public ClearableContainer {

private:

protected:

public:

virtual const Data& operator[](const ulong) const = 0;

  virtual ~Set() = default;

  Set & operator = (const Set &) = delete;

  Set & operator = (Set &&) = delete;

};
}
#endif

