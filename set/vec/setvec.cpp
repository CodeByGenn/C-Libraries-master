namespace lasd {

   template<typename Data>
   SetVec<Data>::SetVec() {

    elements = new Data[1]();
    size = 0;
    first = last = 0;
    capacity = 1;
   }




template <typename Data>
SetVec<Data>::SetVec(const TraversableContainer<Data>& tC) {

    capacity = tC.Size();
    elements = new Data[capacity]();
    last = 0;
    first = 0;
    size = 0;
    tC.Traverse([this](const Data& data) {
        this->Insert(data);
    });
}




template <typename Data>
SetVec<Data>::SetVec(MappableContainer<Data>&& mC) {

    capacity = mC.Size();
    elements = new Data[capacity]();
    first = 0;
    last = 0;
    size = 0;
    mC.Map([this](const Data& data) {
        this->Insert(data);
    });
}




template <typename Data>
SetVec<Data>::SetVec(const SetVec& sV) {

    elements = new Data[sV.capacity]();
    this->capacity = sV.capacity;
    this->size = 0;
    this->first = 0;
    this->last = 0;

    for (ulong i = 0; i < sV.size; i++) {
        Insert(sV[i]); 
    }
    this->first = sV.first;
    this->last = sV.last;
}




template <typename Data>
SetVec<Data>::SetVec(SetVec&& sV) {

    std::swap(size, sV.size);
    std::swap(elements, sV.elements);
    std::swap(first, sV.first);
    std::swap(last, sV.last);
    std::swap(capacity, sV.capacity);
    
}




template <typename Data>
SetVec<Data>::~SetVec() {

    delete[] elements;
    size = 0;
    last = 0;
    first = 0;
    capacity = 1;
}




template <typename Data>
SetVec<Data>& SetVec<Data>::operator = (const SetVec& sV) {
    if (*this == sV) {
        return *this;
    }

    this->Clear();
    this->capacity = sV.capacity;
    this->size = 0;
    for (ulong i = 0; i < sV.size; i++) {
        this->Insert(sV[i]); 
    }
    return *this;
}




template <typename Data>
SetVec<Data>& SetVec<Data>::operator = (SetVec&& sV) {
    if (*this == sV) {
        return *this;
    }
    std::swap(size, sV.size);
    std::swap(last, sV.last);
    std::swap(first, sV.first);
    std::swap(capacity, sV.capacity);
    std::swap(elements, sV.elements);
    return *this;
}




template<typename Data>
bool SetVec<Data>::operator == (const SetVec& sV) const noexcept {
    if (size != sV.size) {
        return false;
    } 

    for (ulong i = 0; i < size; i++) {
        if ((*this)[i] != sV[i]) {
            return false;
        }
    }
    return true;
}

template <typename Data>
bool SetVec<Data>::operator != (const SetVec& sV) const noexcept {
    return !(*this == sV);
}




template <typename Data>
void SetVec<Data>::Resize(const ulong size2) {

    if(size2 == 0) {
        Clear();
        return;
    }

    ulong capacity2 = capacity;

    if (size >= 0.8 * capacity) {
        capacity2 = capacity * 2;

    } else if (size <= 0.2 * capacity && capacity > 1) {
        capacity2 = capacity / 2;
    }
    else {
        return;
    }

    
    Data* elements2 = new Data[capacity2];

    for (ulong i = 0; i < size; i++) {
        elements2[i] = elements[(first + i) % capacity];
    }
    delete[] elements;

    capacity = capacity2;
    elements = elements2;
    first = 0;
    last = (size > 0) ? size - 1 : 0;
}




template <typename Data>
ulong SetVec<Data>::BinarySearch(const Data& data) const {

    long right = size - 1;
    long left = 0;
    
    while (left <= right) {

        long mid = left + (right - left) / 2;
        ulong index = (first + mid) % capacity;
        if (elements[index] == data) {

            return mid; 
        }
         else if (elements[index] < data) {

            left = mid + 1;
        }
         else {

            right = mid - 1;
        }
    }
    return left;
}




template <typename Data>
bool SetVec<Data>::Insert(const Data& data) {

    if (size >= capacity){
        Resize(capacity * 2);
    } 

    ulong idx = BinarySearch(data);
    if (idx < size && elements[(first + idx) % capacity] == data) {
        return false; 
    }
    for (long j = size - 1; j >= static_cast<long>(idx); j--) {

        elements[(first + j + 1) % capacity] = elements[(first + j) % capacity];
    }
        
    elements[(first + idx) % capacity] = data;

    size++;
    last = (first + size - 1) % capacity;
    return true;
}




template <typename Data>
bool SetVec<Data>::Insert(Data&& data) {

    if (size >= capacity) {
        Resize(capacity * 2);
    }

    ulong x = BinarySearch(data);
    if (x < size && elements[(first + x) % capacity] == data) {
        return false; 
    }

    for (long i = size - 1; i >= static_cast<long>(x); i--) {
        elements[(first + i + 1) % capacity] = std::move(elements[(first + i) % capacity]);
    }

    elements[(first + x) % capacity] = std::move(data);
    size++;
    last = (first + size - 1) % capacity;
    return true;
}




template <typename Data>
bool SetVec<Data>::Remove(const Data& data) {

    if (size == 0) {
        return false;
    } 

    ulong idx = BinarySearch(data);
    if (idx == size || elements[(first + idx) % capacity] != data) {
        return false; 
    }

    for (ulong j = idx; j < size - 1; j++) {
        elements[(first + j) % capacity] = std::move(elements[(first + j + 1) % capacity]);
    }

    size--;
    last = (first + size - 1 + capacity) % capacity;
    
    Resize(capacity);

    if (size == 0) {
        first = last = 0;
    } 

    return true;
}

template <typename Data>
const Data& SetVec<Data>::Max() const {
    if (size == 0) {
        throw std::length_error("The setVec is empty");
    }

    const Data* max = &elements[first]; 
    for (ulong i = 1; i < size; i++) {

        ulong index = (first + i) % capacity;

        if (elements[index] > *max) {
            max = &elements[index];
        }
    }

    return *max;
}




template <typename Data>
Data SetVec<Data>::MaxNRemove() {
    if (size == 0) {
        throw std::length_error("The setVec is empty");
    } 
    Data max = Max();
    Remove(max);
    return max;
}




template <typename Data>
void SetVec<Data>::RemoveMax() {

    if (size == 0) {
        throw std::length_error("The setVec is empty");
    } 
    Remove(Max());
}






template <typename Data>
const Data& SetVec<Data>::Min() const {

    if (size == 0) {
        throw std::length_error("The setVec is empty");
    }

    const Data* minimo = &elements[first];

    for (ulong i = 1; i < size; i++) {

        ulong index = (first + i) % capacity;
        if (elements[index] < *minimo) {

            minimo = &elements[index];
        }

    }
    return *minimo;
}




template <typename Data>
Data SetVec<Data>::MinNRemove() {
    if (size == 0){
         throw std::length_error("The setVec is empty");
    }

    Data minimo = Min();
    Remove(minimo);
    return minimo;
}




template <typename Data>
void SetVec<Data>::RemoveMin() {
    if (size == 0) {

        throw std::length_error("The setVec is empty");
    }

    Remove(Min());
}




template <typename Data>
const Data& SetVec<Data>::Successor(const Data& data) const {
    if (size == 0) {
        throw std::length_error("The setVec is empty");
    } 
    ulong idx = BinarySearch(data);

    if (idx == size) {
        throw std::length_error("The successor has not been found");
    }

    if (elements[(first + idx) % capacity] == data) {
        if (idx + 1 == size) {

            throw std::length_error("The successor has not been found");
        }

        return elements[(first + idx + 1) % capacity];
    }
    return elements[(first + idx) % capacity];
}




template <typename Data>
void SetVec<Data>::RemoveSuccessor(const Data& data) {
    Remove(Successor(data));
}



template <typename Data>
Data SetVec<Data>::SuccessorNRemove(const Data& data) {

    Data current = Successor(data);
    Remove(current);
    return current;
}






template <typename Data>
const Data& SetVec<Data>::Predecessor(const Data& data) const {
    if (size == 0) {
        throw std::length_error("The setVec is empty");
    } 
    ulong idx = BinarySearch(data);
    if (idx == 0) {
        throw std::length_error("The predecessor has not been found");
    }

    return elements[(first + idx - 1) % capacity];
}




template <typename Data>
void SetVec<Data>::RemovePredecessor(const Data& data) {
    Remove(Predecessor(data));
}





template <typename Data>
Data SetVec<Data>::PredecessorNRemove(const Data& data) {
    Data current = Predecessor(data);
    Remove(current);
    return current;
}




template <typename Data>
void SetVec<Data>::Traverse(TraverseFun Tf) const {
    Vector<Data>::Traverse(Tf);
  
}




template <typename Data>
void SetVec<Data>::PreOrderTraverse(TraverseFun Tf) const {
    Vector<Data>::PreOrderTraverse(Tf);
}




template <typename Data>
void SetVec<Data>::PostOrderTraverse(TraverseFun Tf) const {
    Vector<Data>::PostOrderTraverse(Tf);

}




template <typename Data>
const Data& SetVec<Data>::operator[](const ulong x) const {

    if(size == 0) {
        throw std::length_error(" The setVec is empty");
    }

    if (x >= size) 
        throw std::out_of_range("The index is out of range in setVec");
    
    return elements[(first + x) % capacity];
}




template <typename Data>
bool SetVec<Data>::Exists(const Data& data) const noexcept {

    ulong x = BinarySearch(data);
    return (x < size && elements[(first + x) % capacity] == data);
}



template <typename Data>
const Data& SetVec<Data>::Front() const  {
    if (size == 0) {
        throw std::length_error("The setVec is empty");
    }
    return (*this)[0];
}





template <typename Data>
const Data& SetVec<Data>::Back() const {
    if (size == 0) {
        throw std::length_error("The setVec is empty");
    }
    return (*this)[size - 1];
}




template <typename Data>
void SetVec<Data>::Clear() {
    delete[] elements;
    capacity = 1;
    elements = new Data[capacity]();
    last = 0;
    first = 0;
    size = 0;
   
}
}
