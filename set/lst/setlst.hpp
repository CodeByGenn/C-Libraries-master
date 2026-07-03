#ifndef SETLST_HPP

#define SETLST_HPP

#include "../set.hpp"

#include "../../list/list.hpp"

namespace lasd {

template <typename Data>

class SetLst : virtual public Set<Data>, virtual protected List<Data> {

private:

protected:

  using Container::size;

  using List<Data>::head;

  using List<Data>::tail;

  using Node = typename List<Data>::Node;

public:

  SetLst();

  SetLst(const TraversableContainer<Data> &);

  SetLst(MappableContainer<Data> &&);

  SetLst(const SetLst&);

  SetLst(SetLst &&);

  ~SetLst();

  SetLst & operator = (const SetLst &);

  SetLst & operator = (SetLst &&);

  bool operator == (const SetLst &) const noexcept;

  bool operator != (const SetLst &) const noexcept;
  
  virtual const Data & Min() const override;

  void RemoveMin() override;

  Data MinNRemove() override;

  virtual const Data & Max() const override;

  void RemoveMax() override;

  Data MaxNRemove() override;

  const Data & Successor(const Data &) const override;

  Data SuccessorNRemove(const Data &) override;

  void RemoveSuccessor(const Data &) override;

  const Data & Predecessor(const Data &) const override;

  Data PredecessorNRemove(const Data &) override;

  void RemovePredecessor(const Data &) override;

  virtual bool Insert(const Data &) ;

  virtual bool Insert(Data &&) ;

  virtual bool Remove(const Data&) ; 

  virtual const Data &operator[](const ulong) const override;

  using typename List<Data>::TraverseFun;

  void Traverse (TraverseFun) const override;
  
  void PreOrderTraverse (TraverseFun) const override;

  void PostOrderTraverse (TraverseFun) const override;

  virtual const Data & Front() const override;

  virtual const Data & Back() const override;

  bool Exists(const Data&) const noexcept override;

 

  void Clear() override;

protected:

  ulong BinarySearch(const Data & data) const;

  const Data & PredecessorBinary(const Data & data) const;

  const Data & SuccessorBinary(const Data & data) const;

};
}

#include "setlst.cpp"
#endif

