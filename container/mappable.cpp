
namespace lasd {

    template <typename Data>
    using MapFun = typename MappableContainer<Data>::MapFun;


    template <typename Data>
    void PostOrderMappableContainer<Data>::Map(MapFun func) {
        PostOrderMap(func);
    }


    template <typename Data>
    void PreOrderMappableContainer<Data>::Map(MapFun func) {
        PreOrderMap(func);
    }
}
    
  
    