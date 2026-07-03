
#ifndef SETVEC_HPP

#define SETVEC_HPP

#include "../set.hpp"

#include "../../vector/vector.hpp"

namespace lasd {

template <typename Data>
class SetVec : virtual public Set<Data>, virtual public ResizableContainer, virtual protected Vector<Data> {



private:

protected:

  using Container::size;

  Data * elements{nullptr};

  ulong first;

  ulong last;

  ulong capacity;

public:

  SetVec();

  SetVec(const TraversableContainer<Data> &);

  SetVec(MappableContainer<Data> &&);

  SetVec(const SetVec &);

  SetVec(SetVec &&);

  virtual ~SetVec();

  SetVec & operator = (const SetVec &);

  SetVec & operator = (SetVec &&);

  bool operator == (const SetVec &) const noexcept;

  bool operator != (const SetVec &) const noexcept;

  const Data & Max() const override;

  Data MaxNRemove() override;

  void RemoveMax() override;

  const Data & Min() const override;

  Data MinNRemove() override;

  void RemoveMin() override;

  const Data & Predecessor(const Data &) const override;

  Data PredecessorNRemove(const Data &) override;

  void RemovePredecessor(const Data &) override;

  const Data & Successor(const Data &) const override;

  Data SuccessorNRemove(const Data &) override;

  void RemoveSuccessor(const Data &) override;

  virtual bool Insert(const Data &) ;

  virtual bool Insert(Data &&) ;

  virtual bool Remove(const Data&) ;

  virtual const Data & operator[](const ulong) const override;

  using typename Vector<Data>:: TraverseFun;

  virtual void Traverse(TraverseFun) const override;

  virtual void PreOrderTraverse(TraverseFun) const override;

  virtual void PostOrderTraverse(TraverseFun) const override;

  virtual const Data & Front() const override;

  virtual const Data & Back() const override;

  virtual bool Exists(const Data&) const noexcept override;

  virtual void Clear() override;

  virtual void Resize(const ulong) override;



protected:

  ulong BinarySearch(const Data&) const;

};
}

#include "setvec.cpp"
#endif

