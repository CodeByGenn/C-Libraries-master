
#ifndef PQHEAP_HPP
#define PQHEAP_HPP



#include "../pq.hpp"
#include "../../heap/vec/heapvec.hpp"

namespace lasd {

template <typename Data>
class PQHeap : virtual public PQ<Data>, virtual protected HeapVec<Data> { 
  
private:


protected:

  using Container::size;

  using HeapVec<Data>::elements;

  using HeapVec<Data>::Heapify;




public:

  PQHeap(); 
 
  PQHeap (const TraversableContainer<Data>&);

  PQHeap (MappableContainer<Data>&&);

  PQHeap (const PQHeap<Data>&);

  PQHeap (PQHeap<Data>&&) noexcept;

  virtual ~PQHeap();

  PQHeap<Data> & operator=(const PQHeap<Data>&);
  
  PQHeap<Data> & operator=(PQHeap<Data>&&) noexcept;

  virtual const Data& operator[] (const ulong) const override;

  bool operator==(const PQHeap<Data>&) const noexcept;

  bool operator!=(const PQHeap<Data>&) const noexcept; 

  virtual const Data& Tip() const override; 

  virtual void RemoveTip() override; 
  
  virtual Data TipNRemove() override; 

  virtual void Insert(const Data& ) override;

  virtual void Insert(Data&& ) override; 

  virtual void Resize(const ulong) override;

  virtual void Change(ulong, const Data& data ) override; 

  virtual void Change(ulong, Data&& ) override;

  virtual void Clear() override;

  virtual const Data& Front() const override; 
  
  virtual const Data& Back() const override; 
  
  using HeapVec<Data>::IsHeap;

  


protected:

  ulong capacity{0};

  void HeapifyUp(ulong) noexcept;



};
}

#include "pqheap.cpp"
#endif
