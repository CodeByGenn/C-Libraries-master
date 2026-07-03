#ifndef LINEAR_HPP
#define LINEAR_HPP
#include "mappable.hpp"

namespace lasd {

template <typename Data>

class LinearContainer : public virtual PreOrderTraversableContainer<Data>,

                        public virtual PostOrderTraversableContainer<Data> {


protected:

  using Container::size;

public:

  virtual ~LinearContainer() = default;

  LinearContainer& operator=(const LinearContainer&) = delete;

  LinearContainer& operator=(LinearContainer&&) = delete;

  bool operator==(const LinearContainer&) const noexcept;

  bool operator!=(const LinearContainer&) const noexcept;

  virtual const Data& operator[](const ulong) const = 0;

  virtual const Data& Front() const;

  virtual const Data& Back() const;

  using typename TraversableContainer<Data>::TraverseFun;

  virtual void Traverse(TraverseFun) const override;

  virtual void PreOrderTraverse(TraverseFun) const override;

  virtual void PostOrderTraverse(TraverseFun) const override;

};

template <typename Data>

class MutableLinearContainer : virtual public LinearContainer<Data>,

                               virtual public PreOrderMappableContainer<Data>,

                               virtual public PostOrderMappableContainer<Data> {


protected:

  using Container::size;


  public:

  using LinearContainer<Data>::Front;

  using LinearContainer<Data>::Back;

  virtual ~MutableLinearContainer() = default;

  MutableLinearContainer& operator=(const MutableLinearContainer&) = delete;

  MutableLinearContainer& operator=(MutableLinearContainer&&) = delete;

  virtual Data& operator[](const ulong) = 0;

  using LinearContainer<Data>::operator[];

  virtual Data& Front();

  virtual Data& Back();

  using typename MappableContainer<Data>::MapFun;

  void Map(MapFun) override;

  virtual void PreOrderMap(MapFun) override;

  virtual void PostOrderMap(MapFun) override;

};

template <typename Data>

class SortableLinearContainer : virtual public MutableLinearContainer<Data> {

protected:

  using Container::size;
  

public:

  virtual ~SortableLinearContainer() = default;

  SortableLinearContainer& operator=(const SortableLinearContainer&) = delete;

  SortableLinearContainer& operator=(SortableLinearContainer&&) = delete;

  using MutableLinearContainer<Data>::operator[];

  virtual Data& operator[](const ulong) = 0;

  virtual void Sort();

protected:

  void SelectionSort() noexcept;

};
}

#include "linear.cpp"
#endif

