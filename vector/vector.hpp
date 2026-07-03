#ifndef VECTOR_HPP
#define VECTOR_HPP
#include "../container/linear.hpp"

namespace lasd {

template <typename Data>

class Vector : virtual  public MutableLinearContainer<Data>, virtual public ResizableContainer {

private:

protected:

  using Container::size;

  Data * elements = nullptr;

public:

  Vector();

  Vector(const ulong);

  Vector(const TraversableContainer<Data> &);

  Vector(MappableContainer<Data> &&);

  Vector(const Vector &);

  Vector(Vector &&) noexcept;

  virtual ~Vector();

  Vector & operator = (const Vector<Data> &) noexcept;

  Vector & operator = (Vector<Data> &&) noexcept;

  bool operator == (const Vector<Data> &) const noexcept;

  bool operator != (const Vector<Data> &) const noexcept;

  Data & operator [] (const ulong) override;

  virtual Data & Front() override;

  virtual Data & Back() override;

  const Data & operator [] (const ulong) const override;

  virtual const Data & Front() const override;

  virtual const Data & Back() const override;

  void Resize(const ulong) override;

  void Clear() override;

protected:

};

template <typename Data>

class SortableVector: public Vector<Data>, virtual public SortableLinearContainer<Data> {

private:

protected:

  using Vector<Data>::size;

  using Vector<Data>::elements;

public:

  virtual Data & operator[](const ulong) override;

  virtual const Data & operator [] (const ulong) const override;

  SortableVector() = default;

  SortableVector(const ulong);

  SortableVector(const TraversableContainer<Data> &);

  SortableVector(MappableContainer<Data> &&);

  SortableVector(const SortableVector<Data> &);

  SortableVector(SortableVector<Data> &&);

  virtual ~SortableVector() = default;

  using typename SortableLinearContainer<Data>::Sort;

  SortableVector & operator = (const SortableVector<Data> &);

  SortableVector & operator = (SortableVector<Data> &&);

  virtual Data & Front() override;

  virtual Data & Back() override;

  virtual const Data & Front() const override;

  virtual const Data & Back() const override;

protected:

};
}

#include "vector.cpp"
#endif

