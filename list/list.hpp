
#ifndef LIST_HPP

#define LIST_HPP

#include "../container/linear.hpp"

namespace lasd {

template <typename Data>

class List : virtual public MutableLinearContainer<Data>, virtual public ClearableContainer {

private:

protected:

  using Container::size;

  struct Node {

    Data value{};

    Node * next{nullptr};

    Node() = default;

    Node(const Data &);

    Node(const Node &);

    Node(Data &&);

    Node(Node &&);

    virtual ~Node();

    bool operator == (const Node &) const noexcept;

    bool operator != (const Node &) const noexcept;

  };

  Node * head{nullptr};

  Node * tail{nullptr};

public:

  List();

  List(const TraversableContainer<Data> &);

  List(MappableContainer<Data> &&);

  List(const List<Data> &);

  List(List<Data> &&);

  virtual ~List();

  List<Data>& operator = (const List<Data>&) noexcept; 

  List<Data>& operator = (List<Data>&&) noexcept; 

  bool operator == (const List<Data>&) const noexcept;

  bool operator != (const List<Data>&) const noexcept;

  void InsertAtFront(const Data &) noexcept;

  void InsertAtFront(Data &&) noexcept;

  void RemoveFromFront() ;

  Data FrontNRemove();

  void InsertAtBack(const Data &) noexcept;

  void InsertAtBack(Data &&) noexcept;

  void RemoveFromBack();

  Data BackNRemove();

  Data & operator[](const ulong) override;

  Data & Front() override;

  Data & Back() override;

  const Data & operator[](const ulong) const override;

  const Data & Front() const override; 

  const Data & Back() const override;

  using typename MappableContainer<Data>::MapFun;

  void Map(MapFun) override;

  void PreOrderMap(MapFun) override;

  void PostOrderMap(MapFun) override;

  using typename TraversableContainer<Data>::TraverseFun;

  void Traverse(TraverseFun) const override;

  void PreOrderTraverse(TraverseFun) const override;

  void PostOrderTraverse(TraverseFun) const override;

  void Clear() override;

protected:

  void PostOrderMap(MapFun, Node * current);

  void PreOrderMap(MapFun, Node * current);

  void PreOrderTraverse(TraverseFun, Node * current) const;

  void PostOrderTraverse(TraverseFun, Node * current) const;

};

}
#include "list.cpp"
#endif

