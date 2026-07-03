namespace lasd {

  template <typename Data>
  SetLst<Data>::SetLst() {
    size = 0;
    head = nullptr;
    tail = nullptr;
    
  }

  template <typename Data>
  SetLst<Data>::SetLst(MappableContainer<Data> && mc) {

    size = 0;
    head = nullptr;
    tail = nullptr;
    
    mc.Map([this](Data & data) {
      this->Insert(data);
    });
  };


  template <typename Data>
  SetLst<Data>::SetLst(const TraversableContainer<Data> & tc) {

    size = 0;
    head = nullptr;
    tail = nullptr;
    tc.Traverse([this](const Data & data) {
      this->Insert(data);
    });
  };


  template<typename Data>
  SetLst<Data>::SetLst(SetLst<Data> && sl) : SetLst<Data>() {
    size = 0;
    head = nullptr;
    tail = nullptr;

    std::swap(head, sl.head);
    std::swap(tail, sl.tail);
    std::swap(size, sl.size);
  }


  template<typename Data>
  SetLst<Data>::SetLst(const SetLst<Data> & sl) : SetLst<Data>() {
    size = 0;
    head = nullptr;
    tail = nullptr;
    
    sl.Traverse([this](const Data & data){
      this->Insert(data);
    });
  };


  template<typename Data>
  SetLst<Data>::~SetLst() {

    Node* current = head;
    while (current != nullptr) {
      Node* temp = current;
      current = current->next;
      delete temp;
    }
    tail = nullptr;
    head = nullptr;
    size = 0;
  }

  
  template<typename Data>
  SetLst<Data> & SetLst<Data>::operator = (const SetLst & l) {

    if(this == &l) {
      return (*this);
    }

    else{
      Clear();
      l.Traverse([this](const Data & data) {
        this->Insert(data);
      });
    }

    return *this;
  };



template<typename Data>
SetLst<Data>& SetLst<Data>::operator = (SetLst&& l) {

    if(this != &l) {
      Clear();

      std::swap(head, l.head);
      std::swap(tail, l.tail);
      std::swap(size, l.size);
    }
    return *this;
  }





template<typename Data>
bool SetLst<Data>::operator == (const SetLst& l) const noexcept {
    if(size != l.size) {
        return false;
    }

    Node* current = head;
    while(current != nullptr) {
        if(!l.Exists(current->value)) {
            return false;
        }
        current = current->next;
    }

    Node* current2= l.head;
    while(current2 != nullptr) {
        if(!this->Exists(current2->value)) {
            return false;
        }
        current2 = current2->next;
    }

    return true;
  }






  template<typename Data>
  bool SetLst<Data>::operator != (const SetLst & sl) const noexcept {
    return ! ((*this) == sl);
  };




template<typename Data>
const Data & SetLst<Data>::Max() const {
  if(size == 0) {
    throw std::length_error("The list is empty");
  }
  const Data* max = &(*this)[0];
  for (ulong i = 1; i < size; ++i) {
    if ((*this)[i] > *max) {
      max = &(*this)[i];
    }
  }
  return *max;
}

  template<typename Data>
  void SetLst<Data>:: Traverse(TraverseFun Tf) const {

    List<Data>::Traverse(Tf);

    }




  template<typename Data>
  void SetLst<Data>::PreOrderTraverse(TraverseFun Tf) const {

    List<Data>::PreOrderTraverse(Tf);

  }




  template<typename Data>
  void SetLst<Data>::PostOrderTraverse(TraverseFun Tf) const {

    List<Data>::PostOrderTraverse(Tf);

  }




  template<typename Data>
  const Data & SetLst<Data>::Back() const {

    if(size == 0) {
      throw std::length_error("The list is empty");
    }

    return head->value;
  }




  template<typename Data>
  const Data & SetLst<Data>::Front() const {

    if(size == 0) {
      throw std::length_error("The list is empty");
    }

    return tail->value;
  }






  template<typename Data>
  const Data & SetLst<Data>::Min() const {
    if(size == 0) {
      throw std::length_error("The list is empty");
    }
      
    return (*this)[0];
  }




  template<typename Data>
  void SetLst<Data>::RemoveMin() {
    Data min = Min();
    Remove(min);
  }




  template<typename Data>
  Data SetLst<Data>::MinNRemove() {
    Data dataMin = Min();
    Remove(dataMin);
    return dataMin;
  }




  template<typename Data>
  void SetLst<Data>::RemoveMax() {
    Remove(Max());
  }




  template<typename Data>
  Data SetLst<Data>::MaxNRemove() {
    Data dataMax = Max();
    Remove(dataMax);
    return dataMax;
  }




  template<typename Data>
  const Data & SetLst<Data>::SuccessorBinary(const Data & data) const {
    ulong i = BinarySearch(data);
    if (i < size && (*this)[i] == data) {
      i++;
    }

    if (i >= size){
      throw std::length_error("Successor has not been found");
    }

    return (*this)[i];
  }  




  template<typename Data>
  const Data & SetLst<Data>::PredecessorBinary(const Data & data) const {
    ulong i = BinarySearch(data);
    if(i == 0) {
      throw std::length_error("Predecessor has not been found");
    }

    return (*this)[i-1];
  }  




  template<typename Data>
  const Data & SetLst<Data>::Predecessor(const Data & data) const {
    return (PredecessorBinary(data));
  }  




  template<typename Data>
  const Data & SetLst<Data>::Successor(const Data & data) const {
    return (SuccessorBinary(data));
  }  




  template<typename Data>
  void SetLst<Data>::RemovePredecessor(const Data & data) {
    Data da = Predecessor(data);
    Remove(da);
  }




  template<typename Data>
  Data SetLst<Data>::PredecessorNRemove(const Data & data) {
    Data da = Predecessor(data);
    Remove(da);
    return da;
  }




  template<typename Data>
  void SetLst<Data>::RemoveSuccessor(const Data & data) {
    Data da = Successor(data);
    Remove(da);
  }




  template<typename Data>
  Data SetLst<Data>::SuccessorNRemove(const Data & data) {
    Data da = Successor(data);
    Remove(da);
    return da;
  }




  template <typename Data>
  bool SetLst<Data>::Insert(const Data& data) {

    Node* node = new Node(data);

    if (size == 0) {
      head = tail = node;
    } else {

      ulong x = BinarySearch(data);
      if(x < size && (*this)[x] == data) {
        delete node;
        return false;
      }

      Node* current = head;
      Node* prev = nullptr;

      for (ulong i = 0; i < x; ++i) {

        prev = current;
        current = current->next;
      }
      if (prev == nullptr) { 

        node->next = head;
        head = node;
      } else {

        prev->next = node;
        node->next = current;
        if (current == nullptr) 
          tail = node;
      }

    }
    size++;
    return true;
  }

  template <typename Data>
  bool SetLst<Data>::Insert( Data&& data) {

    Node* node = new Node(data);

    if (size == 0) {
      head = tail = node;
    } else {

      ulong x = BinarySearch(data);

      if(x < size && (*this)[x] == data) {
        delete node;
        return false;
      }

      Node* current = head;
      Node* prev = nullptr;

      for (ulong i = 0; i < x; ++i) {

        prev = current;
        current = current->next;
      }
      if (prev == nullptr) { 

        node->next = head;
        head = node;
      } else {

        prev->next = node;
        node->next = current;
        if (current == nullptr) 
          tail = node;
      }

    }
    size++;
    return true;
  }




  template <typename Data>
  const Data& SetLst<Data>::operator[](ulong x) const {

     if(head == nullptr) {
      throw std::length_error("The list is empty");
    }

    if (x >= size) {

      throw std::out_of_range("The Index is out of range");
    }
    
    Node* current = head;
    unsigned long i = 0;
    while (i < x) {
      current = current->next;
      i++;
    }
    return current->value;
  }




  template <typename Data>
  bool SetLst<Data>::Exists(const Data& data) const noexcept {

    Node* temp = head;
    while (temp != nullptr) {

      if (temp->value == data) {

        return true;
      }
      temp = temp->next;
    }
    return false;
  }




  template <typename Data>
  ulong SetLst<Data>::BinarySearch(const Data & data) const {

    if (size == 0) {
      throw std::length_error("The list is empty");
    }

    ulong right = size; 
    ulong left = 0;

    while (left < right) {
      ulong mid = left + (right - left) / 2;
      if ((*this)[mid] < data) {

        left = mid + 1;
      }
        
      else{

        right = mid;
      }
        
    }
    return left; 
  }




  template<typename Data>
  bool SetLst<Data>::Remove(const Data & data) {
    if (head == nullptr) {
      return false;
    }

    if (head->value == data) {

      Node* temp = head;
      head = head->next;
      delete temp;
      if (head == nullptr){

        tail = nullptr;
      }
      size--;
      return true;
    }

    Node* prev = nullptr;
    Node* current = head; 

    while (current!= nullptr && current->value != data) {
      prev = current;
      current = current->next;
    }

    if (current == nullptr) {
      return false;
    }
     
    prev->next = current->next;
    if (current == tail) {
      tail = prev;
    }
    
    delete current;
    size--;
    return true;
  }




  template <typename Data>
  void SetLst<Data>::Clear() {

    Node* current = head;
    while (current != nullptr) {
      Node* temp = current;
      current = current->next;
      delete temp;
    }

    head = nullptr;
    tail = nullptr;
    size = 0;
  }
}



