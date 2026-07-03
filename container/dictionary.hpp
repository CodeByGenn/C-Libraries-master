
#ifndef DICTIONARY_HPP
#define DICTIONARY_HPP
#include "testable.hpp"
#include "mappable.hpp"

namespace lasd {

template <typename Data>

class DictionaryContainer : virtual public TestableContainer<Data> {


  private:

  protected:

  public:

  virtual ~DictionaryContainer() = default;

  DictionaryContainer & operator=(const DictionaryContainer&) = delete;

  DictionaryContainer & operator=(DictionaryContainer&&) = delete;

  bool operator==(const DictionaryContainer&) const noexcept = delete;

  bool operator!=(const DictionaryContainer&) const noexcept = delete;

  virtual bool Insert(const Data &) = 0;

  virtual bool Insert(Data &&) = 0;

  virtual bool Remove(const Data&) = 0;

  bool InsertAll(const TraversableContainer<Data> &);

  bool InsertAll(MappableContainer<Data> &&);

  bool RemoveAll(TraversableContainer<Data> &);

  bool InsertSome(const TraversableContainer<Data> &);

  bool InsertSome(MappableContainer<Data> &&);

  bool RemoveSome(TraversableContainer<Data> &);

};

template <typename Data>

class OrderedDictionaryContainer : virtual public DictionaryContainer<Data> {

  private:

  protected:

  public:

  virtual ~OrderedDictionaryContainer() = default;

  OrderedDictionaryContainer& operator=(const OrderedDictionaryContainer&) = delete;

  OrderedDictionaryContainer& operator=(OrderedDictionaryContainer&&) = delete;

  bool operator==(const OrderedDictionaryContainer&) const noexcept = delete;

  bool operator!=(const OrderedDictionaryContainer&) const noexcept = delete;

  virtual const Data & Min() const = 0;

  virtual Data MinNRemove() = 0;

  virtual void RemoveMin() = 0;

  virtual const Data & Max() const = 0;

  virtual Data MaxNRemove() = 0;

  virtual void RemoveMax() = 0;

  virtual const Data & Predecessor(const Data &) const = 0;

  virtual Data PredecessorNRemove(const Data &) = 0;

  virtual void RemovePredecessor(const Data &) = 0;

  virtual const Data & Successor(const Data &) const = 0;

  virtual Data SuccessorNRemove(const Data &) = 0;

  virtual void RemoveSuccessor(const Data &) = 0;

};
}
#include "dictionary.cpp"
#endif

