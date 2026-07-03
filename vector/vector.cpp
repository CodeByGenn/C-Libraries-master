namespace lasd {

template <typename Data>
Vector<Data>::Vector() :  elements(nullptr) {
    size = 0;
}


template <typename Data>
Vector<Data>::Vector(const ulong x) {

size = x;
elements = new Data[x]();
};


template <typename Data>
Vector<Data>::Vector(const TraversableContainer<Data> & tC) : Vector(tC.Size()) {

ulong x{0};
tC.Traverse([this, &x](const Data & data){elements[x] = data; x++;});
};




template <typename Data>
Vector<Data>::Vector(MappableContainer<Data> && tC) : Vector(tC.Size()) {

ulong x{0};
tC.Map([this, &x](Data & data){elements[x] = std::move(data); x++;});
};




template <typename Data>
Vector<Data>::Vector(const Vector & vec) : Vector(vec.Size()) {

    for(ulong i = 0; i<vec.Size(); i++) {
        elements[i] = vec.elements[i];
    }
};





template <typename Data>
Vector<Data>::Vector(Vector && vec) noexcept {
    elements = nullptr;
    size = 0;
    std::swap(size, vec.size);
    std::swap(elements, vec.elements);
    
};




template <typename Data>
Vector<Data>::~Vector() {

    delete[] elements;
    size = 0;
};




template <typename Data>
Vector<Data> & Vector<Data>::operator=(Vector<Data> && vec) noexcept {
    if(this != &vec) {

        std::swap(elements, vec.elements);
        std::swap(size, vec.size);
        
    }
    return *this;
};




template <typename Data>
Vector<Data> & Vector<Data>::operator = (const Vector<Data> & vec) noexcept {
    if(this == &vec) {
        return *this;
    }

    if(size != vec.size) {
        delete[] elements;
        size = vec.size;
        elements = new Data[size]();
    }
    for(ulong i = 0; i<size; i++) {
        elements[i] = vec.elements[i];
    }
    return *this;

}




template <typename Data>
bool Vector<Data>::operator == (const Vector & vec) const noexcept {

    if(size != vec.size) {
        return false;
    }
       
    for(ulong i = 0; i<size; i++)
        if(elements[i] != vec.elements[i]) {
            return false;
        }
    return true;
};




template <typename Data>
bool Vector<Data>::operator != (const Vector & vec) const noexcept {
    return !((*this) == vec);
};




template <typename Data>
Data & Vector<Data>::operator[](const ulong x) {

    if(x >= size) {
        throw std::out_of_range(" The index is out of range");
    }

    return elements[x];
};




template <typename Data>
Data & SortableVector<Data>::operator [] (const ulong x) {

    if(x>= size) {
        throw std::out_of_range(" The index is out of range");
    }

    return this->elements[x];
};




template <typename Data>
const Data & Vector<Data>::operator [] (const ulong x) const {

    if(x>= size) {
        throw std::out_of_range(" The index is out of range");
    }
    return elements[x];
};




template <typename Data>
const Data & SortableVector<Data>::operator [] (const ulong x) const {

    if(x >= size) {
        throw std::out_of_range(" The index is out of range");
    }

    return this->elements[x];
};




template <typename Data>
inline void Vector<Data>::Resize(const ulong size1) {
    
    if(size1 == size) {
        return;
    } 
    
    if(size1 == 0) {
        Clear();
        return;
    }
    
    Data* temp = new Data[size1]();
    if(elements != nullptr) { 
        ulong minimo = (size < size1) ? size : size1;

        for(ulong i = 0; i < minimo; i++) {
            temp[i] = std::move(elements[i]);
        }
        delete[] elements;
    }
    elements = temp;
    size = size1;
};




template <typename Data>
Data & Vector<Data>::Front() {
    if(size == 0) {
        throw std::length_error("The vector is empty");
    } 
    return (*this)[0];
};

template <typename Data>
const Data & Vector<Data>::Front() const {
    if(size == 0) {
        throw std::length_error("The vector is empty");
    }
    return (*this)[0];
};





template <typename Data>
Data & SortableVector<Data>::Front() {
if(size == 0) {
        throw std::length_error("The vector is empty");
} 
    return (*this)[0];
};





template <typename Data>
const Data & SortableVector<Data>::Front() const {
    if(size == 0) {
        throw std::length_error("The vector is empty");
    } 
    return (*this)[0];
};




template <typename Data>
Data & Vector<Data>::Back() {
    if(size == 0) {
        throw std::length_error("The vector is empty");
    } 
    return (*this)[size-1];
};




template <typename Data>
const Data & Vector<Data>::Back() const {
    if(size == 0) {
        throw std::length_error("The vector is empty");
    } 
    return (*this)[size-1];
};




template <typename Data>
Data & SortableVector<Data>::Back() {
    if(size == 0) {
        throw std::length_error("The vector is empty");
    } 
    return (*this)[size-1];
};




template <typename Data>
const Data & SortableVector<Data>::Back() const {
    if(size == 0) {
        throw std::length_error("The vector is empty");
    } 
    return (*this)[size-1];
};




template <typename Data>
void Vector<Data>::Clear() {
    delete[] elements;
    elements = nullptr;
    size = 0;
}


template <typename Data>
SortableVector<Data>::SortableVector(const ulong i) : Vector<Data>::Vector(i) {};



template <typename Data>
SortableVector<Data>::SortableVector(const TraversableContainer<Data> & tC) : Vector<Data>::Vector(tC) {};



template <typename Data>
SortableVector<Data>::SortableVector(MappableContainer<Data> && mC) : Vector<Data>::Vector(std::move(mC)) {};



template <typename Data>
SortableVector<Data>::SortableVector(const SortableVector<Data> & sV) : Vector<Data>::Vector(sV) {};




template <typename Data>
SortableVector<Data>::SortableVector(SortableVector<Data> && sV) : Vector<Data>::Vector(std::move(sV)) {};




template <typename Data>
SortableVector<Data> & SortableVector<Data>::operator = (const SortableVector<Data> & sV) {
    Vector<Data>::operator=(sV);
    return *this;
}




template <typename Data>
SortableVector<Data> & SortableVector<Data>::operator = (SortableVector<Data> && sV) {
    Vector<Data>::operator=(std::move(sV));
    return *this;
}
}
