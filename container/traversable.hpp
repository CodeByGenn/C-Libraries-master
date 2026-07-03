
#ifndef TRAVERSABLE_HPP
#define TRAVERSABLE_HPP
#include <functional>
#include "testable.hpp"

namespace lasd {

template <typename Data>

class TraversableContainer :virtual  public TestableContainer<Data>{


  private:

  protected:

  public:

  virtual ~TraversableContainer() = default;

  TraversableContainer& operator=(const TraversableContainer&) = delete;

  TraversableContainer& operator=(TraversableContainer&&) = delete;

  bool operator==(const TraversableContainer&) const;

  bool operator!=(const TraversableContainer&) const;

  using TraverseFun = std::function<void(const Data &)>;

  virtual void Traverse(TraverseFun) const= 0;

  template <typename Accumulator>

  using FoldFun = std::function<Accumulator(const Data &, const Accumulator &)>;

  template <typename Accumulator>

  Accumulator Fold(FoldFun<Accumulator>, Accumulator) const;

  bool Exists(const Data&) const noexcept override;

};

template <typename Data>

class PreOrderTraversableContainer : virtual public TraversableContainer<Data> {

  private:

  protected:

  public:

  virtual ~PreOrderTraversableContainer() = default;

  PreOrderTraversableContainer& operator=(const PreOrderTraversableContainer&) = delete;

  PreOrderTraversableContainer& operator=(PreOrderTraversableContainer&&) = delete;

  bool operator==(const PreOrderTraversableContainer&) const;

  bool operator!=(const PreOrderTraversableContainer&) const;

  using typename TraversableContainer<Data>::TraverseFun;

  virtual void PreOrderTraverse(TraverseFun) const = 0;

  template <typename Accumulator>

  using FoldFun = typename TraversableContainer<Data>::template FoldFun<Accumulator>;

  template <typename Accumulator>

  Accumulator PreOrderFold(FoldFun<Accumulator>, Accumulator) const;

  void Traverse(TraverseFun) const override;

};

template <typename Data>

class PostOrderTraversableContainer : virtual TraversableContainer<Data>{

  private:

  protected:

  public:

  virtual ~PostOrderTraversableContainer() = default;

  PostOrderTraversableContainer& operator=(const PostOrderTraversableContainer&) = delete;

  PostOrderTraversableContainer& operator=(PostOrderTraversableContainer&&) = delete;

  bool operator==(PostOrderTraversableContainer&) const noexcept;

  bool operator!=(PostOrderTraversableContainer&) const noexcept;

  using typename TraversableContainer<Data>::TraverseFun;

  virtual void PostOrderTraverse(TraverseFun) const = 0;

  template <typename Accumulator>

  using FoldFun = typename TraversableContainer<Data>::template FoldFun<Accumulator>;

  template <typename Accumulator>

  Accumulator PostOrderFold(FoldFun<Accumulator>, Accumulator) const;

  void Traverse(TraverseFun) const override;

};
}
#include "traversable.cpp"
#endif

