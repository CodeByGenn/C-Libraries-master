#ifndef CONTAINER_HPP
#define CONTAINER_HPP

namespace lasd {
  
  using ulong = unsigned long;

class Container {

  private:

  protected:

  ulong size = 0;

  Container() = default; 

  public:

  virtual ~Container() = default;

  Container& operator=(const Container&)=delete;

  Container& operator=(Container &&) = delete;

  bool operator==(const Container&) const noexcept = delete;

  bool operator!=(const Container& a) const noexcept = delete;

  virtual bool Empty() const noexcept {

    return size == 0;

  };

  virtual ulong Size() const noexcept {

    return size;

  };

};

class ClearableContainer : virtual public Container {

  private:

  protected:

  using Container::size;

  public:

  virtual ~ClearableContainer() =default ;

  ClearableContainer& operator=(const ClearableContainer&) = delete;

  ClearableContainer& operator=(ClearableContainer&&) = delete;

  bool operator==(const ClearableContainer&) const noexcept = delete;

  bool operator!=(const ClearableContainer&) const noexcept = delete;

  virtual void Clear() = 0;

};
  class ResizableContainer : virtual public ClearableContainer{

    private:

    using Container::size;

    protected:

    public:

	  virtual ~ResizableContainer() = default;

    ResizableContainer& operator=(ResizableContainer&) = delete;

    ResizableContainer& operator=(ResizableContainer&&) = delete;

    bool operator==(const ResizableContainer&) const noexcept = delete;

    bool operator!=(const ResizableContainer&) const noexcept = delete; 

    virtual void Resize(const ulong) = 0;

    virtual void Clear() override { Resize(0);};

};
}
#endif

