#include "heapvec.hpp"

namespace lasd {
template <typename Data>
HeapVec<Data>::HeapVec() {
    elements = nullptr; 
    size = 0;
}




template <typename Data>
HeapVec<Data>::HeapVec(MappableContainer<Data>&& m) : SortableVector<Data>(std::move(m)) {
 
    if (!IsHeap()) {
        Heapify();
    }
}




template <typename Data>
HeapVec<Data>::HeapVec(const TraversableContainer<Data>& t) : SortableVector<Data>(t) { 

    if (!IsHeap()) {
        Heapify();

    }
}




template <typename Data>
HeapVec<Data>::HeapVec(const HeapVec<Data>& h) : SortableVector<Data>(h) {
}




template <typename Data>
HeapVec<Data>::HeapVec(HeapVec<Data>&& h) noexcept : SortableVector<Data>(std::move(h)) {}




template <typename Data>
HeapVec<Data>::~HeapVec() {
    Clear();
}



template <typename Data>
const Data& HeapVec<Data>::operator[](const ulong index) const {
    if (index >= size) {
        throw std::out_of_range("The index is out of range");
    }
    return elements[index];
}

template <typename Data>
Data& HeapVec<Data>::operator[](const ulong index) {
    if (index >= size) {
        throw std::out_of_range("The index is out of range");
    }
    return elements[index];
}




template <typename Data>
bool HeapVec<Data>::operator==(const HeapVec<Data>& h) const noexcept {
    if (size != h.size) {
        return false;
    }
    if (!IsHeap() || !h.IsHeap()) {
        return false;
    }
    for (ulong i = 0; i < size; i++) {
        if (elements[i] != h.elements[i]) {
            return false;
        }
    }
    return true;
}





template <typename Data>
HeapVec<Data>& HeapVec<Data>::operator=(const HeapVec<Data>& h) {

    if (this != &h) {
        delete[] elements;
        size = h.size;
        elements = new Data[size];
        for (ulong i = 0; i < size; i++) {
            elements[i] = h.elements[i];
        }
    }
    return *this;

}




template <typename Data>
HeapVec<Data>& HeapVec<Data>::operator=(HeapVec<Data>&& h) noexcept {
    if(this != &h) {
        std::swap(elements, h.elements);
        std::swap(size, h.size);
    }
    return *this;
}




template <typename Data>
bool HeapVec<Data>::operator!=(const HeapVec<Data>& h) const noexcept {
    return !(*this == h);

}




template <typename Data>
void HeapVec<Data>::Heapify() noexcept {
    if (size < 2) {
        return;
    }
    for (long i = size / 2 - 1; i >= 0; i--) {
        Heapify(i, size);
    }
}




template <typename Data>
void HeapVec<Data>::Heapify(ulong idx, ulong size) noexcept {

    if (size == 0) {
        return;
    }

    ulong in = idx;
    ulong left = 2 * idx + 1;
    ulong right = 2 * idx + 2;

    if (left < size && elements[left] > elements[in]) {
        in = left;
    }
    if (right < size && elements[right] > elements[in]) {
        in = right;
    }
    if (in != idx) {
        std::swap(elements[idx], elements[in]);
        Heapify(in, size);
    }
}





template <typename Data>
bool HeapVec<Data>::IsHeap() const noexcept {
    if (size < 2) {
        return true;
    } 

    for (ulong i = 0; i <= (size/2) - 1 ; i++) {
        ulong left = 2 * i + 1;
        ulong right = 2 * i + 2;

        if (left < size && elements[i] < elements[left]) {
            return false;
        }
        if (right < size && elements[i] < elements[right]) {
            return false;
        }
    }

    return true;
}




template <typename Data>
void HeapVec<Data>::Sort() {
    if (size == 0) {
        return;

    }
    Heapify();
    for (ulong i = size - 1; i > 0; i--) {
        std::swap(elements[0], elements[i]);
        Heapify(0, i);
    }


}





template <typename Data>
const Data& HeapVec<Data>::Front() const {
    if (size == 0) {
        throw std::out_of_range("The Heap is empty");
    }
    return elements[0];
}





template <typename Data>
const Data& HeapVec<Data>::Back() const {
    if (size == 0) {
        throw std::out_of_range("The Heap is empty");
    }
    return elements[size - 1];
}




template <typename Data>
void HeapVec<Data>::Clear() {
    delete[] elements;
    elements = nullptr;
    size = 0;



}
}
