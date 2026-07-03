
namespace lasd {

template <typename Data>
PQHeap<Data>::PQHeap() {

    capacity = 0;
    size = 0;
    elements = nullptr;
}




template <typename Data>
PQHeap<Data>::PQHeap(MappableContainer<Data> &&m) {
    size = m.Size();
    capacity = size;
    elements = (size > 0) ? new Data[size]() : nullptr;
    ulong i = 0;
    m.Map([this, &i](Data & data) {
        elements[i++] = std::move(data);
    });

    if(!this->IsHeap()) {
        this->Heapify();
    }
    Resize(size);
}





template <typename Data>
PQHeap<Data>::PQHeap(const TraversableContainer<Data> &t) {

    size = t.Size();
    capacity = size;
    elements = (size > 0) ? new Data[size]() : nullptr;
    ulong i = 0;
    t.Traverse([this, &i](const Data & data) {
        elements[i++] = data;
    });
    if(!this->IsHeap()) {
        this->Heapify();
    }
    Resize(size);
}




template <typename Data>
PQHeap<Data>::PQHeap(const PQHeap<Data> &p) {
    size = p.size;
    capacity = p.capacity;

    elements = (size > 0) ? new Data[size] : nullptr;
    for(ulong i = 0; i < size; i++) {
        elements[i] = p.elements[i];
    }
}




template <typename Data>
PQHeap<Data>::PQHeap(PQHeap<Data> &&p) noexcept {
    std::swap(size, p.size);
    std::swap(elements, p.elements);
    std::swap(capacity, p.capacity);

}




template <typename Data>
PQHeap<Data>::~PQHeap() {
    delete[] elements;
    elements = nullptr;
    size = 0;
    capacity = 0;
}




template <typename Data>
PQHeap<Data>& PQHeap<Data>::operator=(const PQHeap<Data>& p) {
    if (this == &p) {
        return *this;
    }

    delete[] elements; 
    size = p.size;
    capacity = p.capacity;
    elements = new Data[size];
    for (ulong i = 0; i < size; i++) {
        elements[i] = p.elements[i];
    }
    return *this;
}




template <typename Data>
const Data& PQHeap<Data>::operator[](ulong i) const {
    if (i >= size) {
        throw std::out_of_range("Index out of range");
    }
    return elements[i];
}





template <typename Data>
bool PQHeap<Data>::operator==(const PQHeap<Data> &p) const noexcept {

    if (size != p.size) {
        return false;
    }

    for (ulong i = 0; i < size; i++) {

        if (elements[i] != p.elements[i]) {
            return false;
        } 
        }
        return true;
    }
    



template <typename Data>
bool PQHeap<Data>::operator!=(const PQHeap<Data> &p) const noexcept {
        return !(*this == p);
    }




template <typename Data>
PQHeap<Data>& PQHeap<Data>::operator=(PQHeap<Data>&& p) noexcept {
    if (this == &p) {
        return *this;
    }
    std::swap(size, p.size);
    std::swap(elements, p.elements);
    std::swap(capacity, p.capacity);
    return *this;
}




template <typename Data>
void PQHeap<Data>::HeapifyUp(ulong idx) noexcept {
    while (idx > 0) {
        ulong genitore = (idx - 1) / 2;
        if (elements[genitore] < elements[idx]) {
            std::swap(elements[genitore], elements[idx]);
            idx = genitore;
        } else {
            break;
        }
    }
}





template <typename Data>
const Data& PQHeap<Data>::Tip() const {
    if(size == 0) {
        throw std::length_error("PQ is empty");
    }
    return elements[0];
}





template <typename Data>
void PQHeap<Data>::RemoveTip() {
    if(size == 0) {
        throw std::length_error("PQ is empty");
    }
    elements[0] = elements[size - 1];
    Resize(--size);
    Heapify();
}




template <typename Data>
Data PQHeap<Data>::TipNRemove() {
    if(size == 0) {
        throw std::length_error("PQ is empty");
    }
    Data tip = elements[0];
    RemoveTip();
    return tip;
}





template <typename Data>
void PQHeap<Data>::Insert(const Data &data) {

    if(size >= capacity) {
        Resize(size);
    }
    Data* newElements = new Data[size + 1];

    for(ulong i = 0; i < size; i++) {
        newElements[i] = elements[i];
    }
    newElements[size] = data;
    delete[] elements;
    elements = newElements;
    Resize(++size);
    HeapifyUp(size-1);
}




template <typename Data>
void PQHeap<Data>::Insert(Data &&data) {

    if(size >= capacity) {
        Resize(size);
    }
    Data* newElements = new Data[size + 1];

    for(ulong i = 0; i < size; i++) {
        newElements[i] = std::move(elements[i]);
    }
    newElements[size] = std::move(data);
    delete[] elements;
    elements = newElements;
    Resize(++size);
    HeapifyUp(size-1);
}




template <typename Data>
void PQHeap<Data>::Resize(const ulong newS) {
  if (newS == 0) {
    Clear();
    return;
  }
  if (newS == size) {
    return;
  } 

  
  ulong oldCap = capacity;
  size = newS;

  ulong newC = oldCap;
  if (oldCap == 0) {
    newC = size;                 
  }
  else if (size > oldCap) {
    newC = size;                  
  }
  else if (size >= oldCap * 0.8) {
    newC = oldCap * 2;            
  }
  else if (size <= oldCap * 0.2 && oldCap > 1) {
    newC = oldCap / 2;          
  }

  
  Data* newElements = new Data[newC];
  ulong toCopy = std::min(size, oldCap);
  for (ulong i = 0; i < toCopy; i++)
    newElements[i] = elements[i];

  delete[] elements;
  elements  = newElements;
  capacity  = newC;
}




template <typename Data>
const Data& PQHeap<Data>::Front() const {
    if(size == 0) {
        throw std::length_error("PQ is empty");
    }
    return elements[0];
}




template <typename Data>
const Data& PQHeap<Data>::Back() const {
    if(size == 0) {
        throw std::length_error("PQ is empty");
    }
    return elements[size - 1];
}




template <typename Data>
void PQHeap<Data>::Change(ulong i, const Data &data) {
    if(size == 0) {
        throw std::length_error("PQ is empty");
    }
    elements[i] = data;
    if(i > 0 && elements[(i-1)/2] < elements[i]) {
        HeapifyUp(i);
    } else {
        Heapify();
    }
}




template <typename Data>
void PQHeap<Data>::Change(ulong i, Data &&data) {
    if(size == 0) {
        throw std::length_error("PQ is empty");
    }
    elements[i] = std::move(data);
    if(i > 0 && elements[(i-1)/2] < elements[i]) {
        HeapifyUp(i);
    } else {
        Heapify();
    }
}




template <typename Data>
void PQHeap<Data>::Clear() {
    delete[] elements;
    elements = nullptr;
    size = 0;
    capacity = 0;
}
}