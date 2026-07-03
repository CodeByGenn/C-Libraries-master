namespace lasd {

  template <typename Data>
  List<Data>::List() : head(nullptr), tail(nullptr) {size = 0;}

  template <typename Data>
  List<Data>::Node::Node(const Data &data) : value(data), next(nullptr) {}

  template <typename Data>
  List<Data>::Node::Node(Data &&data) : value(std::move(data)), next(nullptr) {}

  template <typename Data>
  List<Data>::Node::Node(const Node &currentNode) : value(currentNode.value), next(nullptr) {}

  template <typename Data>
  List<Data>::Node::Node(Node &&currentNode) : value(std::move(currentNode.value)), next(currentNode.next) {
    currentNode.next = nullptr;
  }

  template <typename Data>
  List<Data>::Node::~Node() {
    next = nullptr;
  }

  template <typename Data>
  bool List<Data>::Node::operator==(const Node &currentNode) const noexcept {
    return (value == currentNode.value) && ((next == nullptr && currentNode.next == nullptr) || 
           ((next != nullptr && currentNode.next != nullptr) && (*next == *currentNode.next)));
  }

  template <typename Data>
  bool List<Data>::Node::operator!=(const Node &currentNode) const noexcept {
    return !((*this) == currentNode);
  }

 
  template <typename Data>
  List<Data>::List(const List<Data> &otherList) {
    size = 0;
    Node *nodePtr = otherList.head;
    while (nodePtr) {
      InsertAtBack(nodePtr->value);
      nodePtr = nodePtr->next;
    }
  }

  template <typename Data>
  List<Data>::List(List &&otherList) {
    std::swap(size, otherList.size);
    std::swap(head, otherList.head);
    std::swap(tail, otherList.tail);
  }

  template <typename Data>
  List<Data>::List(const TraversableContainer<Data> &container) {
    size = 0;
    container.Traverse([this](const Data &currentData) { 
      InsertAtBack(currentData); 
    });
  }

  template <typename Data>
  List<Data>::List(MappableContainer<Data> &&container) {
    size = 0;
    container.Map([this](Data &currentData) { 
      InsertAtBack(std::move(currentData));
    });
  }

  template <typename Data>
  List<Data>::~List() {
    Clear();
  }

  
  template <typename Data>
  bool List<Data>::operator==(const List<Data> &otherList) const noexcept {
    if (size != otherList.size) {
      return false;
    }
    Node *nodePtr1 = head;
    Node *nodePtr2 = otherList.head;
    while (nodePtr1 != nullptr && nodePtr2 != nullptr) {
      if ((*nodePtr1) != (*nodePtr2)) {
        return false;
      }
      nodePtr1 = nodePtr1->next;
      nodePtr2 = nodePtr2->next;
    }
    return true;
  }

  template <typename Data>
  bool List<Data>::operator!=(const List<Data> &otherList) const noexcept {
    return !(*this == otherList);
  }

  template <typename Data>
  List<Data> &List<Data>::operator=(const List<Data> &otherList) noexcept {
    if (this != &otherList) {
      Clear();
      Node *nodePtr = otherList.head;
      while (nodePtr != nullptr) {
        InsertAtBack(nodePtr->value);
        nodePtr = nodePtr->next;
      }
    }
    return *this;
  }

  template <typename Data>
  List<Data> &List<Data>::operator=(List &&otherList) noexcept {
    if (this != &otherList) {
      std::swap(size, otherList.size);
      std::swap(head, otherList.head);
      std::swap(tail, otherList.tail);
    }
    return *this;
  }


  template <typename Data>
  Data &List<Data>::Front() {
    if (size == 0) {
      throw std::length_error("The list is empty");
    }
    return head->value;
  }

  template <typename Data>
  const Data &List<Data>::Front() const {
    if (size == 0) {
      throw std::length_error("The list is empty");
    }
    return head->value;
  }

  template <typename Data>
  Data &List<Data>::Back() {
    if (size == 0) {
      throw std::length_error("The list is empty");
    }
    return tail->value;
  }

  template <typename Data>
  const Data &List<Data>::Back() const {
    if (size == 0) {
      throw std::length_error("The list is empty");
    }
    return tail->value;
  }

  template <typename Data>
  Data &List<Data>::operator[](const ulong index) {

    if (head == nullptr) {
      throw std::length_error("The list is empty");
    }

    if (index >= size) {
      throw std::out_of_range("The index is out of range");
    }
    
    Node *nodePtr = head;
    for (ulong i = 0; i < index; i++){
      nodePtr = nodePtr->next;
    }
    return nodePtr->value;
  }

  template <typename Data>
  const Data &List<Data>::operator[](const ulong index) const {
    if (index >= size) {
      throw std::out_of_range("The index is out of range");
    }
    if (head == nullptr) {
      throw std::length_error("The list is empty");
    }
    Node *nodePtr = head;
    for (ulong i = 0; i < index; i++) {
      nodePtr = nodePtr->next;
    }
    return nodePtr->value;
  }

  template <typename Data>
  void List<Data>::InsertAtFront(const Data &data) noexcept {

    Node *node = new Node(data);
    node->next = head;
    head = node;
    if (tail == nullptr){

      tail = head;
    }
    size++;
  }

  template <typename Data>
  void List<Data>::InsertAtFront(Data &&data) noexcept {
    Node *node = new Node(std::move(data));
    node->next = head;
    head = node;
    if (tail == nullptr) {
      tail = head;
    }
    size++;
  }

  template <typename Data>
  void List<Data>::InsertAtBack(const Data &data) noexcept {
    Node *node = new Node(data);
    if (size == 0) {
      head = tail = node;
    }
    else {
      tail->next = node;
      tail = node;
    }
    size++;
  }

  template <typename Data>
  void List<Data>::InsertAtBack(Data &&data) noexcept {

    Node *node = new Node(std::move(data));
    if (size == 0) {
      head = tail = node;
    }
    else {
      tail->next = node;
      tail = node;
    }
    size++;
  }

  template <typename Data>
  void List<Data>::RemoveFromFront() {

    if (size == 0) {
      throw std::length_error("Can't remove from an empty list");
    }

    Node *ptr = head;
    head = head->next;
    if (tail == ptr) {
      tail = nullptr;
    }

    delete ptr;
    size--;
  }

  template <typename Data>
  void List<Data>::RemoveFromBack() {
    if (size == 0) {

      throw std::length_error("Can't remove from an empty list");
    }
    if (head == tail) {
      delete head;
      head = tail = nullptr;
    }
    else {
      Node *nodePtr = head;
      while (nodePtr->next != tail)
        nodePtr = nodePtr->next;
      delete tail;
      tail = nodePtr;
      tail->next = nullptr;
    }
    size--;
  }

  template <typename Data>
  Data List<Data>::FrontNRemove() {
    if (size == 0) {
      throw std::length_error("Can't remove from an empty list");
    }
    Node *temp = head;
    Data x = std::move(temp->value);
    head = head->next;
    if (tail == temp) {
      tail = nullptr;
    }
    delete temp;
    size--;
    return x;
  }

  template <typename Data>
  Data List<Data>::BackNRemove() {
    if (size == 0) {
      throw std::length_error("Can't remove from an empty list");
    }
    Data returnValue = tail->value;
    RemoveFromBack();
    return returnValue;
  }


  template <typename Data>
  void List<Data>::Clear() {
    
    Node *ptr = head;
    while (ptr != nullptr) {
      Node *temp = ptr;
      ptr = ptr->next;
      delete temp;
    }
    head = nullptr;
    tail = nullptr;
    size = 0;
  }

  template <typename Data>
  void List<Data>::Traverse(TraverseFun Tf) const {
    PreOrderTraverse(Tf);
  }

  template <typename Data>
  void List<Data>::PreOrderTraverse(TraverseFun Tf) const {
    PreOrderTraverse(Tf, head);
  }

  template <typename Data>
  void List<Data>::PostOrderTraverse(TraverseFun Tf) const {
    PostOrderTraverse(Tf, head);
  }

 
  template <typename Data>
  void List<Data>::Map(MapFun Mf) {
    PreOrderMap(Mf);
  }

  template <typename Data>
  void List<Data>::PreOrderMap(MapFun Mf) {
    PreOrderMap(Mf, head);
  }

  template <typename Data>
  void List<Data>::PostOrderMap(MapFun Mf) {
    PostOrderMap(Mf, head);
  }


  template <typename Data>
  void List<Data>::PreOrderTraverse(TraverseFun Tf, Node *current) const {
    while (current != nullptr) {
      Tf(current->value);
      current = current->next;
    }
  }

  template <typename Data>
  void List<Data>::PostOrderTraverse(TraverseFun Tf, Node *current) const {
    if (current == nullptr) {
      return;
    }
    PostOrderTraverse(Tf, current->next);
    Tf(current->value);
  }

  template <typename Data>
  void List<Data>::PreOrderMap(MapFun Mf, Node *current) {
    while (current != nullptr) {
      Mf(current->value);
      current = current->next;
    }
  }

  template <typename Data>
  void List<Data>::PostOrderMap(MapFun Mf, Node *current) {
    if (current == nullptr) {
      return;
    }
    PostOrderMap(Mf, current->next);
    Mf(current->value);
  }
}