namespace lasd {

    template<typename Data>
    void SortableLinearContainer<Data>::SelectionSort() noexcept {

        for(ulong i = 0; i < size - 1; i++) {
        ulong minInd = i;
        for(ulong j = i + 1; j < size; j++) {  
            if((*this)[j] < (*this)[minInd]){
                minInd = j;
            }
        }
        if(minInd != i) {
            auto& elemI = operator[](i);
            auto& elemMin = operator[](minInd);
            std::swap(elemI, elemMin);
    }
}
}


template<typename Data>
void SortableLinearContainer<Data>::Sort() {
    SelectionSort();
}


template <typename Data>
bool LinearContainer<Data>::operator!=(const LinearContainer & Lc) const noexcept {
    return !((*this) == Lc);
}


template <typename Data>
bool LinearContainer<Data>::operator==(const LinearContainer & Lc) const noexcept {
    if(size != Lc.size){
        return false;
    }

    for(ulong i = 0; i < size; i++){
         if((*this)[i] != Lc[i]) {
            return false;
        }
    }
        return true;
}



template <typename Data>
const Data & LinearContainer<Data>::Back() const {
    if(size == 0) {
        throw std::length_error("The structure is empty");
    }
    return (*this)[size-1];
}


template <typename Data>
const Data & LinearContainer<Data>::Front() const {
    if(size == 0) {

        throw std::length_error("The structure is empty");
    }
    return (*this)[0];
}

template <typename Data>
void LinearContainer<Data>::PostOrderTraverse(TraverseFun Tf) const {
    for(long i = this->Size() - 1; i >= 0; i--) {

        Tf((*this)[i]);
    }      
}


template <typename Data>
void LinearContainer<Data>::PreOrderTraverse(TraverseFun Tf) const {
    for(ulong i = 0; i < this->Size(); i++){

        Tf((*this)[i]);
    }   
}


template <typename Data>
void LinearContainer<Data>::Traverse(TraverseFun Tf) const {

    PreOrderTraverse(Tf);
}


template <typename Data>
Data & MutableLinearContainer<Data>::Back() {
    if(size == 0) {
        
        throw std::length_error("The structure is empty");
    }
    return (*this)[size-1];
}

template <typename Data>
Data & MutableLinearContainer<Data>::Front() {
    if(size == 0) {
        throw std::length_error("The structure is empty");
    }
    
    return (*this)[0];
}


template<typename Data>
void MutableLinearContainer<Data>::PreOrderMap(MapFun Mf) {
    for(ulong i = 0; i < this->Size(); i++){

        Mf((*this)[i]);
    }
        
}

template<typename Data>
void MutableLinearContainer<Data>::Map(MapFun Mf) {

    PreOrderMap(Mf);
}


template<typename Data>
void MutableLinearContainer<Data>::PostOrderMap(MapFun Mf) {
    for(long i = this->Size() - 1; i >= 0; i--) {

         Mf((*this)[i]);
    }
}
}

