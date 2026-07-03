
#ifndef HEAPVEC_HPP
#define HEAPVEC_HPP
#include "../heap.hpp"
#include "../../vector/vector.hpp"


namespace lasd {

template <typename Data>
class HeapVec : virtual public Heap<Data>, protected SortableVector<Data> {
  

private:
  
 

protected:

  using Container::size;
  using SortableVector<Data>:: elements;

public:

  HeapVec();

  HeapVec(const TraversableContainer<Data>&);

  HeapVec(MappableContainer<Data>&&);

  HeapVec(const HeapVec<Data>&);

  HeapVec(HeapVec<Data>&&) noexcept;
 
  virtual ~HeapVec();

  HeapVec<Data>& operator = (const HeapVec<Data>&);

  HeapVec<Data>& operator = (HeapVec<Data>&&) noexcept;

  bool operator == (const HeapVec<Data>&) const noexcept;

  virtual const Data& operator[] (const ulong) const override;

  virtual Data& operator[] (const ulong) override;

  bool operator != (const HeapVec<Data>&) const noexcept;

  virtual bool IsHeap() const noexcept override;
 
  virtual void Heapify() noexcept override;

  virtual const Data& Front() const   override;

  virtual const Data& Back() const override;

  virtual void Clear() override;

  virtual void Sort() override;

  using SortableVector<Data>::Resize;

  public:



protected:


void Heapify (ulong, ulong) noexcept;

};
}

#include "heapvec.cpp"
#endif
